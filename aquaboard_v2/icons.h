// icons.h - SVG icon sprite used by webpage.h and the Wi-Fi setup portal  (draw with: <svg class="ic"><use href="#i-bulb"/></svg>)
#pragma once
const char ICON_SPRITE[] PROGMEM = R"ICONS(<svg width="0" height="0" style="position:absolute" aria-hidden="true">
<defs>
<linearGradient id="gClown" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#ffc15a"/><stop offset=".55" stop-color="#ff7a1a"/><stop offset="1" stop-color="#d94f00"/></linearGradient>
<linearGradient id="gTang" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#4aa3ff"/><stop offset=".6" stop-color="#1f5fe0"/><stop offset="1" stop-color="#14389a"/></linearGradient>
<linearGradient id="gJelly" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#e6d5ff" stop-opacity=".95"/><stop offset=".6" stop-color="#9f7bff" stop-opacity=".6"/><stop offset="1" stop-color="#3fe0ff" stop-opacity=".35"/></linearGradient>
<linearGradient id="gWeed" x1="0" y1="1" x2="0" y2="0"><stop offset="0" stop-color="#0b6b55"/><stop offset="1" stop-color="#37d6a0"/></linearGradient>
</defs>
<symbol id="f-clown" viewBox="0 0 120 64"><path d="M96 32L119 10Q112 32 119 54z" fill="#ff7a1a"/><path d="M42 14Q58-2 80 13L70 21z" fill="#ff8a2a"/><path d="M52 50Q62 63 76 50z" fill="#ff8a2a"/><ellipse cx="60" cy="32" rx="40" ry="22" fill="url(#gClown)"/><path d="M45 11Q38 32 45 53L53 52Q48 32 53 12z" fill="#fff"/><path d="M73 12Q69 32 75 52L81 50Q77 32 81 14z" fill="#fff"/><circle cx="30" cy="27" r="4.4" fill="#111"/><circle cx="28.8" cy="25.8" r="1.4" fill="#fff"/><ellipse cx="54" cy="21" rx="24" ry="6" fill="#fff" opacity=".22"/></symbol>
<symbol id="f-tang" viewBox="0 0 120 64"><path d="M98 32L119 9L112 32L119 55z" fill="#ffd21f"/><path d="M40 10Q60-2 86 12L72 19z" fill="#1646a8"/><path d="M50 52Q62 64 78 50z" fill="#1646a8"/><ellipse cx="58" cy="32" rx="42" ry="24" fill="url(#gTang)"/><path d="M38 26Q58 12 86 26Q72 30 62 40Q82 44 92 34Q66 56 44 42Q30 34 38 26z" fill="#0a1a3a" opacity=".8"/><circle cx="27" cy="28" r="4.4" fill="#fff"/><circle cx="26" cy="28" r="2.5" fill="#000"/><ellipse cx="54" cy="19" rx="26" ry="5.5" fill="#fff" opacity=".22"/></symbol>
<symbol id="f-tetra" viewBox="0 0 60 26"><path d="M46 13L58 4L55 13L58 22z" fill="#ff9aa8" opacity=".8"/><ellipse cx="28" cy="13" rx="20" ry="9" fill="#bcd7f0"/><path d="M12 11Q28 7 46 12" stroke="#25f0ff" stroke-width="3" fill="none" stroke-linecap="round"/><path d="M18 18Q30 22 46 14L46 16Q32 25 14 19z" fill="#ff3b5c"/><circle cx="12" cy="11" r="2.4" fill="#111"/></symbol>
<symbol id="f-jelly" viewBox="0 0 80 130"><path d="M24 52Q16 80 26 100T22 128M40 52Q36 84 44 108T40 130M56 52Q64 80 54 100T58 128" stroke="#cdb6ff" stroke-opacity=".7" stroke-width="2.4" fill="none" stroke-linecap="round"/><path d="M8 52Q8 4 40 4Q72 4 72 52Q56 44 40 52Q24 44 8 52z" fill="url(#gJelly)"/><ellipse cx="32" cy="22" rx="14" ry="8" fill="#fff" opacity=".35"/></symbol>
<symbol id="f-weed" viewBox="0 0 40 120"><path d="M20 120Q4 90 16 60Q26 34 14 4Q34 30 28 62Q22 92 30 120zM8 120Q0 100 6 80Q12 96 12 120z" fill="url(#gWeed)"/></symbol>
<symbol id="i-home" viewBox="0 0 24 24"><path d="M3 11l9-8 9 8v10a1 1 0 0 1-1 1h-5v-7H9v7H4a1 1 0 0 1-1-1z"/></symbol>
<symbol id="i-sliders" viewBox="0 0 24 24"><path d="M4 6h8M18 6h2M4 12h2M12 12h8M4 18h10M20 18h0"/><circle cx="15" cy="6" r="2.2"/><circle cx="9" cy="12" r="2.2"/><circle cx="17" cy="18" r="2.2"/></symbol>
<symbol id="i-chip" viewBox="0 0 24 24"><rect x="6" y="6" width="12" height="12" rx="2"/><path d="M9 2v4M15 2v4M9 18v4M15 18v4M2 9h4M2 15h4M18 9h4M18 15h4"/></symbol>
<symbol id="i-up" viewBox="0 0 24 24"><path d="M12 16V5m0 0L8 9m4-4l4 4M5 20h14"/></symbol>
<symbol id="i-bulb" viewBox="0 0 24 24"><path d="M9 18h6M10 21h4M12 3a6 6 0 0 0-4 10.5c.7.7 1 1.5 1 2.5h6c0-1 .3-1.8 1-2.5A6 6 0 0 0 12 3z"/></symbol>
<symbol id="i-co2" viewBox="0 0 24 24"><rect x="8" y="8" width="8" height="13" rx="3"/><path d="M10 8V5h4v3M12 5V2"/><circle cx="12" cy="14" r="1.7"/></symbol>
<symbol id="i-plug" viewBox="0 0 24 24"><path d="M9 2v5M15 2v5M6 7h12v4a6 6 0 0 1-12 0zM12 17v5"/></symbol>
<symbol id="i-thermo" viewBox="0 0 24 24"><path d="M14 14.8V5a2 2 0 0 0-4 0v9.8a4 4 0 1 0 4 0z"/></symbol>
<symbol id="i-flame" viewBox="0 0 24 24"><path d="M12 2c1 4 4.5 5.5 4.5 10.2A4.8 4.8 0 0 1 12 17a4.8 4.8 0 0 1-4.5-4.8c0-2 1-3.6 2-4.6-.1 1.4.4 2.4 1.3 2.8C11.4 7.7 12.6 5.2 12 2z"/><path d="M12 22a6.5 6.5 0 0 0 6.5-6.5"/></symbol>
<symbol id="i-drop" viewBox="0 0 24 24"><path d="M12 3s6 6.5 6 11a6 6 0 0 1-12 0c0-4.5 6-11 6-11z"/></symbol>
<symbol id="i-wifi" viewBox="0 0 24 24"><path d="M2 9a15 15 0 0 1 20 0M5 12.5a10 10 0 0 1 14 0M8.5 16a5 5 0 0 1 7 0M12 20h0"/></symbol>
<symbol id="i-clock" viewBox="0 0 24 24"><circle cx="12" cy="12" r="9"/><path d="M12 7v5l3 2"/></symbol>
<symbol id="i-user" viewBox="0 0 24 24"><circle cx="12" cy="8" r="4"/><path d="M4 21a8 8 0 0 1 16 0"/></symbol>
<symbol id="i-power" viewBox="0 0 24 24"><path d="M12 3v9M6.3 6.5a8 8 0 1 0 11.4 0"/></symbol>
<symbol id="i-mem" viewBox="0 0 24 24"><rect x="3" y="7" width="18" height="10" rx="2"/><path d="M7 7V4M11 7V4M15 7V4M7 20v-3M11 20v-3M15 20v-3"/></symbol>
<symbol id="i-list" viewBox="0 0 24 24"><path d="M8 6h13M8 12h13M8 18h13M3 6h0M3 12h0M3 18h0"/></symbol>
<symbol id="i-shield" viewBox="0 0 24 24"><path d="M12 3l7 3v6c0 4.5-3 7.8-7 9-4-1.2-7-4.5-7-9V6l7-3z"/><path d="M9.5 12.2l1.8 1.8 3.5-3.8"/></symbol>
<symbol id="i-pause" viewBox="0 0 24 24"><rect x="6" y="4" width="4" height="16" rx="1"/><rect x="14" y="4" width="4" height="16" rx="1"/></symbol>
<symbol id="i-play" viewBox="0 0 24 24"><path d="M7 4l13 8-13 8V4z"/></symbol>
</svg>)ICONS";
