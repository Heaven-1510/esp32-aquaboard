/*
  AquaBoard - ESP32 aquarium switch board
  Libraries (Library Manager): ArduinoJson (v7), OneWire, DallasTemperature, RTClib (Adafruit)
  Board: "ESP32 Dev Module", Partition scheme: "Default 4MB with spiffs"

  Wiring
    Relay IN1..IN4   -> GPIO 33, 26, 27, 32   (relay VCC 5V/VIN, GND common)
    DS18B20 data     -> GPIO 4   (4.7k pull-up to 3.3V)
    DS3231 clock     -> SDA 21, SCL 22, VCC 3V3, GND
*/
#include <WiFi.h>
#include <ArduinoOTA.h>
#include "driver/gpio.h"
#include <WebServer.h>
#include <LittleFS.h>
#include <Preferences.h>
#include <ArduinoJson.h>
#include <Update.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <DNSServer.h>
#include <Wire.h>
#include <RTClib.h>
#include <sys/time.h>
#include "esp_sntp.h"
#include "webpage.h"      // the web app (also pulls in icons.h and animations.h)
#include "portal.h"       // the Wi-Fi setup hotspot page (kept in .h so Arduino ctags skips its JS)
#include <time.h>

#define FW_VERSION      "1.2.0"
#define RELAY_ACTIVE_LOW true          // most 4-ch relay boards switch ON with a LOW signal
#define TZ_OFFSET_SEC   19800          // IST (UTC+5:30)
#define ONE_WIRE_PIN    4
#define AP_SSID         "aquaboard control v2"
#define AP_PASS         "CHANGE_ME_8PLUS"   // WPA2 needs 8+ characters
#define HTR_MIN_TEMP    15.0f
#define HTR_MAX_TEMP    35.0f
#define HTR_MIN_GAP     0.2f           // minimum hysteresis between ON and OFF temps
#define TEMP_FAULT_STREAK 3            // consecutive bad probe reads (~6 s) before heater safety cutoff

const int RELAY_PIN[4] = {33, 26, 27, 32};
bool relayFault[4] = {false, false, false, false};   // true = the output pin is not following the command

OneWire ow(ONE_WIRE_PIN);
DallasTemperature ds(&ow);
WebServer server(80);
DNSServer dns;
RTC_DS3231 rtc;
bool rtcOk = false, rtcDirty = false, ntpSynced = false;
Preferences prefs;

struct Sched { bool en; uint16_t on, off; };   // minutes after midnight
Sched sch[4];

struct HeaterCfg {
  bool en;
  uint8_t ch;       // 0..3 (which relay socket has the heater plugged in)
  float onTemp;     // turn ON when temp <= onTemp
  float offTemp;    // turn OFF when temp >= offTemp
};
HeaterCfg htr = {false, 3, 24.5f, 25.5f};
bool htrFault = false;       // true = probe lost while heater thermostat is active (relay held OFF)
bool htrPaused = false;      // runtime-only pause (e.g. water change); resets to false on reboot or config save

String names[4] = {"Light 1", "Light 2", "CO2", "Spare"};
bool rel[4];
String ssid, pass;
float temp = NAN;
uint32_t tempErrors = 0, lastTempOk = 0;       // water-sensor health, shown on the Info page
uint8_t tempErrStreak = 0;
float hist[1440];                              // one slot per minute of the day (RAM only)
int histDay = -1, lastMin = -1;
bool timeOk = false;

/* ---------- helpers ---------- */
String hhmm(uint16_t m) { char b[6]; snprintf(b, 6, "%02d:%02d", m / 60, m % 60); return b; }
uint16_t parseHM(const char* s) { int h = 0, m = 0; sscanf(s ? s : "0:0", "%d:%d", &h, &m); return h * 60 + m; }
float round1(float v) { return roundf(v * 10.0f) / 10.0f; }

String uid = "admin", upw = "aquaboard";        // default login; change it in Config > Login account

// Activity log: the web app polls this to show "Light 1 turned ON" pop-ups
struct Ev { uint32_t id; uint8_t ch; bool on; const char* src; char t[6]; };
Ev evs[20]; uint32_t evId = 0;
void logEv(int ch, bool on, const char* src) {
  Ev& e = evs[evId % 20]; e.id = ++evId; e.ch = ch; e.on = on; e.src = src;
  struct tm t; if (getLocalTime(&t, 0)) snprintf(e.t, 6, "%02d:%02d", t.tm_hour, t.tm_min); else strcpy(e.t, "--:--");
}

bool booted = false;

int wantLevel(int i) { return (rel[i] ^ RELAY_ACTIVE_LOW) ? HIGH : LOW; }

// Reads the pin back to check it really follows the command. This catches a damaged pin or a pin shorted to
// 3.3V/GND. It can NOT see a loose wire after the pin or a stuck relay (that needs feedback hardware).
bool verifyPin(int i, bool quiet = false) {
  bool ok = (digitalRead(RELAY_PIN[i]) == wantLevel(i));
  if (!ok && !relayFault[i] && !quiet)
    Serial.printf("[ERROR] %s: GPIO %d is not following the command (should be %s, reads %s). Check the wire to IN%d, the pin, or move it to another pin.\n",
                  names[i].c_str(), RELAY_PIN[i], wantLevel(i) ? "HIGH" : "LOW", wantLevel(i) ? "LOW" : "HIGH", i + 1);
  if (ok && relayFault[i]) Serial.printf("[OK] %s: GPIO %d is following the command again.\n", names[i].c_str(), RELAY_PIN[i]);
  relayFault[i] = !ok;
  return ok;
}

bool setRelay(int i, bool on, const char* src = "manual") {
  bool changed = (rel[i] != on);
  rel[i] = on;
  digitalWrite(RELAY_PIN[i], wantLevel(i));
  delayMicroseconds(300);
  bool pinOk = verifyPin(i);
  if (changed && booted) {
    logEv(i, on, src);
    Serial.printf("[Switch] %s turned %s (%s)\n", names[i].c_str(), on ? "ON" : "OFF", src);
  }
  if (changed) {                                    // remember the switch states across power cuts
    uint8_t mask = 0; for (int k = 0; k < 4; k++) mask |= rel[k] << k;
    prefs.putUChar("mask", mask);
    if (prefs.getUChar("mask", 255) != mask) Serial.println("[ERROR] [NVS] The switch state could NOT be saved.");
  }
  return pinOk;
}

bool inWindow(const Sched& s, int now) {
  if (s.on == s.off) return false;
  return s.on < s.off ? (now >= s.on && now < s.off) : (now >= s.on || now < s.off);  // handles overnight
}

const char* htrStateText() {
  if (!htr.en) return "Disabled";
  if (htrFault) return "Sensor fault (safe OFF)";
  if (htrPaused) return rel[htr.ch] ? "Paused (manual ON)" : "Paused (manual OFF)";
  return rel[htr.ch] ? "Heating" : "Standby";
}

// Evaluates heater thermostat hysteresis and sensor-loss safety cutoff.
void heaterTick(bool force = false) {
  if (!htr.en) { htrFault = false; return; }
  if (isnan(temp)) {
    // Only cut off after consecutive errors (or immediately if we never had a valid reading after boot)
    if (force || tempErrStreak >= TEMP_FAULT_STREAK || lastTempOk == 0) {
      if (!htrFault) {
        htrFault = true;
        Serial.printf("[ERROR] [Heater] %s: water probe lost! Forcing heater OFF for safety.\n", names[htr.ch].c_str());
      }
      if (rel[htr.ch]) setRelay(htr.ch, false, "sensor fault");
    }
    return;
  }
  if (htrFault) {
    htrFault = false;
    Serial.printf("[OK] [Heater] Water probe recovered (%.1f C). Resuming control.\n", temp);
  }
  if (htrPaused) return;                            // user manually paused auto (e.g. water change)
  if (temp <= htr.onTemp && !rel[htr.ch]) {
    setRelay(htr.ch, true, "thermostat");
  } else if (temp >= htr.offTemp && rel[htr.ch]) {
    setRelay(htr.ch, false, "thermostat");
  }
}

bool saveCfg() {
  JsonDocument d;
  for (int i = 0; i < 4; i++) {
    d["n"][i] = names[i];
    d["s"][i]["en"] = sch[i].en ? 1 : 0;           // stored as a number: a true/false value was read back as 0 before (that was the bug)
    d["s"][i]["on"] = sch[i].on; d["s"][i]["off"] = sch[i].off;
  }
  d["h"]["en"] = htr.en ? 1 : 0;
  d["h"]["ch"] = htr.ch;
  d["h"]["on"] = round1(htr.onTemp);
  d["h"]["off"] = round1(htr.offTemp);
  String out; serializeJson(d, out);
  prefs.putString("cfg", out); prefs.putString("ssid", ssid); prefs.putString("pass", pass);
  prefs.putString("uid", uid); prefs.putString("upw", upw);
  bool ok = prefs.getString("cfg", "") == out && prefs.getString("uid", "") == uid && prefs.getString("upw", "") == upw;   // read back to be sure
  Serial.println(ok ? "[NVS] Settings saved and verified." : "[ERROR] [NVS] Settings could NOT be saved. The flash storage is not working.");
  return ok;
}
void loadCfg() {
  uid = prefs.getString("uid", "admin"); upw = prefs.getString("upw", "aquaboard");
  ssid = prefs.getString("ssid", ""); pass = prefs.getString("pass", "");
  JsonDocument d;
  if (deserializeJson(d, prefs.getString("cfg", "{}"))) { Serial.println("[NVS] No saved settings found, using defaults."); return; }
  for (int i = 0; i < 4; i++) {
    if (d["n"][i].is<const char*>()) names[i] = d["n"][i].as<String>();
    sch[i].en = d["s"][i]["en"].as<int>() != 0;     // as<int>() also understands old true/false values
    sch[i].on = d["s"][i]["on"].as<int>(); sch[i].off = d["s"][i]["off"].as<int>();
  }
  if (!d["h"].isNull()) {
    htr.en = d["h"]["en"].as<int>() != 0;
    int ch = d["h"]["ch"] | 3;
    htr.ch = (ch >= 0 && ch <= 3) ? (uint8_t)ch : 3;
    float onT = d["h"]["on"] | 24.5f;
    float offT = d["h"]["off"] | 25.5f;
    if (onT >= HTR_MIN_TEMP && offT <= HTR_MAX_TEMP && offT >= onT + HTR_MIN_GAP) {
      htr.onTemp = round1(onT);
      htr.offTemp = round1(offT);
    }
  }
  Serial.println("[NVS] Loaded settings:");
  for (int i = 0; i < 4; i++)
    Serial.printf("   %d. %-10s state %-3s schedule %s %02d:%02d -> %02d:%02d\n", i + 1, names[i].c_str(), rel[i] ? "ON" : "OFF",
                  sch[i].en ? "ON " : "off", sch[i].on / 60, sch[i].on % 60, sch[i].off / 60, sch[i].off % 60);
  Serial.printf("   Heater: %s (socket %d - %s, ON <= %.1f C, OFF >= %.1f C)\n",
                htr.en ? "ENABLED" : "off", htr.ch + 1, names[htr.ch].c_str(), htr.onTemp, htr.offTemp);
}

/* ---------- web handlers ---------- */
void sendJson(JsonDocument& d) { String o; serializeJson(d, o); server.send(200, "application/json", o); }

/* ---------- login sessions ---------- */
bool fromAP();
#define SESSION_MS 1800000UL                     // auto log-out after 30 min without use
String tok[4]; uint32_t seen[4]; int fails = 0; uint32_t lockUntil = 0; bool upOk = false;

String cookieTok() {
  String c = server.header("Cookie"); int p = c.indexOf("AQSID="); if (p < 0) return "";
  p += 6; int e = c.indexOf(';', p); return c.substring(p, e < 0 ? c.length() : e);
}
bool authed() {
  if (fromAP()) return true;                     // phones on the "aquaboard control" Wi-Fi are already trusted
  String t = cookieTok(); if (t.length() < 16) return false;
  for (int i = 0; i < 4; i++) if (tok[i] == t) {
    if (millis() - seen[i] > SESSION_MS) { tok[i] = ""; return false; }
    seen[i] = millis(); return true;
  }
  return false;
}
#define NEED_AUTH if (!authed()) { server.send(401, "application/json", "{\"err\":\"auth\"}"); return; }

void hLogin() {
  if ((int32_t)(lockUntil - millis()) > 0) { server.send(429, "application/json", "{\"err\":\"locked\"}"); return; }
  JsonDocument d;
  if (deserializeJson(d, server.arg("plain"))) { server.send(400, "application/json", "{\"err\":\"bad\"}"); return; }
  if (d["id"].as<String>() == uid && d["pass"].as<String>() == upw) {
    fails = 0; String t;
    for (int i = 0; i < 4; i++) { char b[9]; snprintf(b, 9, "%08x", (unsigned)esp_random()); t += b; }
    int slot = 0; for (int i = 1; i < 4; i++) if (seen[i] < seen[slot]) slot = i;   // replace the oldest session
    tok[slot] = t; seen[slot] = millis();
    server.sendHeader("Set-Cookie", "AQSID=" + t + "; Path=/; HttpOnly; SameSite=Strict");   // session cookie: gone when the browser closes
    server.send(200, "application/json", "{\"ok\":1}");
  } else {
    if (++fails >= 5) { fails = 0; lockUntil = millis() + 60000; }                  // 5 wrong tries = 1 minute lock
    delay(500); server.send(401, "application/json", "{\"err\":\"bad\"}");
  }
}

void hLogout() {
  String t = cookieTok(); for (int i = 0; i < 4; i++) if (tok[i] == t) tok[i] = "";
  server.sendHeader("Set-Cookie", "AQSID=; Path=/; Max-Age=0");
  server.send(200, "application/json", "{\"ok\":1}");
}

void hAccount() {
  NEED_AUTH
  JsonDocument d;
  if (deserializeJson(d, server.arg("plain"))) { server.send(400, "application/json", "{\"err\":\"bad\"}"); return; }
  if (d["old"].as<String>() != upw) { server.send(403, "application/json", "{\"err\":\"bad\"}"); return; }
  String ni = d["id"] | "", np = d["pass"] | "";
  if (np.length() && np.length() < 6) { server.send(400, "application/json", "{\"err\":\"short\"}"); return; }
  if (ni.length()) uid = ni;
  if (np.length()) upw = np;
  saveCfg();
  for (int i = 0; i < 4; i++) tok[i] = "";       // everyone has to log in again
  server.send(200, "application/json", "{\"ok\":1}");
}

void hLog() {
  NEED_AUTH
  JsonDocument d; JsonArray a = d["log"].to<JsonArray>();
  for (uint32_t k = evId; k > 0 && k + 20 > evId; k--) {
    Ev& e = evs[(k - 1) % 20]; JsonObject o = a.add<JsonObject>();
    o["name"] = names[e.ch]; o["on"] = e.on; o["src"] = e.src; o["t"] = e.t;
  }
  sendJson(d);
}

void hState() {
  NEED_AUTH
  JsonDocument d;
  d["temp"] = isnan(temp) ? 0 : temp; d["tok"] = !isnan(temp);
  for (int i = 0; i < 4; i++) { d["relays"][i] = rel[i] ? 1 : 0; d["names"][i] = names[i]; d["faults"][i] = relayFault[i] ? 1 : 0; }
  JsonObject ho = d["htr"].to<JsonObject>();
  ho["en"] = htr.en ? 1 : 0;
  ho["ch"] = htr.ch;
  ho["on"] = round1(htr.onTemp);
  ho["off"] = round1(htr.offTemp);
  ho["fault"] = (htr.en && htrFault) ? 1 : 0;
  ho["paused"] = (htr.en && htrPaused) ? 1 : 0;
  struct tm t; timeOk = getLocalTime(&t, 0);
  d["time"] = timeOk ? hhmm(t.tm_hour * 60 + t.tm_min) : "--:--";
  d["synced"] = timeOk;
  uint32_t since = server.hasArg("since") ? (uint32_t)server.arg("since").toInt() : evId;
  if (since > evId) since = evId;
  d["evid"] = evId; JsonArray ea = d["events"].to<JsonArray>();
  for (uint32_t k = since + 1; k <= evId && k + 20 > evId; k++) {
    Ev& e = evs[(k - 1) % 20]; JsonObject o = ea.add<JsonObject>();
    o["name"] = names[e.ch]; o["on"] = e.on; o["src"] = e.src; o["t"] = e.t;
  }
  sendJson(d);
}

void hRelay() {
  NEED_AUTH
  int ch = server.arg("ch").toInt(), on = server.arg("on").toInt();
  if (ch < 0 || ch > 3) { server.send(400, "application/json", "{}"); return; }
  if (htr.en && ch == htr.ch) {
    if (on && isnan(temp)) {
      server.send(200, "application/json", "{\"ok\":0,\"err\":\"Water probe has no reading. Heater kept OFF for safety.\"}");
      return;
    }
    htrPaused = true;                               // manual toggle pauses thermostat until resumed (or reboot)
  }
  bool ok = setRelay(ch, on);
  JsonDocument d;
  if (ok) {
    d["ok"] = 1;
  } else {
    d["ok"] = 0;
    d["err"] = names[ch] + ": output pin GPIO " + String(RELAY_PIN[ch]) + " is not responding. Check the wiring to IN" + String(ch + 1) + ".";
  }
  sendJson(d);
}

void hHeaterAuto() {
  NEED_AUTH
  if (!htr.en) { server.send(400, "application/json", "{\"ok\":0,\"err\":\"Heater thermostat is disabled in Config.\"}"); return; }
  bool en = server.arg("en").toInt() != 0;
  htrPaused = !en;
  if (en) heaterTick(true);
  JsonDocument d; d["ok"] = 1; d["paused"] = htrPaused ? 1 : 0;
  sendJson(d);
}

void hHistory() {
  NEED_AUTH   // streamed to keep RAM use low
  String o = "{\"h\":["; o.reserve(8200);
  for (int i = 0; i < 1440; i++) { if (i) o += ','; o += isnan(hist[i]) ? String("null") : String(hist[i], 1); }
  o += "]}";
  server.send(200, "application/json", o);
}

void hConfigGet() {
  NEED_AUTH
  JsonDocument d;
  for (int i = 0; i < 4; i++) {
    d["names"][i] = names[i];
    d["sch"][i]["en"] = sch[i].en ? 1 : 0; d["sch"][i]["on"] = hhmm(sch[i].on); d["sch"][i]["off"] = hhmm(sch[i].off);
  }
  JsonObject ho = d["heater"].to<JsonObject>();
  ho["en"] = htr.en ? 1 : 0;
  ho["ch"] = htr.ch;
  ho["on"] = round1(htr.onTemp);
  ho["off"] = round1(htr.offTemp);
  d["ssid"] = ssid;
  sendJson(d);
}

void hConfigPost() {
  NEED_AUTH
  JsonDocument d;
  if (deserializeJson(d, server.arg("plain"))) { server.send(400, "application/json", "{}"); return; }

  // Validate heater block first (if supplied) so invalid temps don't partially save
  bool hasHtr = !d["heater"].isNull();
  HeaterCfg nextHtr = htr;
  if (hasHtr) {
    nextHtr.en = (d["heater"]["en"] | 0) != 0;
    int ch = d["heater"]["ch"] | (int)htr.ch;
    if (ch < 0 || ch > 3) { server.send(200, "application/json", "{\"ok\":0,\"err\":\"Invalid heater socket.\"}"); return; }
    nextHtr.ch = (uint8_t)ch;
    float onT = d["heater"]["on"] | htr.onTemp;
    float offT = d["heater"]["off"] | htr.offTemp;
    if (nextHtr.en) {
      if (onT < HTR_MIN_TEMP || offT > HTR_MAX_TEMP || offT < HTR_MIN_TEMP || onT > HTR_MAX_TEMP) {
        server.send(200, "application/json", "{\"ok\":0,\"err\":\"Heater temperatures must be between 15.0 and 35.0 C.\"}"); return;
      }
      if (offT < onT + HTR_MIN_GAP) {
        server.send(200, "application/json", "{\"ok\":0,\"err\":\"Turn OFF temp must be at least 0.2 C above Turn ON temp.\"}"); return;
      }
    }
    if (onT >= HTR_MIN_TEMP && offT <= HTR_MAX_TEMP && offT >= onT + HTR_MIN_GAP) {
      nextHtr.onTemp = round1(onT);
      nextHtr.offTemp = round1(offT);
    }
  }

  bool schChanged = false;
  for (int i = 0; i < 4; i++) {
    names[i] = d["names"][i].as<String>();
    bool nen = (d["sch"][i]["en"] | 0) != 0;
    uint16_t non = parseHM(d["sch"][i]["on"]), noff = parseHM(d["sch"][i]["off"]);
    if (nen != sch[i].en || non != sch[i].on || noff != sch[i].off) schChanged = true;
    sch[i].en = nen; sch[i].on = non; sch[i].off = noff;
  }

  HeaterCfg prevHtr = htr;
  bool htrChanged = hasHtr && (nextHtr.en != prevHtr.en || nextHtr.ch != prevHtr.ch || nextHtr.onTemp != prevHtr.onTemp || nextHtr.offTemp != prevHtr.offTemp);
  htr = nextHtr;

  String ns = d["ssid"] | "", np = d["pass"] | "";
  bool wifiChanged = ns.length() && (ns != ssid || np.length());
  if (ns.length()) ssid = ns;
  if (np.length()) pass = np;
  if (!saveCfg()) { server.send(200, "application/json", "{\"ok\":0,\"err\":\"Could not save to the board's memory. See the Serial Monitor.\"}"); return; }
  server.send(200, "application/json", "{\"ok\":1}");

  // If heater was disabled or moved off a socket, turn the old socket off safely unless a schedule now owns it
  if (hasHtr && prevHtr.en && (!htr.en || htr.ch != prevHtr.ch)) {
    if (sch[prevHtr.ch].en && sch[prevHtr.ch].on != sch[prevHtr.ch].off) schChanged = true;
    else if (rel[prevHtr.ch]) setRelay(prevHtr.ch, false, "manual");
  }
  if (htrChanged) { htrPaused = false; htrFault = false; heaterTick(true); }
  if (schChanged) lastMin = -1;       // re-evaluate schedules only when a schedule changed
  if (wifiChanged) { delay(500); ESP.restart(); }
}

String upt() { uint32_t s = millis() / 1000; char b[24]; snprintf(b, 24, "%ud %uh %um", s / 86400, (s / 3600) % 24, (s / 60) % 60); return b; }
String kb(uint32_t b) { return String(b / 1024.0, 1) + " KB"; }
uint32_t bootCount = 0; int bootReason = 0; bool bootStamped = false;
const char* resetName(int r) {                       // numbers match esp_reset_reason_t, so it works on every core version
  switch (r) {
    case 1: return "Power on"; case 2: return "Reset button / EN pin"; case 3: return "Software restart"; case 4: return "Crash (panic)";
    case 5: return "Watchdog (interrupt)"; case 6: return "Watchdog (task)"; case 7: return "Watchdog (other)"; case 8: return "Deep sleep wake";
    case 9: return "Brownout (power dip)"; case 10: return "SDIO"; case 11: return "USB"; case 12: return "JTAG"; case 13: return "eFuse error";
    case 14: return "Power glitch"; case 15: return "CPU lockup"; default: return "Unknown";
  }
}
bool badReset(int r) { return r == 4 || r == 5 || r == 6 || r == 7 || r == 9 || r == 14 || r == 15; }

void bootLogInit() {                                  // keeps the last 10 restarts in flash: number, reason, time
  bootCount = prefs.getUInt("bc", 0) + 1; prefs.putUInt("bc", bootCount);
  bootReason = (int)esp_reset_reason();
  JsonDocument old; deserializeJson(old, prefs.getString("bh", "[]"));
  JsonDocument d; JsonArray a = d.to<JsonArray>();
  JsonArray n = a.add<JsonArray>(); n.add(bootCount); n.add(bootReason); n.add(0);
  int cnt = 1;
  for (JsonArray o : old.as<JsonArray>()) { if (cnt++ >= 10) break; JsonArray c = a.add<JsonArray>(); c.add(o[0].as<uint32_t>()); c.add(o[1].as<int>()); c.add(o[2].as<uint32_t>()); }
  String out; serializeJson(d, out); prefs.putString("bh", out);
  Serial.printf("[BOOT] Restart #%u, reason: %s%s\n", bootCount, resetName(bootReason), badReset(bootReason) ? "  <-- NOT a normal restart, check power or code" : "");
}
void bootStamp() {                                    // writes the real time into this restart's entry once the clock is valid
  if (bootStamped) return; time_t now = time(nullptr); if (now < 1700000000) return;
  bootStamped = true;
  JsonDocument d; deserializeJson(d, prefs.getString("bh", "[]"));
  if (d.size() && d[0][0].as<uint32_t>() == bootCount) { d[0][2] = (uint32_t)(now - millis() / 1000); String o; serializeJson(d, o); prefs.putString("bh", o); }
}

void hInfo() {
  NEED_AUTH
  JsonDocument d;
  JsonObject sys = d["sys"].to<JsonObject>();
  sys["Model"] = ESP.getChipModel(); sys["Revision"] = "v" + String(ESP.getChipRevision() / 100.0, 1);
  sys["Cores"] = ESP.getChipCores(); sys["CPU speed"] = String(ESP.getCpuFreqMHz()) + " MHz";
  sys["Firmware"] = FW_VERSION; sys["SDK"] = ESP.getSdkVersion();
  sys["Uptime"] = upt(); sys["Last restart"] = resetName(bootReason); sys["Restart count"] = bootCount;
  sys["Chip temp (rough)"] = String(temperatureRead(), 0) + " C, not calibrated";   // the ESP32's own sensor is only a rough guide
  JsonObject m = d["mem"].to<JsonObject>();
  m["heapTotal"] = ESP.getHeapSize(); m["heapFree"] = ESP.getFreeHeap(); m["heapMin"] = ESP.getMinFreeHeap(); m["maxBlock"] = ESP.getMaxAllocHeap();
  m["flash"] = ESP.getFlashChipSize(); m["sketch"] = ESP.getSketchSize(); m["otaFree"] = ESP.getFreeSketchSpace();
  m["fsUsed"] = LittleFS.usedBytes(); m["fsTotal"] = LittleFS.totalBytes();
  JsonObject ho = d["heater"].to<JsonObject>();
  ho["Status"] = htrStateText();
  ho["Assigned socket"] = htr.en ? ("Socket " + String(htr.ch + 1) + " (" + names[htr.ch] + ")") : String("None");
  ho["Turn ON below"] = String(htr.onTemp, 1) + " C";
  ho["Turn OFF at"] = String(htr.offTemp, 1) + " C";
  ho["Probe safety"] = "Auto OFF after 3 missed reads";
  JsonObject se = d["sensor"].to<JsonObject>();
  se["Probe"] = ds.getDeviceCount() ? "DS18B20 found" : "NOT found: check wiring and the 4.7k resistor";
  se["Reading"] = isnan(temp) ? String("no reading") : String(temp, 1) + " C";
  se["Last good reading"] = lastTempOk ? String((millis() - lastTempOk) / 1000) + " s ago" : "never";
  se["Read errors"] = tempErrors;
  DeviceAddress da; if (ds.getAddress(da, 0)) { char b[17]; for (int i = 0; i < 8; i++) sprintf(b + i * 2, "%02X", da[i]); se["Probe ID"] = b; }
  JsonObject nt = d["net"].to<JsonObject>();
  nt["Network"] = WiFi.status() == WL_CONNECTED ? WiFi.SSID() : "not connected";
  nt["IP"] = WiFi.status() == WL_CONNECTED ? WiFi.localIP().toString() : "none";
  nt["Signal"] = String(WiFi.RSSI()) + " dBm"; nt["Channel"] = WiFi.channel(); nt["MAC"] = WiFi.macAddress();
  nt["Hostname"] = WiFi.getHostname(); nt["Control Wi-Fi"] = String(AP_SSID) + " @ " + WiFi.softAPIP().toString();
  JsonObject tm = d["tm"].to<JsonObject>();
  tm["Time synced"] = timeOk ? "yes" : "no";
  tm["Time source"] = ntpSynced ? "Internet (saved to RTC)" : (rtcOk && !rtc.lostPower() ? "RTC battery clock" : "none yet");
  tm["RTC chip"] = rtcOk ? (rtc.lostPower() ? String("found, time lost: set the time in Config") : "DS3231 OK, " + String(rtc.getTemperature(), 1) + " C") : String("not found");
  JsonArray bo = d["boots"].to<JsonArray>();
  JsonDocument bh; deserializeJson(bh, prefs.getString("bh", "[]"));
  for (JsonArray e : bh.as<JsonArray>()) {
    JsonObject o = bo.add<JsonObject>(); int r = e[1].as<int>();
    o["n"] = e[0].as<uint32_t>(); o["r"] = resetName(r); o["bad"] = badReset(r); o["t"] = e[2].as<uint32_t>();
  }
  sendJson(d);
}

void hRestart() { NEED_AUTH server.send(200, "application/json", "{\"ok\":1}"); delay(400); ESP.restart(); }

/* OTA: POST /update (firmware) or /update?type=fs (LittleFS image) */
bool badImage = false, firstChunk = true;
void hUpdateDone() {
  if (!upOk) { server.send(401, "text/plain", "Not logged in"); return; }
  if (badImage) { server.send(400, "text/plain", "That is not a firmware .bin. Use the file ending in .ino.bin from Sketch > Export Compiled Binary (not .ino, .merged.bin or .bootloader.bin)."); return; }
  bool ok = !Update.hasError();
  if (!ok) Update.printError(Serial);
  server.send(ok ? 200 : 500, "text/plain", ok ? "OK" : Update.errorString());
  if (ok) { Serial.println("[OTA] Update installed, restarting..."); delay(500); ESP.restart(); }
}
void hUpdateUpload() {
  HTTPUpload& u = server.upload();
  bool fs = server.arg("type") == "fs";
  if (u.status == UPLOAD_FILE_START) {
    upOk = authed(); if (!upOk) return;
    badImage = false; firstChunk = true;
    Serial.printf("[OTA] Receiving %s (%s)\n", u.filename.c_str(), fs ? "web app image" : "firmware");
    if (fs) LittleFS.end();
    if (!Update.begin(UPDATE_SIZE_UNKNOWN, fs ? U_SPIFFS : U_FLASH)) Update.printError(Serial);
  } else if (!upOk) return;
  else if (u.status == UPLOAD_FILE_WRITE) {
    if (firstChunk) { firstChunk = false; if (!fs && u.buf[0] != 0xE9) { badImage = true; Update.abort(); } }   // real firmware starts with 0xE9
    if (!badImage && Update.write(u.buf, u.currentSize) != u.currentSize) Update.printError(Serial);
  }
  else if (u.status == UPLOAD_FILE_END && !badImage) { if (!Update.end(true)) Update.printError(Serial); }
}

// Upload single web files (index.html, icons, manifest) straight into LittleFS: no LittleFS image needed
File fsUp; int fsOkCount = 0, fsBadCount = 0; bool fsUpOk = false;
void hFsDone() {
  bool ok = fsOkCount > 0 && fsBadCount == 0; int n = fsOkCount; fsOkCount = fsBadCount = 0;
  if (!ok) { server.send(400, "text/plain", "Upload failed: log in, and only send index.html, manifest.webmanifest or .png files."); return; }
  server.send(200, "text/plain", "Saved " + String(n) + " file(s)");
}
void hFsUpload() {
  HTTPUpload& u = server.upload();
  if (u.status == UPLOAD_FILE_START) {
    String n = u.filename; n = n.substring(n.lastIndexOf('/') + 1); n = n.substring(n.lastIndexOf('\\') + 1);
    bool allowed = n == "index.html" || n == "manifest.webmanifest" || n.endsWith(".png");
    fsUpOk = authed() && allowed;
    if (!fsUpOk) { fsBadCount++; return; }
    fsUp = LittleFS.open("/" + n, "w"); fsUpOk = (bool)fsUp;
    if (!fsUpOk) { fsBadCount++; return; }
    Serial.printf("[FS] Receiving %s\n", n.c_str());
  } else if (!fsUpOk) return;
  else if (u.status == UPLOAD_FILE_WRITE) fsUp.write(u.buf, u.currentSize);
  else if (u.status == UPLOAD_FILE_END) { fsUp.close(); fsOkCount++; Serial.printf("[FS] Saved %u bytes\n", (unsigned)u.totalSize); }
}

/* ---------- Setup portal handlers (HTML lives in portal.h) ---------- */

bool fromAP() { return server.client().localIP() == WiFi.softAPIP(); }
bool apOnly() { if (fromAP()) return true; server.send(403, "text/plain", "Use the 'aquaboard control' Wi-Fi for this."); return false; }

bool connecting = false, connFailed = false; uint32_t connStart = 0; String pendSsid, pendPass;

void hScan() {
  if (!apOnly()) return;
  int n = WiFi.scanComplete();
  if (n == WIFI_SCAN_FAILED) { WiFi.scanNetworks(true); n = WIFI_SCAN_RUNNING; }
  if (n == WIFI_SCAN_RUNNING) { server.send(200, "application/json", "{\"scanning\":1}"); return; }
  JsonDocument d; JsonArray a = d["nets"].to<JsonArray>();
  for (int i = 0; i < n; i++) {                     // de-duplicate, keep the strongest signal per name
    String s = WiFi.SSID(i); if (!s.length()) continue;
    bool found = false;
    for (JsonObject o : a) if (o["ssid"] == s) { found = true; if (WiFi.RSSI(i) > o["rssi"].as<int>()) o["rssi"] = WiFi.RSSI(i); }
    if (!found) { JsonObject o = a.add<JsonObject>(); o["ssid"] = s; o["rssi"] = WiFi.RSSI(i); o["open"] = WiFi.encryptionType(i) == WIFI_AUTH_OPEN; }
  }
  WiFi.scanDelete();
  sendJson(d);
}

void hConnect() {
  if (!apOnly()) return;
  JsonDocument d;
  if (deserializeJson(d, server.arg("plain"))) { server.send(400, "application/json", "{}"); return; }
  pendSsid = d["ssid"].as<String>(); pendPass = d["pass"].as<String>();
  server.send(200, "application/json", "{\"ok\":1}");
  WiFi.disconnect(); WiFi.begin(pendSsid.c_str(), pendPass.c_str());
  connecting = true; connFailed = false; connStart = millis();
}

void hStatus() {
  if (!apOnly()) return;
  JsonDocument d;
  if (WiFi.status() == WL_CONNECTED) { d["state"] = "connected"; d["ip"] = WiFi.localIP().toString(); d["ssid"] = WiFi.SSID(); }
  else d["state"] = connecting ? "connecting" : (connFailed ? "failed" : "idle");
  sendJson(d);
}

void wifiTask() {                                   // saves credentials once the new network works
  if (!connecting) return;
  if (WiFi.status() == WL_CONNECTED) {
    ssid = pendSsid; pass = pendPass; saveCfg(); connecting = false;
    configTime(TZ_OFFSET_SEC, 0, "pool.ntp.org", "time.google.com");
  } else if (millis() - connStart > 20000) {
    connecting = false; connFailed = true; WiFi.disconnect();
    if (ssid.length()) WiFi.begin(ssid.c_str(), pass.c_str());   // go back to the previous network
  }
}

void hReboot() { if (!apOnly()) return; server.send(200, "application/json", "{\"ok\":1}"); delay(400); ESP.restart(); }
void hReset() {
  if (!apOnly()) return;
  server.send(200, "application/json", "{\"ok\":1}"); delay(400);
  prefs.clear(); WiFi.disconnect(true, true); ESP.restart();
}

void hSetTime() {                                 // lets you set the clock from your phone when there is no internet
  NEED_AUTH
  JsonDocument d;
  if (deserializeJson(d, server.arg("plain"))) { server.send(400, "application/json", "{}"); return; }
  uint32_t e = d["epoch"] | 0;
  if (e < 1700000000UL) { server.send(400, "application/json", "{}"); return; }
  struct timeval tv = { (time_t)e, 0 }; settimeofday(&tv, NULL);
  if (rtcOk) rtc.adjust(DateTime(e));
  lastMin = -1;                                   // re-check schedules against the new time
  server.send(200, "application/json", "{\"ok\":1}");
}

String mimeOf(const String& p) {
  if (p.endsWith(".png")) return "image/png"; if (p.endsWith(".svg")) return "image/svg+xml";
  if (p.endsWith(".webmanifest")) return "application/manifest+json"; if (p.endsWith(".ico")) return "image/x-icon";
  return "application/octet-stream";
}
bool serveFile() {                               // icons + manifest for the home-screen shortcut
  String u = server.uri(); if (!LittleFS.exists(u)) return false;
  File f = LittleFS.open(u, "r"); server.sendHeader("Cache-Control", "max-age=86400");
  server.streamFile(f, mimeOf(u)); f.close(); return true;
}

void sendWebpage() {                              // the page lives in webpage.h / icons.h / animations.h, inside the firmware
  server.sendHeader("Cache-Control", "no-cache");
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "text/html", "");
  server.sendContent_P(PAGE_HEAD); server.sendContent_P(ANIM_CSS);
  server.sendContent("</style></head><body>");
  server.sendContent_P(ICON_SPRITE); server.sendContent_P(PAGE_BODY);
  server.sendContent("");
}

void sendPortal() {                               // setup portal reuses ANIM_CSS and ICON_SPRITE from flash
  server.sendHeader("Cache-Control", "no-cache");
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "text/html", "");
  server.sendContent_P(PORTAL_HEAD); server.sendContent_P(ANIM_CSS);
  server.sendContent("</style></head><body>");
  server.sendContent_P(ICON_SPRITE); server.sendContent_P(PORTAL_BODY);
  server.sendContent("");
}

void hRoot() {
  if (fromAP()) { sendPortal(); return; }         // setup page via the control Wi-Fi
  sendWebpage();
}

/* ---------- setup / loop ---------- */
void startWifi() {
  WiFi.setHostname("aquaboard");
  WiFi.mode(WIFI_AP_STA);                           // control Wi-Fi is always on, alongside the home Wi-Fi
  WiFi.softAP(AP_SSID, AP_PASS);
  dns.start(53, "*", WiFi.softAPIP());              // makes phones pop up the setup page
  WiFi.setAutoReconnect(true);
  Serial.printf("[Wi-Fi] Setup network \"%s\" is on at http://%s\n", AP_SSID, WiFi.softAPIP().toString().c_str());
  if (ssid.length()) {
    Serial.printf("[Wi-Fi] Connecting to \"%s\" ", ssid.c_str());
    WiFi.begin(ssid.c_str(), pass.c_str());
    for (int i = 0; i < 20 && WiFi.status() != WL_CONNECTED; i++) { delay(500); Serial.print("."); }
    Serial.println();
    if (WiFi.status() != WL_CONNECTED) Serial.println("[Wi-Fi] Not connected yet. It keeps retrying. You can also set it up via the setup network above.");
  } else {
    Serial.println("[Wi-Fi] No home Wi-Fi saved yet. Join the setup network above to add one.");
  }
  configTime(TZ_OFFSET_SEC, 0, "pool.ntp.org", "time.google.com");
}

void printSwitches() {
  Serial.println("[Switch] Current status:");
  for (int i = 0; i < 4; i++) Serial.printf("   %d. %-12s %s%s\n", i + 1, names[i].c_str(), rel[i] ? "ON" : "OFF", (htr.en && i == htr.ch) ? " [Heater auto]" : "");
}

void wifiWatch() {                                  // prints a message when the home Wi-Fi connects or drops
  static bool was = false; static uint32_t t = 0;
  if (millis() - t < 1000) return; t = millis();
  bool now = WiFi.status() == WL_CONNECTED;
  if (now && !was) {
    Serial.println("\n==============================================");
    Serial.println(" ESP32 connected to Wi-Fi successfully");
    Serial.printf (" Network : %s\n", WiFi.SSID().c_str());
    Serial.printf (" IP      : %s\n", WiFi.localIP().toString().c_str());
    Serial.printf (" Open    : http://%s\n", WiFi.localIP().toString().c_str());
    Serial.printf (" Signal  : %d dBm\n", WiFi.RSSI());
    Serial.println("==============================================");
    printSwitches();
  } else if (!now && was) {
    Serial.println("[Wi-Fi] Connection lost. Trying to reconnect...");
  }
  was = now;
}

void timeSynced(struct timeval* tv) { rtcDirty = true; ntpSynced = true; }   // internet time arrived

void setup() {
  Serial.begin(115200);
  if (!prefs.begin("aqua", false)) Serial.println("[ERROR] [NVS] Storage failed to open. Settings cannot be saved!");
  bootLogInit();
  for (int i = 0; i < 1440; i++) hist[i] = NAN;
  uint8_t mask = prefs.getUChar("mask", 0);
  for (int i = 0; i < 4; i++) rel[i] = (mask >> i) & 1;      // restore the saved state first (no writes while booting)
  loadCfg();
  if (htr.en) rel[htr.ch] = false;                  // keep heater socket OFF on boot until the first valid probe reading
  for (int i = 0; i < 4; i++) {
    digitalWrite(RELAY_PIN[i], wantLevel(i));       // pre-load output level BEFORE enabling OUTPUT to avoid active-low boot click
    pinMode(RELAY_PIN[i], OUTPUT);
    gpio_set_direction((gpio_num_t)RELAY_PIN[i], GPIO_MODE_INPUT_OUTPUT);
    setRelay(i, rel[i]);
  }
  ds.begin(); ds.setWaitForConversion(false);
  ds.requestTemperatures();                         // kick off the first reading right away
  bool fsMounted = LittleFS.begin(true);
  Serial.printf("[FS] LittleFS %s (%u of %u bytes used; only the logo files live here now)\n", fsMounted ? "mounted" : "FAILED to mount", fsMounted ? (unsigned)LittleFS.usedBytes() : 0, fsMounted ? (unsigned)LittleFS.totalBytes() : 0);
  Wire.begin(21, 22);
  setenv("TZ", "IST-5:30", 1); tzset();             // India time; change here if you move
  rtcOk = rtc.begin();
  if (rtcOk && !rtc.lostPower()) {                  // clock is right from the first second, no internet needed
    struct timeval tv = { (time_t)rtc.now().unixtime(), 0 }; settimeofday(&tv, NULL);
  }
  sntp_set_time_sync_notification_cb(timeSynced);
  startWifi();

  server.on("/", hRoot);
  server.on("/api/state", hState);
  server.on("/api/relay", HTTP_POST, hRelay);
  server.on("/api/heater/auto", HTTP_POST, hHeaterAuto);
  server.on("/api/history", hHistory);
  server.on("/api/config", HTTP_GET, hConfigGet);
  server.on("/api/config", HTTP_POST, hConfigPost);
  server.on("/api/info", hInfo);
  server.on("/api/reboot", HTTP_POST, hRestart);
  server.on("/update", HTTP_POST, hUpdateDone, hUpdateUpload);
  server.on("/api/fsupload", HTTP_POST, hFsDone, hFsUpload);
  server.on("/portal/scan", hScan);
  server.on("/portal/connect", HTTP_POST, hConnect);
  server.on("/portal/status", hStatus);
  server.on("/portal/reboot", HTTP_POST, hReboot);
  server.on("/portal/reset", HTTP_POST, hReset);
  server.on("/api/login", HTTP_POST, hLogin);
  server.on("/api/logout", HTTP_POST, hLogout);
  server.on("/api/account", HTTP_POST, hAccount);
  server.on("/api/log", hLog);
  server.on("/api/settime", HTTP_POST, hSetTime);
  const char* hk[] = {"Cookie"}; server.collectHeaders(hk, 1);
  server.onNotFound([]() {
    if (fromAP()) { server.sendHeader("Location", "http://192.168.4.1/"); server.send(302); }
    else if (!serveFile()) server.send(404, "text/plain", "Not found");
  });
  server.begin();
  ArduinoOTA.setHostname("aquaboard");
  ArduinoOTA.setPassword(AP_PASS);                  // asked for by the Arduino IDE when you upload over Wi-Fi
  ArduinoOTA.onStart([]() { Serial.println("[OTA] Arduino IDE update starting..."); });
  ArduinoOTA.onEnd([]() { Serial.println("\n[OTA] Done, restarting."); });
  ArduinoOTA.onError([](ota_error_t e) { Serial.printf("[OTA] Error %u\n", e); });
  ArduinoOTA.begin();
  booted = true;
}

void minuteTick() {
  struct tm t; if (!getLocalTime(&t, 0)) return;
  int now = t.tm_hour * 60 + t.tm_min;
  if (now == lastMin) return;
  bool boot = lastMin < 0; lastMin = now;
  if (histDay != t.tm_yday) { histDay = t.tm_yday; for (int i = 0; i < 1440; i++) hist[i] = NAN; }
  if (!isnan(temp)) hist[now] = temp;
  for (int i = 0; i < 4; i++) {
    if (!sch[i].en) continue;
    if (htr.en && i == htr.ch) continue;            // heater thermostat owns this socket
    if (sch[i].on == sch[i].off) continue;          // equal on/off time = disabled window
    // Set at the on/off minute (so a manual toggle holds until the next edge); on boot/config save, sync to the window.
    if (boot) setRelay(i, inWindow(sch[i], now), "schedule");
    else if (now == sch[i].on) setRelay(i, true, "schedule");
    else if (now == sch[i].off) setRelay(i, false, "schedule");
  }
}

void loop() {
  ArduinoOTA.handle();
  dns.processNextRequest();
  if (rtcDirty && rtcOk) { rtcDirty = false; rtc.adjust(DateTime((uint32_t)time(nullptr))); }   // keep the RTC accurate
  server.handleClient();
  wifiTask();
  wifiWatch();
  static uint32_t tT = 0, tL = 0;
  if (millis() - tT > 2000) {
    tT = millis();
    float c = ds.getTempCByIndex(0);                 // result of the previous conversion
    temp = (c == DEVICE_DISCONNECTED_C || c < -50 || c == 85.0) ? NAN : c;   // 85.0 is the sensor's "not ready" value
    if (isnan(temp)) { tempErrors++; if (tempErrStreak < 255) tempErrStreak++; }
    else { lastTempOk = millis(); tempErrStreak = 0; }
    heaterTick();
    ds.requestTemperatures();
  }
  if (millis() - tL > 1000) { tL = millis(); bootStamp(); minuteTick(); for (int i = 0; i < 4; i++) verifyPin(i); }   // keeps checking the pins
}
