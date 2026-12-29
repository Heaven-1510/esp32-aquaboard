// webpage.h - the AquaBoard web app. Served from flash by sendWebpage() in aquaboard_v2.ino.
// Pieces: PAGE_HEAD (head + base styles) + ANIM_CSS (animations.h) + ICON_SPRITE (icons.h) + PAGE_BODY (markup + script)
#pragma once
#include "icons.h"
#include "animations.h"

const char PAGE_HEAD[] PROGMEM = R"WEB(<!DOCTYPE html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover"><title>AquaBoard</title>
<meta name="theme-color" content="#04121a"><link rel="manifest" href="/manifest.webmanifest">
<link rel="icon" type="image/png" href="/icon-192.png"><link rel="apple-touch-icon" href="/apple-touch-icon.png">
<meta name="apple-mobile-web-app-capable" content="yes"><meta name="mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-title" content="AquaBoard"><meta name="apple-mobile-web-app-status-bar-style" content="black-translucent"><style>
:root{--ink:#eaf6f8;--dim:#8fb0b8;--line:rgba(255,255,255,.13);--glass:rgba(255,255,255,.07);--g1:#12e08a;--g2:#0fb7a4;--bad:#ff5d6c;--warn:#ffb020;--heat1:#ff9447;--heat2:#f24d4d;--cool:#45d1ff}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}html,body{margin:0}html{background:#04121a}
body{min-height:100vh;color:var(--ink);font:15px/1.4 system-ui,-apple-system,"Segoe UI",sans-serif;background:linear-gradient(135deg,#04121a 0%,#0b3a48 35%,#1a1446 70%,#04121a 100%);background-size:300% 300%;background-attachment:fixed}
header{display:flex;justify-content:space-between;align-items:center;max-width:560px;margin:0 auto;padding:calc(14px + env(safe-area-inset-top)) 18px 6px}
.brand{display:flex;align-items:center;gap:9px;font-size:19px;letter-spacing:.3px}.brand .ic{color:var(--g1)}
.hr{display:flex;align-items:center;gap:10px;color:var(--dim);font-size:13px}.hr a{text-decoration:underline;cursor:pointer}
.dot{width:9px;height:9px;border-radius:50%;background:#666}.dot.ok{background:var(--g1);box-shadow:0 0 8px var(--g1)}.dot.bad{background:var(--bad)}
main{max-width:560px;margin:0 auto;padding:8px 16px calc(110px + env(safe-area-inset-bottom))}
.ic{width:22px;height:22px;fill:none;stroke:currentColor;stroke-width:1.8;stroke-linecap:round;stroke-linejoin:round;flex:none}.ic.sm{width:15px;height:15px}.ic.lg{width:30px;height:30px}.ic.xl{width:46px;height:46px}
.card{background:var(--glass);border:1px solid var(--line);border-radius:26px;padding:18px;margin-bottom:14px;backdrop-filter:blur(18px);-webkit-backdrop-filter:blur(18px)}
.card h3{margin:0 0 12px;font-size:12px;font-weight:600;letter-spacing:.12em;text-transform:uppercase;color:var(--dim);display:flex;align-items:center;gap:8px}
.pg{display:none}.pg.a{display:block}
.hero{display:flex;align-items:center;gap:16px;cursor:pointer;background:linear-gradient(145deg,rgba(53,208,255,.16),rgba(18,224,138,.08) 60%,rgba(255,255,255,.04))}
.gauge{position:relative;width:150px;height:150px;flex:none}.gauge svg{width:100%;height:100%}
.rbg,.rarc{fill:none;stroke-width:11;stroke-linecap:round}.rbg{stroke:rgba(255,255,255,.1)}.rarc{stroke-dasharray:389.6;transition:stroke-dashoffset 1.2s ease}
.gnum{position:absolute;inset:0;display:flex;flex-direction:column;align-items:center;justify-content:center}.gnum b{font-size:40px;font-weight:300;letter-spacing:-2px;line-height:1}.gnum small{color:var(--dim);font-size:12px;margin-top:3px}
.hs{flex:1;min-width:0}.chip{display:inline-block;padding:4px 12px;border-radius:99px;font-size:12px;font-weight:600;background:rgba(18,224,138,.18);color:var(--g1);margin-bottom:8px}.chip.w{background:rgba(255,176,32,.18);color:var(--warn)}.chip.c{background:rgba(53,208,255,.18);color:#6fdcff}.chip.x{background:rgba(255,93,108,.2);color:var(--bad)}.chip.h{background:rgba(255,148,71,.22);color:#ffb884}
.kv{display:flex;justify-content:space-between;gap:10px;padding:6px 0;color:var(--dim);font-size:13px;border-bottom:1px solid var(--line)}.kv:last-child{border:0}.kv b{color:var(--ink);font-weight:500;text-align:right;word-break:break-word}
.grid{display:grid;grid-template-columns:1fr 1fr;gap:14px}
.tile{position:relative;overflow:hidden;aspect-ratio:1;border-radius:26px;padding:16px;display:flex;flex-direction:column;justify-content:space-between;cursor:pointer;background:#000;color:#fff;border:1px solid #3a3a3a;filter:grayscale(1);transition:background .4s,color .4s,filter .4s,transform .15s}
.tile:active{transform:scale(.97)}.tile.on{background:linear-gradient(145deg,#12e08a,#0fb7a4 60%,#0b8f9c);color:#03261a;border-color:transparent;filter:none}
.tile.fault{filter:none;border-color:var(--bad);box-shadow:inset 0 0 0 2px var(--bad)}
.tn{font-weight:600;font-size:17px}.ts{font-size:30px;font-weight:300;line-height:1.1}.tx{font-size:12px;opacity:.75;margin-top:3px}
.tg{position:absolute;top:16px;right:16px;width:42px;height:24px;border-radius:99px;background:rgba(255,255,255,.25)}.tg:after{content:"";position:absolute;top:3px;left:3px;width:18px;height:18px;border-radius:50%;background:#fff;transition:.25s}.tile.on .tg{background:rgba(3,38,26,.35)}.tile.on .tg:after{transform:translateX(18px)}
nav{position:fixed;left:50%;transform:translateX(-50%);bottom:calc(14px + env(safe-area-inset-bottom));display:flex;gap:4px;padding:6px;border-radius:99px;background:rgba(10,24,34,.74);border:1px solid var(--line);backdrop-filter:blur(20px);-webkit-backdrop-filter:blur(20px);z-index:20}
nav button{display:flex;flex-direction:column;align-items:center;gap:2px;width:72px;padding:8px 0;border:0;border-radius:99px;background:none;color:var(--dim);font:inherit;font-size:11px;cursor:pointer;transition:.3s}
nav button.a{background:linear-gradient(135deg,var(--g1),var(--g2));color:#03261a;font-weight:600}
input[type=text],input[type=password],input[type=time],input[type=file],input[type=number],select{width:100%;font:inherit;color:var(--ink);background:rgba(0,0,0,.28);border:1px solid var(--line);border-radius:14px;padding:11px 13px;margin:4px 0;outline:none}input:focus,select:focus{border-color:var(--g1)}
label.l{display:block;font-size:12px;color:var(--dim);margin:10px 0 2px}
.btn{display:flex;align-items:center;justify-content:center;gap:7px;width:100%;padding:14px;margin-top:10px;border:0;border-radius:16px;font:inherit;font-weight:600;cursor:pointer;color:var(--ink);background:rgba(255,255,255,.1)}.btn.p{background:linear-gradient(135deg,var(--g1),var(--g2));color:#03261a}.btn.h{background:linear-gradient(135deg,var(--heat1),var(--heat2));color:#fff}.btn.d{background:rgba(255,93,108,.18);color:var(--bad)}
.row{display:flex;gap:10px;align-items:center}.row>*{flex:1;min-width:0}.sp{justify-content:space-between}
.sw{position:relative;flex:none!important;width:46px;height:26px;cursor:pointer}.sw input{opacity:0;width:0;height:0}.sw i{position:absolute;inset:0;border-radius:99px;background:rgba(255,255,255,.18);transition:.3s}.sw i:after{content:"";position:absolute;top:3px;left:3px;width:20px;height:20px;border-radius:50%;background:#fff;transition:.3s}.sw input:checked+i{background:linear-gradient(135deg,var(--g1),var(--g2))}.sw input:checked+i:after{transform:translateX(20px)}
.bar{height:9px;border-radius:9px;background:rgba(255,255,255,.1);overflow:hidden;margin:6px 0 10px}.bar i{display:block;height:100%;border-radius:9px;background:linear-gradient(90deg,var(--g1),#35d0ff);transition:width .8s}.bar i.hi{background:linear-gradient(90deg,var(--warn),var(--bad))}
.mt{display:flex;justify-content:space-between;font-size:12px;color:var(--dim)}
.li{display:flex;justify-content:space-between;gap:10px;padding:8px 0;border-bottom:1px solid var(--line);font-size:14px}.li:last-child{border:0}.li small{color:var(--dim)}.bd{color:var(--bad)}
#pops{position:fixed;top:calc(10px + env(safe-area-inset-top));left:0;right:0;z-index:60;display:flex;flex-direction:column;align-items:center;gap:8px;pointer-events:none}
.pop{min-width:250px;max-width:92%;padding:12px 18px;border-radius:18px;font-size:15px;box-shadow:0 8px 30px rgba(0,0,0,.45)}
.pop.on{background:linear-gradient(135deg,var(--g1),var(--g2));color:#03261a}.pop.off{background:#000;color:#fff;border:1px solid #555}.pop.heat{background:linear-gradient(135deg,var(--heat1),var(--heat2));color:#fff}.pop.err{background:var(--bad);color:#fff}.pop span{display:block;font-size:12px;opacity:.82}
#modal,#hmodal,#login{position:fixed;inset:0;display:none}#modal,#hmodal{z-index:30}#modal.a,#hmodal.a{display:flex;align-items:flex-end;justify-content:center;background:rgba(0,0,0,.55)}
#login{z-index:50;padding:24px;background:linear-gradient(135deg,#04121a,#0b3a48,#1a1446)}#login.a{display:flex;align-items:center;justify-content:center}
.lgn{width:100%;max-width:340px;text-align:center}.lgn img{width:88px;height:88px;border-radius:22px;margin-bottom:8px}#lerr{color:var(--bad);font-size:14px;min-height:20px;margin:6px 0}
#sheet,.sheet{width:100%;max-width:560px;border-radius:28px 28px 0 0;padding:18px 18px calc(18px + env(safe-area-inset-bottom));background:rgba(12,28,40,.95);border:1px solid var(--line);backdrop-filter:blur(22px);-webkit-backdrop-filter:blur(22px)}
.seg{display:flex;gap:6px;margin:10px 0}.seg button{flex:1;padding:9px;border:0;border-radius:12px;background:rgba(255,255,255,.08);color:var(--ink);font:inherit;cursor:pointer}.seg button.a{background:linear-gradient(135deg,var(--g1),var(--g2));color:#03261a;font-weight:600}
#chart{width:100%;height:210px;display:block}.dim{color:var(--dim);font-size:13px}

:root{--c1:#3fe0ff;--c2:#8b5cf6}
html,body{background:#030a1e}body{animation:none}
header,main{position:relative;z-index:2}
#sea{position:fixed;inset:0;z-index:0;overflow:hidden;pointer-events:none;background:linear-gradient(180deg,#0b5f8f 0%,#08365f 32%,#051a3d 66%,#030a1e 100%)}
#sea:after{content:"";position:absolute;inset:0;background:radial-gradient(ellipse at 88% 104%,rgba(139,92,246,.4),transparent 55%),radial-gradient(ellipse at 8% -8%,rgba(63,224,255,.3),transparent 50%)}
.ser{font-family:Georgia,"Times New Roman",serif;font-style:italic;font-weight:400;background:linear-gradient(90deg,var(--c1),var(--c2));-webkit-background-clip:text;background-clip:text;color:transparent}
.brand b{font-weight:300;font-size:23px;letter-spacing:.4px}.brand .ic{color:var(--c1)}
.card{background:linear-gradient(145deg,rgba(255,255,255,.14),rgba(255,255,255,.04));border:1px solid rgba(255,255,255,.18);box-shadow:0 14px 44px rgba(0,0,0,.35),inset 0 1px 0 rgba(255,255,255,.28)}
.hero{background:linear-gradient(145deg,rgba(63,224,255,.2),rgba(139,92,246,.14) 60%,rgba(255,255,255,.04))}
.gauge{width:136px;height:136px;margin:18px 22px 18px 18px}
.gauge:before{content:"";position:absolute;inset:7px;border-radius:50%;background:radial-gradient(circle at 30% 22%,rgba(255,255,255,.38),rgba(255,255,255,.05) 40%,transparent 64%);z-index:1;pointer-events:none}
.orbit{position:absolute;inset:-20px;border-radius:50%;border:1px dashed rgba(255,255,255,.25);animation:spinr 30s linear infinite}
.bead{position:absolute;width:15px;height:15px;margin:-7px;border-radius:50%;background:radial-gradient(circle at 32% 28%,#fff,#a9bdd2 45%,#47596e);box-shadow:0 0 6px rgba(255,255,255,.3);transition:.6s}
.bead.on{background:radial-gradient(circle at 32% 28%,#eafff6,#19f0a0 45%,#0a8f6a);box-shadow:0 0 14px #19f0a0}
.bead.htr.on{background:radial-gradient(circle at 32% 28%,#fff3e6,#ff9447 45%,#c63b52);box-shadow:0 0 14px #ff7a2f}
.bead:nth-child(1){left:50%;top:0}.bead:nth-child(2){left:100%;top:50%}.bead:nth-child(3){left:50%;top:100%}.bead:nth-child(4){left:0;top:50%}
.tile{border-radius:30px;box-shadow:inset 0 1px 0 rgba(255,255,255,.22),0 12px 30px rgba(0,0,0,.4)}
.tile.on{background:linear-gradient(150deg,#19f0a0,#14c9b5 50%,#2aa6ff);box-shadow:inset 0 1px 0 rgba(255,255,255,.5),0 0 42px rgba(25,240,160,.38)}
.tile.htr{filter:none;background:linear-gradient(145deg,rgba(255,148,71,.16),rgba(6,16,38,.88));border-color:rgba(255,148,71,.42)}
.tile.htr.on{background:linear-gradient(150deg,#ff9a44,#f25c4d 58%,#c63b52);color:#fff8f2;border-color:transparent;box-shadow:inset 0 1px 0 rgba(255,255,255,.45),0 0 42px rgba(255,122,47,.42)}
.tile.htr.paused{border-color:rgba(255,176,32,.55);background:linear-gradient(145deg,rgba(255,176,32,.16),rgba(6,16,38,.9))}
.tile.htr.paused.on{background:linear-gradient(150deg,#d89020,#b85f1b);color:#fff}
.badge{position:absolute;top:16px;right:16px;padding:4px 9px;border-radius:99px;font-size:10px;font-weight:700;letter-spacing:.08em;text-transform:uppercase;background:rgba(255,148,71,.22);color:#ffc08a;border:1px solid rgba(255,148,71,.4)}
.tile.htr.on .badge{background:rgba(255,255,255,.22);color:#fff;border-color:rgba(255,255,255,.35)}
.tile.htr.paused .badge{background:rgba(255,176,32,.25);color:#ffd27d;border-color:rgba(255,176,32,.5)}
.tile.fault .badge{background:rgba(255,93,108,.25);color:#ffc4ca;border-color:rgba(255,93,108,.6)}
.banner{display:flex;align-items:center;gap:10px;padding:12px 15px;margin-bottom:13px;border-radius:20px;font-size:13px;backdrop-filter:blur(16px);-webkit-backdrop-filter:blur(16px);border:1px solid rgba(255,255,255,.18);cursor:pointer;box-shadow:0 10px 28px rgba(0,0,0,.28)}
.banner.heat{background:linear-gradient(135deg,rgba(255,148,71,.28),rgba(242,77,77,.18));border-color:rgba(255,148,71,.45);color:#ffd9bc}
.banner.err{background:rgba(255,93,108,.22);border-color:rgba(255,93,108,.48);color:#ffc8ce}
.banner .btxt{flex:1;min-width:0}.banner small{display:block;opacity:.85;font-size:12px}
nav button.a,.btn.p,.seg button.a{background:linear-gradient(135deg,var(--c1),var(--c2));color:#06122c}
.sw input:checked+i{background:linear-gradient(135deg,var(--c1),var(--c2))}.sw.heat input:checked+i{background:linear-gradient(135deg,var(--heat1),var(--heat2))}.bar i{background:linear-gradient(90deg,var(--c1),var(--c2))}input:focus,select:focus{border-color:var(--c1)}
.htrcard{border-color:rgba(255,148,71,.36);background:linear-gradient(145deg,rgba(255,148,71,.16),rgba(255,255,255,.04) 65%)}
.htrcard h3{color:#ffbc88}
.hbody{overflow:hidden;transition:max-height .35s ease,opacity .25s ease}.hbody.off{max-height:0;opacity:0;pointer-events:none}.hbody.on{max-height:700px;opacity:1}
.pills{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin-top:6px}
.pill{padding:10px;border-radius:14px;border:1px solid rgba(255,255,255,.16);background:rgba(0,0,0,.22);color:var(--dim);font:inherit;font-size:13px;font-weight:500;cursor:pointer;text-align:left;display:flex;align-items:center;gap:7px;transition:.2s}
.pill b{color:var(--ink);font-weight:600;display:block;font-size:13px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}.pill small{font-size:11px;opacity:.75}
.pill.a{background:linear-gradient(135deg,rgba(255,148,71,.3),rgba(242,77,77,.2));border-color:var(--heat1);color:#fff}
.stp{display:flex;align-items:center;gap:6px;margin-top:4px}.stp button{flex:none;width:40px;height:42px;border:1px solid rgba(255,255,255,.18);border-radius:12px;background:rgba(255,255,255,.1);color:var(--ink);font-size:20px;line-height:1;cursor:pointer}.stp button:active{background:rgba(255,255,255,.22)}
.stp input{margin:0;text-align:center;font-weight:600;font-variant-numeric:tabular-nums;padding:10px 4px}
.hrange{position:relative;height:14px;border-radius:99px;background:rgba(255,255,255,.12);margin:14px 0 6px;overflow:visible}
.hrange .zcool{position:absolute;top:0;bottom:0;left:0;border-radius:99px 0 0 99px;background:linear-gradient(90deg,rgba(242,77,77,.7),rgba(255,148,71,.7))}
.hrange .zband{position:absolute;top:0;bottom:0;background:linear-gradient(90deg,rgba(255,176,32,.6),rgba(25,240,160,.6))}
.hrange .zoff{position:absolute;top:0;bottom:0;right:0;border-radius:0 99px 99px 0;background:rgba(63,224,255,.28)}
.hrange .marker{position:absolute;top:-5px;width:4px;height:24px;margin-left:-2px;border-radius:4px;background:#fff;box-shadow:0 0 8px rgba(255,255,255,.95)}
.hscale{display:flex;justify-content:space-between;font-size:11px;color:var(--dim)}
.hlegend{display:flex;justify-content:space-between;gap:8px;font-size:12px;margin-top:8px;flex-wrap:wrap}.hlegend span{display:inline-flex;align-items:center;gap:5px;color:var(--dim)}.hlegend i{display:inline-block;width:9px;height:9px;border-radius:50%}
.warnmsg{margin-top:8px;padding:8px 11px;border-radius:12px;font-size:12px;background:rgba(255,93,108,.2);color:#ffb8c0;border:1px solid rgba(255,93,108,.38)}
.safenote{display:flex;align-items:center;gap:7px;margin-top:10px;padding:8px 11px;border-radius:12px;font-size:12px;color:var(--dim);background:rgba(63,224,255,.09);border:1px solid rgba(63,224,255,.22)}.safenote .ic{color:var(--c1)}
.schlock{margin-top:10px;padding:10px 12px;border-radius:14px;background:rgba(255,148,71,.14);border:1px solid rgba(255,148,71,.34);font-size:12px;color:#ffd0a6;display:flex;align-items:center;gap:8px}
.swcard.isheat{border-color:rgba(255,148,71,.42)}.dimbox{opacity:.42;pointer-events:none}
#login{padding:0;overflow:hidden;background:#040d2a}#loginSea{position:absolute;inset:0;overflow:hidden;background:linear-gradient(180deg,#74e6ff 0%,#2aa3e0 22%,#0c5ea8 48%,#08306b 72%,#040d2a 100%)}
#login.a{padding:24px}
.lgn{position:relative;z-index:3;padding:30px 24px 26px;border-radius:32px;background:linear-gradient(145deg,rgba(255,255,255,.22),rgba(255,255,255,.07));border:1px solid rgba(255,255,255,.32);backdrop-filter:blur(22px);-webkit-backdrop-filter:blur(22px);box-shadow:0 22px 60px rgba(0,20,60,.5),inset 0 1px 0 rgba(255,255,255,.45)}
.lgn h1{font-size:34px;font-weight:300;margin:4px 0 2px;letter-spacing:-.5px}.lgn p{margin:0 0 16px;color:rgba(255,255,255,.8);font-size:14px}
.lgn input{background:rgba(255,255,255,.14)!important;border-color:rgba(255,255,255,.28)!important}.lgn input::placeholder{color:rgba(255,255,255,.65)}
)WEB";

const char PAGE_BODY[] PROGMEM = R"WEB(
<div id="sea"></div>
<header><div class="brand"><svg class="ic lg"><use href="#i-drop"/></svg><b>Aqua<i class="ser">Board</i></b></div>
<div class="hr"><span id="dot" class="dot"></span><span id="clock">--:--</span><a onclick="logout()">Log out</a></div></header>
<main>
<section id="home" class="pg a">
 <div class="card hero" onclick="openChart()">
  <div class="gauge"><div class="orbit"><i class="bead"></i><i class="bead"></i><i class="bead"></i><i class="bead"></i></div><svg viewBox="0 0 150 150"><defs><linearGradient id="gg" x1="0" y1="0" x2="1" y2="1"><stop offset="0" stop-color="#35d0ff"/><stop offset=".55" stop-color="#12e08a"/><stop offset="1" stop-color="#ffb020"/></linearGradient></defs>
  <circle class="rbg" cx="75" cy="75" r="62"/><circle id="arc" class="rarc" cx="75" cy="75" r="62" stroke="url(#gg)" transform="rotate(-90 75 75)" style="stroke-dashoffset:389.6"/></svg>
  <div class="gnum"><b id="tv">--</b><small>&deg;C water</small></div></div>
  <div class="hs"><span class="chip" id="zone">Reading...</span>
   <div class="kv"><span>Today low</span><b id="tmin">--</b></div><div class="kv"><span>Today high</span><b id="tmax">--</b></div><div class="kv"><span>30 min trend</span><b id="ttr">--</b></div><div class="kv" id="htrrow" style="display:none"><span>Heater</span><b id="htrrng">--</b></div></div>
 </div>
 <div id="hbanner"></div>
 <div class="grid" id="sws"></div>
</section>
<section id="config" class="pg">
 <div class="card htrcard" id="htrcfg">
  <div class="row sp" style="margin-bottom:4px">
   <h3 style="margin:0"><svg class="ic"><use href="#i-flame"/></svg>Heater Thermostat</h3>
   <label class="sw heat"><input type="checkbox" id="h_en" onchange="onHtrUi()"><i></i></label>
  </div>
  <div class="dim">Automatically switches one socket using the water probe.</div>
  <div class="hbody off" id="h_body">
   <label class="l">Socket used for the heater</label>
   <div class="pills" id="h_pills"></div>
   <div class="row" style="margin-top:8px">
    <div>
     <label class="l">Turn ON below (&deg;C)</label>
     <div class="stp"><button type="button" onclick="stepH('h_on',-0.1)">&minus;</button><input type="number" id="h_on" step="0.1" min="15" max="35" inputmode="decimal" oninput="onHtrUi()"><button type="button" onclick="stepH('h_on',0.1)">+</button></div>
    </div>
    <div>
     <label class="l">Turn OFF at (&deg;C)</label>
     <div class="stp"><button type="button" onclick="stepH('h_off',-0.1)">&minus;</button><input type="number" id="h_off" step="0.1" min="15" max="35" inputmode="decimal" oninput="onHtrUi()"><button type="button" onclick="stepH('h_off',0.1)">+</button></div>
    </div>
   </div>
   <div id="h_preview"></div>
   <div id="h_warn"></div>
   <div class="safenote"><svg class="ic sm"><use href="#i-shield"/></svg><span>Safety cutoff turns the heater OFF automatically if the probe disconnects.</span></div>
  </div>
 </div>
 <div id="cfgsw"></div>
 <div class="card"><h3><svg class="ic"><use href="#i-wifi"/></svg>Wi-Fi</h3><label class="l">Network name</label><input type="text" id="ssid" autocomplete="off"><label class="l">Password</label><input type="password" id="pass" placeholder="Leave blank to keep current"></div>
 <button class="btn p" onclick="saveCfg()">Save settings</button>
 <div class="card" style="margin-top:16px"><h3><svg class="ic"><use href="#i-clock"/></svg>Clock</h3><div class="dim">Use this only if the board shows the wrong time, for example with no internet.</div><button class="btn" onclick="setTime()">Set board time from this device</button></div>
 <div class="card"><h3><svg class="ic"><use href="#i-user"/></svg>Login account</h3><label class="l">Current password</label><input type="password" id="ao" autocomplete="current-password"><label class="l">New login ID (optional)</label><input type="text" id="ai" autocapitalize="none"><label class="l">New password (optional, 6+ characters)</label><input type="password" id="ap" autocomplete="new-password"><button class="btn" onclick="saveAcct()">Change login</button></div>
</section>
<section id="info" class="pg"><div id="infobox"></div></section>
<section id="upd" class="pg">
 <div class="card"><h3><svg class="ic"><use href="#i-up"/></svg>Update over Wi-Fi</h3><div id="otainfo"></div>
  <div class="dim">Choose the file ending in <b>.ino.bin</b> (Sketch &gt; Export Compiled Binary). One update replaces both the firmware and this web page.</div>
  <input type="file" id="ufile" accept=".bin"><div class="bar"><i id="ubar" style="width:0"></i></div><div id="ustat" class="dim">Works the same on your home Wi-Fi and over Tailscale.</div>
  <button class="btn p" onclick="doUpdate()">Upload and install</button></div>
 <div class="card"><h3><svg class="ic"><use href="#i-chip"/></svg>Straight from the Arduino IDE</h3><div class="dim">On the same Wi-Fi, pick <b>aquaboard</b> under Tools &gt; Port &gt; Network ports, then press Upload as usual. No file needed.</div></div>
 <div class="card"><h3><svg class="ic"><use href="#i-power"/></svg>Restart</h3><button class="btn d" onclick="reboot()">Restart the board</button></div>
</section>
</main>
<nav><button class="a" data-p="home"><svg class="ic"><use href="#i-home"/></svg>Home</button><button data-p="config"><svg class="ic"><use href="#i-sliders"/></svg>Config</button><button data-p="info"><svg class="ic"><use href="#i-chip"/></svg>Info</button><button data-p="upd"><svg class="ic"><use href="#i-up"/></svg>Update</button></nav>
<div id="modal" onclick="if(event.target===this)this.classList.remove('a')"><div id="sheet"><div class="row sp"><b>Today's temperature</b><span class="dim" id="cstat"></span></div>
 <div class="seg" id="ivl"><button class="a" data-m="5">5 min</button><button data-m="30">30 min</button><button data-m="60">1 hr</button></div><svg id="chart" viewBox="0 0 400 210" preserveAspectRatio="none"></svg></div></div>
<div id="hmodal" onclick="if(event.target===this)this.classList.remove('a')"><div class="sheet" id="hsheet"></div></div>
<div id="login"><div id="loginSea"></div><div class="lgn"><img src="/icon-192.png" alt=""><h1>Welcome <i class="ser">back</i></h1><p>Your reef, from anywhere.</p>
 <input type="text" id="lid" placeholder="Login ID" autocomplete="username" autocapitalize="none" autocorrect="off" spellcheck="false" onkeydown="if(event.key=='Enter')$('#lpw').focus()">
 <input type="password" id="lpw" placeholder="Password" autocomplete="current-password" autocapitalize="none" autocorrect="off" spellcheck="false" onkeydown="if(event.key=='Enter')login()">
 <div id="lerr"></div><button class="btn p" onclick="login()">Log in</button></div></div>
<div id="pops"></div>
<script>
const $=s=>document.querySelector(s),pad=n=>String(n).padStart(2,'0'),sl=t=>new Promise(r=>setTimeout(r,t));
const RANGE=[24,28],IC=['bulb','bulb','co2','plug'],SRC={schedule:'Schedule',thermostat:'Thermostat','sensor fault':'Sensor fault',manual:'Manual'};
let S=null,C=null,I=null,H=[],lastEv=null,prevF=[0,0,0,0],ivl=5,tkey='',hCh=3;
const ic=(n,c)=>'<svg class="ic '+(c||'')+'"><use href="#i-'+n+'"/></svg>';
const esc=s=>String(s).replace(/[&<>"]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;'}[c]));
const kb=b=>(b/1024).toFixed(0)+' KB',clamp=(v,a,b)=>Math.max(a,Math.min(b,v));
const hRangeBar=(onT,offT,curT)=>{const lo=18,hi=34,P=v=>clamp((v-lo)/(hi-lo)*100,0,100),p1=P(onT),p2=P(offT),mk=(curT!=null&&isFinite(curT))?'<i class="marker" style="left:'+P(curT)+'%"></i>':'';
 return '<div class="hrange"><i class="zcool" style="width:'+p1+'%"></i><i class="zband" style="left:'+p1+'%;width:'+Math.max(0,p2-p1)+'%"></i><i class="zoff" style="left:'+p2+'%"></i>'+mk+'</div>'
 +'<div class="hscale"><span>18&deg;C</span><span>26&deg;C</span><span>34&deg;C</span></div>'
 +'<div class="hlegend"><span><i style="background:#ff7d47"></i>ON &le; '+onT.toFixed(1)+'&deg;</span><span><i style="background:#ffb020"></i>Hold</span><span><i style="background:#45d1ff"></i>OFF &ge; '+offT.toFixed(1)+'&deg;</span></div>'};
function pop(c,h,ms){const p=document.createElement('div');p.className='pop '+c;p.innerHTML=h;$('#pops').appendChild(p);setTimeout(()=>p.remove(),ms||5000)}
const toast=m=>pop('on',esc(m),2500),showErr=m=>pop('err','\u26A0 '+esc(m),9000);
function showEv(e){const cls=e.src=='sensor fault'?'err':(e.on?(e.src=='thermostat'?'heat':'on'):'off');pop(cls,'<b>'+esc(e.name)+'</b> turned '+(e.on?'ON':'OFF')+'<span>'+(SRC[e.src]||'Manual')+' \u00b7 '+e.t+'</span>')}
async function api(p,o){const r=await fetch(p,o);if(r.status===401||r.status===429){if(!p.startsWith('/api/login'))showLogin();throw r.status}if(!r.ok)throw r.status;return r.json()}

document.querySelectorAll('nav button').forEach(b=>b.onclick=()=>go(b.dataset.p));
function go(p){document.querySelectorAll('.pg,nav button').forEach(x=>x.classList.remove('a'));$('#'+p).classList.add('a');document.querySelector('[data-p="'+p+'"]').classList.add('a');
 const F={config:loadCfg,info:loadInfo,upd:loadInfo};if(F[p])F[p]().catch(()=>{});scrollTo(0,0)}

/* ---- home ---- */
function buildTiles(){
 const h=S.htr,hc=(h&&h.en)?h.ch:-1;tkey=S.names.join('|')+'#'+hc;
 $('#sws').innerHTML=S.names.map((n,i)=>{
  const isH=(i===hc),icon=isH?'flame':IC[i];
  const extra=isH?'<i class="spk" style="--x:10px;--d:0s"></i><i class="spk" style="--x:26px;--d:.6s"></i><i class="spk" style="--x:42px;--d:1.1s"></i>':(i==2?'<i class="bub" style="--x:8px;--d:0s"></i><i class="bub" style="--x:24px;--d:.8s"></i><i class="bub" style="--x:40px;--d:1.5s"></i>':'');
  const top=isH?'<span class="badge">Auto</span>':'<span class="tg"></span>';
  return '<div class="tile'+(isH?' htr':'')+'" id="t'+i+'" onclick="tapTile('+i+')">'+top+'<div class="ti">'+ic(icon,'xl'+(i==3&&!isH?' plugi':''))+extra+'</div><div><div class="tn">'+esc(n)+'</div><div class="ts"></div><div class="tx"></div></div></div>';
 }).join('')}
function nextTxt(i){if(!C||!C.sch[i].en)return 'Manual control';if(!/^\d/.test(S.time))return 'Schedule on';
 const t=s=>{const x=s.split(':');return +x[0]*60+ +x[1]},n=t(S.time),a=C.sch[i].on,b=C.sch[i].off;if(a===b)return 'Same on/off time';
 const da=(t(a)-n+1440)%1440,db=(t(b)-n+1440)%1440;return da<db?'On at '+a:'Off at '+b}
function renderHome(){
 const h=S.htr||{en:0,ch:-1,on:24.5,off:25.5,fault:0,paused:0};
 const hc=h.en?h.ch:-1,tk=S.names.join('|')+'#'+hc;
 if(tk!==tkey)buildTiles();
 S.relays.forEach((v,i)=>{
  const t=$('#t'+i),isH=(i===hc);
  t.classList.toggle('on',!!v);t.classList.toggle('fault',!!S.faults[i]||(isH&&!!h.fault));t.classList.toggle('paused',isH&&!!h.paused);
  if(isH){
   const b=t.querySelector('.badge');
   if(h.fault)b.textContent='Fault';else if(h.paused)b.textContent='Paused';else b.textContent='Auto';
   t.querySelector('.ts').textContent=h.fault?'Safe off':(v?(h.paused?'Manual on':'Heating'):(h.paused?'Paused':'Standby'));
   t.querySelector('.tx').textContent=S.faults[i]?'\u26A0 Output fault, check wiring':(h.fault?'\u26A0 Sensor lost \u00b7 tap for options':(h.paused?'Tap to resume auto':'ON '+h.on.toFixed(1)+'\u00b0 \u00b7 OFF '+h.off.toFixed(1)+'\u00b0'));
  }else{
   t.querySelector('.ts').textContent=v?'On':'Off';
   t.querySelector('.tx').textContent=S.faults[i]?'\u26A0 Output fault, check wiring':nextTxt(i);
  }
 });
 $('#clock').textContent=S.time;
 document.querySelectorAll('.bead').forEach((b,i)=>{b.classList.toggle('on',!!S.relays[i]);b.classList.toggle('htr',i===hc)});
 const bn=$('#hbanner');
 if(h.en&&h.fault)bn.innerHTML='<div class="banner err" onclick="openHtrSheet()">'+ic('shield')+'<div class="btxt"><b>Heater turned OFF for safety</b><small>Water probe lost. Check GPIO 4 wiring and the 4.7k resistor.</small></div></div>';
 else if(h.en&&!h.paused&&S.relays[h.ch]&&S.tok)bn.innerHTML='<div class="banner heat" onclick="openHtrSheet()">'+ic('flame')+'<div class="btxt"><b>Heating '+esc(S.names[h.ch])+'</b><small>Water '+S.temp.toFixed(1)+'\u00b0C \u2192 stops at '+h.off.toFixed(1)+'\u00b0C</small></div></div>';
 else bn.innerHTML='';
 $('#htrrow').style.display=h.en?'flex':'none';if(h.en)$('#htrrng').textContent=h.on.toFixed(1)+'\u2013'+h.off.toFixed(1)+' \u00b0C';
 const z=$('#zone'),T=S.temp;
 if(!S.tok){$('#tv').textContent='--';z.className='chip x';z.textContent='No sensor';return}
 $('#tv').textContent=T.toFixed(1);$('#arc').style.strokeDashoffset=389.6*(1-clamp((T-18)/16,0,1));
 if(h.en){
  if(h.fault){z.className='chip x';z.textContent='Sensor fault'}
  else if(S.relays[h.ch]&&!h.paused){z.className='chip h';z.textContent='Heating'}
  else if(T<h.on){z.className='chip c';z.textContent='Below '+h.on.toFixed(1)+'\u00b0'}
  else if(T>h.off){z.className='chip w';z.textContent='Above '+h.off.toFixed(1)+'\u00b0'}
  else{z.className='chip';z.textContent='In range'}
 }else{
  z.className='chip'+(T<RANGE[0]?' c':T>RANGE[1]?' w':'');z.textContent=T<RANGE[0]?'Cool':T>RANGE[1]?'Warm':'In range';
 }
 if($('#hmodal').classList.contains('a'))renderHtrSheet()}
async function poll(){if($('#login').classList.contains('a'))return;
 try{S=await api('/api/state'+(lastEv!=null?'?since='+lastEv:''));$('#dot').className='dot ok'}catch(e){if(e!==401)$('#dot').className='dot bad';return}
 if(lastEv!=null)S.events.forEach(showEv);lastEv=S.evid;
 S.faults.forEach((f,i)=>{if(f&&!prevF[i])showErr(S.names[i]+': output pin is not responding. Check the wiring.');prevF[i]=f});
 if(!C){try{C=await api('/api/config');stats()}catch(e){}}
 renderHome()}
function tapTile(i){if(S&&S.htr&&S.htr.en&&i===S.htr.ch){openHtrSheet();return}tog(i)}
async function tog(i){const t=$('#t'+i),r=document.createElement('i');r.className='rip';t.appendChild(r);setTimeout(()=>r.remove(),700);
 S.relays[i]^=1;renderHome();const d=await api('/api/relay?ch='+i+'&on='+S.relays[i],{method:'POST'});if(d.ok===0)showErr(d.err);poll()}
function openHtrSheet(){renderHtrSheet();$('#hmodal').classList.add('a')}
function renderHtrSheet(){
 if(!S||!S.htr||!S.htr.en){$('#hmodal').classList.remove('a');return}
 const h=S.htr,v=!!S.relays[h.ch];
 const chip=h.fault?'<span class="chip x">Sensor fault &middot; safe off</span>':h.paused?'<span class="chip w">Auto paused</span>':v?'<span class="chip h">Heating</span>':'<span class="chip">Standby</span>';
 $('#hsheet').innerHTML='<div class="row sp"><div style="display:flex;align-items:center;gap:8px">'+ic('flame','lg')+'<div><b>'+esc(S.names[h.ch])+'</b><div class="dim">Socket '+(h.ch+1)+' &middot; Heater thermostat</div></div></div>'+chip+'</div>'
 +'<div class="kv" style="margin-top:10px"><span>Water temperature</span><b>'+(S.tok?S.temp.toFixed(1)+' \u00b0C':'No reading')+'</b></div>'
 +'<div class="kv"><span>Turns ON at or below</span><b>'+h.on.toFixed(1)+' \u00b0C</b></div>'
 +'<div class="kv"><span>Turns OFF at or above</span><b>'+h.off.toFixed(1)+' \u00b0C</b></div>'
 +hRangeBar(h.on,h.off,S.tok?S.temp:null)
 +(h.paused?'<button class="btn h" onclick="setHtrAuto(1)">'+ic('play','sm')+'Resume auto thermostat</button><button class="btn" onclick="togHtrManual()">'+(v?'Turn heater OFF manually':'Turn heater ON manually')+'</button>'
 :'<button class="btn" onclick="togHtrManual()">'+ic('pause','sm')+(v?'Turn OFF &amp; pause auto (water change)':'Turn ON &amp; pause auto')+'</button>')
 +'<button class="btn" onclick="$(\'#hmodal\').classList.remove(\'a\');go(\'config\')">Edit heater settings</button>';
}
async function setHtrAuto(en){await api('/api/heater/auto?en='+en,{method:'POST'});toast(en?'Heater auto resumed':'Heater auto paused');await poll();renderHtrSheet()}
async function togHtrManual(){const h=S.htr,nxt=S.relays[h.ch]?0:1;const d=await api('/api/relay?ch='+h.ch+'&on='+nxt,{method:'POST'});if(d.ok===0){showErr(d.err);return}toast(nxt?'Turned ON (auto paused)':'Turned OFF (auto paused)');await poll();renderHtrSheet()}
async function stats(){try{H=(await api('/api/history')).h}catch(e){return}const v=H.filter(x=>x!=null);if(!v.length)return;
 $('#tmin').textContent=Math.min(...v).toFixed(1)+' \u00b0C';$('#tmax').textContent=Math.max(...v).toFixed(1)+' \u00b0C';
 const l=H.map(x=>x!=null).lastIndexOf(true),d=H[l]-H[Math.max(0,l-30)];$('#ttr').textContent=Math.abs(d)<.2?'Steady':(d>0?'Rising ':'Falling ')+Math.abs(d).toFixed(1)+'\u00b0'}

/* ---- chart ---- */
async function openChart(){$('#modal').classList.add('a');await stats();draw()}
$('#ivl').onclick=e=>{if(!e.target.dataset.m)return;ivl=+e.target.dataset.m;document.querySelectorAll('#ivl button').forEach(b=>b.classList.toggle('a',b===e.target));draw()};
function draw(){const last=H.map(x=>x!=null).lastIndexOf(true),pts=[];
 for(let s=0;s<=last;s+=ivl){const a=H.slice(s,s+ivl).filter(x=>x!=null);if(a.length)pts.push([s,a.reduce((x,y)=>x+y)/a.length])}
 const svg=$('#chart');if(!pts.length){svg.innerHTML='';$('#cstat').textContent='No data yet';return}
 const ys=pts.map(p=>p[1]),h=(S&&S.htr&&S.htr.en)?S.htr:null;
 let mn=Math.min(...ys)-.3,mx=Math.max(...ys)+.3;if(h){mn=Math.min(mn,h.on-.3);mx=Math.max(mx,h.off+.3)}
 const X=m=>32+m/Math.max(last,1)*358,Y=v=>190-(v-mn)/(mx-mn)*165;
 let g='<defs><linearGradient id="cg" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#12e08a" stop-opacity=".5"/><stop offset="1" stop-color="#12e08a" stop-opacity="0"/></linearGradient><linearGradient id="cl" x1="0" y1="0" x2="1" y2="0"><stop offset="0" stop-color="#35d0ff"/><stop offset="1" stop-color="#12e08a"/></linearGradient></defs>';
 for(let k=0;k<=3;k++){const v=mn+(mx-mn)*k/3,y=Y(v);g+='<line x1="32" x2="400" y1="'+y+'" y2="'+y+'" stroke="rgba(255,255,255,.1)"/><text x="0" y="'+(y+4)+'" font-size="10" fill="#8fb0b8">'+v.toFixed(1)+'</text>'}
 if(h){g+='<line x1="32" x2="400" y1="'+Y(h.on)+'" y2="'+Y(h.on)+'" stroke="#ff9447" stroke-width="1.2" stroke-dasharray="4 4"/><line x1="32" x2="400" y1="'+Y(h.off)+'" y2="'+Y(h.off)+'" stroke="#45d1ff" stroke-width="1.2" stroke-dasharray="4 4"/>'}
 for(let k=0;k<=4;k++){const m=Math.round(last*k/4);g+='<text x="'+X(m)+'" y="207" font-size="10" fill="#8fb0b8" text-anchor="'+(k?k==4?'end':'middle':'start')+'">'+pad(m/60|0)+':'+pad(m%60)+'</text>'}
 const ln=pts.map(p=>X(p[0])+','+Y(p[1])).join(' ');
 svg.innerHTML=g+'<polygon fill="url(#cg)" points="'+X(pts[0][0])+',190 '+ln+' '+X(pts[pts.length-1][0])+',190"/><polyline fill="none" stroke="url(#cl)" stroke-width="2.5" stroke-linejoin="round" points="'+ln+'"/>';
 $('#cstat').textContent='Low '+Math.min(...ys).toFixed(1)+' \u00b7 High '+Math.max(...ys).toFixed(1)+' \u00b0C'+(h?' \u00b7 Heater '+h.on.toFixed(1)+'\u2013'+h.off.toFixed(1):'')}

/* ---- config ---- */
function htrValid(onT,offT){
 if(!isFinite(onT)||!isFinite(offT))return 'Enter valid numbers for both temperatures.';
 if(onT<15||offT>35||offT<15||onT>35)return 'Keep temperatures between 15.0 and 35.0 \u00b0C.';
 if(offT<onT+0.2)return 'Turn OFF must be at least 0.2 \u00b0C higher than Turn ON to prevent rapid switching.';
 return ''}
function stepH(id,d){const el=$('#'+id),v=clamp(Math.round(((parseFloat(el.value)||25)+d)*10)/10,15,35);el.value=v.toFixed(1);onHtrUi()}
function buildHPills(){
 const names=[0,1,2,3].map(i=>{const el=$('#n'+i);return el?el.value:(C?C.names[i]:'Socket '+(i+1))});
 $('#h_pills').innerHTML=names.map((n,i)=>'<button type="button" class="pill'+(i===hCh?' a':'')+'" onclick="pickHCh('+i+')">'+ic(i===hCh?'flame':IC[i])+'<div><b>'+esc(n||'Switch '+(i+1))+'</b><small>Socket '+(i+1)+'</small></div></button>').join('')}
function pickHCh(i){hCh=i;onHtrUi()}
function onHtrUi(){
 const en=$('#h_en').checked;$('#h_body').className='hbody '+(en?'on':'off');
 buildHPills();
 const onT=parseFloat($('#h_on').value),offT=parseFloat($('#h_off').value),err=htrValid(onT,offT);
 $('#h_warn').innerHTML=(en&&err)?'<div class="warnmsg">\u26A0 '+esc(err)+'</div>':'';
 $('#h_preview').innerHTML=err?'':hRangeBar(onT,offT,(S&&S.tok)?S.temp:null);
 for(let i=0;i<4;i++){const c=$('#swc'+i),b=$('#schb'+i),lk=$('#schlk'+i);if(!c)continue;
  const isH=(en&&i===hCh);c.classList.toggle('isheat',isH);b.classList.toggle('dimbox',isH);lk.style.display=isH?'flex':'none'}}
async function loadCfg(){C=await api('/api/config');const h=C.heater||{en:0,ch:3,on:24.5,off:25.5};
 hCh=h.ch;$('#h_en').checked=!!h.en;$('#h_on').value=Number(h.on).toFixed(1);$('#h_off').value=Number(h.off).toFixed(1);
 $('#ssid').value=C.ssid||'';
 $('#cfgsw').innerHTML=C.names.map((n,i)=>'<div class="card swcard" id="swc'+i+'"><div class="row" style="gap:12px">'+ic(IC[i],'lg')+'<input type="text" id="n'+i+'" value="'+esc(n)+'" oninput="buildHPills()"></div>'
 +'<div class="schlock" id="schlk'+i+'" style="display:none">'+ic('flame','sm')+'<span>Assigned to Heater thermostat. Schedule is disabled while active.</span></div>'
 +'<div id="schb'+i+'"><div class="row sp" style="margin-top:12px"><span>Run on a schedule</span><label class="sw"><input type="checkbox" id="e'+i+'"'+(C.sch[i].en?' checked':'')+'><i></i></label></div>'
 +'<div class="row"><div><label class="l">Turns on</label><input type="time" id="a'+i+'" value="'+C.sch[i].on+'"></div><div><label class="l">Turns off</label><input type="time" id="b'+i+'" value="'+C.sch[i].off+'"></div></div></div></div>').join('');
 onHtrUi()}
async function saveCfg(){
 const hEn=$('#h_en').checked?1:0,hOn=parseFloat($('#h_on').value),hOff=parseFloat($('#h_off').value);
 if(hEn){const e=htrValid(hOn,hOff);if(e){showErr(e);return}}
 const b={names:[0,1,2,3].map(i=>$('#n'+i).value||'Switch '+(i+1)),
  sch:[0,1,2,3].map(i=>({en:$('#e'+i).checked?1:0,on:$('#a'+i).value||'00:00',off:$('#b'+i).value||'00:00'})),
  heater:{en:hEn,ch:hCh,on:isFinite(hOn)?Math.round(hOn*10)/10:24.5,off:isFinite(hOff)?Math.round(hOff*10)/10:25.5},
  ssid:$('#ssid').value,pass:$('#pass').value};
 const r=await api('/api/config',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(b)});
 if(r.ok===0){showErr(r.err);return}toast('Saved to memory');$('#pass').value='';C=await api('/api/config');poll()}
async function saveAcct(){const b={old:$('#ao').value,id:$('#ai').value.trim(),pass:$('#ap').value};if(b.pass&&b.pass.length<6){showErr('Password needs 6+ characters');return}
 try{await api('/api/account',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(b)});toast('Updated. Log in again.');['ao','ai','ap'].forEach(i=>$('#'+i).value='');logout()}catch(e){showErr('Current password is wrong')}}
async function setTime(){await api('/api/settime',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({epoch:Math.floor(Date.now()/1000)})});toast('Board time set');poll()}

/* ---- info ---- */
async function loadInfo(){const [d,l]=await Promise.all([api('/api/info'),api('/api/log')]);I=d;const m=d.mem;
 const bar=(t,u,tot)=>{const p=Math.round(u/tot*100);return '<div class="mt"><span>'+t+'</span><span>'+kb(u)+' / '+kb(tot)+' ('+p+'%)</span></div><div class="bar"><i class="'+(p>85?'hi':'')+'" style="width:'+p+'%"></i></div>'};
 const grp=(t,i,o)=>'<div class="card"><h3>'+ic(i)+t+'</h3>'+Object.entries(o).map(([k,v])=>'<div class="kv"><span>'+esc(k)+'</span><b>'+esc(v)+'</b></div>').join('')+'</div>';
 const fmt=t=>t?new Date(t*1000).toLocaleString([],{day:'numeric',month:'short',hour:'2-digit',minute:'2-digit'}):'time not known';
 $('#infobox').innerHTML=grp('System','chip',d.sys)
 +'<div class="card"><h3>'+ic('mem')+'Memory</h3>'+bar('RAM in use',m.heapTotal-m.heapFree,m.heapTotal)+bar('Firmware slot',m.sketch,m.sketch+m.otaFree)+bar('Logo files (LittleFS)',m.fsUsed,m.fsTotal)
 +'<div class="kv"><span>Lowest free RAM</span><b>'+kb(m.heapMin)+'</b></div><div class="kv"><span>Largest free block</span><b>'+kb(m.maxBlock)+'</b></div><div class="kv"><span>Flash chip</span><b>'+kb(m.flash)+'</b></div></div>'
 +grp('Heater thermostat','flame',d.heater)
 +grp('Water sensor','thermo',d.sensor)+grp('Network','wifi',d.net)+grp('Time','clock',d.tm)
 +'<div class="card"><h3>'+ic('power')+'Restart history</h3>'+d.boots.map(b=>'<div class="li"><span class="'+(b.bad?'bd':'')+'">#'+b.n+' \u00b7 '+esc(b.r)+(b.bad?' \u26A0':'')+'</span><small>'+fmt(b.t)+'</small></div>').join('')+'</div>'
 +'<div class="card"><h3>'+ic('list')+'Recent activity</h3>'+(l.log.length?l.log.map(e=>'<div class="li"><span>'+esc(e.name)+' '+(e.on?'on':'off')+'</span><small>'+(SRC[e.src]||'Manual')+' \u00b7 '+e.t+'</small></div>').join(''):'<div class="dim">Nothing yet</div>')+'</div>';
 $('#otainfo').innerHTML='<div class="kv"><span>Firmware</span><b>'+esc(d.sys.Firmware)+' ('+kb(m.sketch)+')</b></div><div class="kv"><span>Update slot size</span><b>'+kb(m.otaFree)+'</b></div>'}

/* ---- update / restart ---- */
function doUpdate(){const f=$('#ufile').files[0];if(!f){toast('Choose the .ino.bin file first');return}
 if(I&&f.size>I.mem.otaFree){showErr('This file is '+kb(f.size)+' but only '+kb(I.mem.otaFree)+' fits. Switch the partition scheme (see the guide).');return}
 const x=new XMLHttpRequest(),fd=new FormData();fd.append('f',f,f.name);
 x.upload.onprogress=e=>{const p=e.loaded/e.total*100;$('#ubar').style.width=p+'%';$('#ustat').textContent='Uploading '+p.toFixed(0)+'%'};
 x.onload=()=>{if(x.status==200){$('#ustat').textContent='Installed. Restarting...';back()}else{$('#ustat').textContent='';showErr(x.responseText||'Update failed')}};
 x.onerror=()=>showErr('Connection lost during the upload');x.open('POST','/update');x.send(fd)}
async function back(){await sl(6000);for(let i=0;i<40;i++){try{await fetch('/api/state');location.reload();return}catch(e){await sl(1500)}}}
async function reboot(){if(!confirm('Restart the board?'))return;try{await api('/api/reboot',{method:'POST'})}catch(e){}toast('Restarting...');back()}

/* ---- login ---- */
function showLogin(){const l=$('#login');if(l.classList.contains('a'))return;l.classList.add('a');setTimeout(()=>$('#lid').focus(),50)}
async function login(){$('#lerr').textContent='';
 try{await api('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({id:$('#lid').value.trim(),pass:$('#lpw').value})});
  $('#login').classList.remove('a');$('#lpw').value='';lastEv=null;C=null;poll()}
 catch(e){$('#lerr').textContent=e===429?'Too many attempts. Wait a minute.':'Wrong login ID or password'}}
async function logout(){try{await api('/api/logout',{method:'POST'})}catch(e){}S=null;lastEv=null;C=null;showLogin()}

/* ---- aquarium scene (login = full, home = quiet background) ---- */
function buildSea(el,full){const R=(a,b)=>a+Math.random()*(b-a),h=[],F=(sp,vb,wd,y,t,d,l,o)=>'<div class="fish'+(l?' l':'')+'" style="--y:'+y.toFixed(0)+'%;--t:'+t.toFixed(0)+'s;--d:-'+d.toFixed(1)+'s;opacity:'+o+'"><i><b><svg viewBox="'+vb+'" style="width:'+wd.toFixed(0)+'px"><use href="#f-'+sp+'"/></svg></b></i></div>';
 [[6,'-14deg',9],[32,'6deg',12],[60,'-4deg',10],[82,'12deg',14]].forEach(r=>h.push('<i class="ray" style="left:'+r[0]+'%;--a:'+r[1]+';--t:'+r[2]+'s"></i>'));
 const o=full?1:.4,k=full?1:.7;
 h.push(F('clown','0 0 120 64',R(72,92)*k,R(18,40),R(24,34),R(0,30),Math.random()<.5,o),F('tang','0 0 120 64',R(86,108)*k,R(42,70),R(28,40),R(0,30),Math.random()<.5,o));
 if(full)h.push(F('clown','0 0 120 64',R(60,74),R(52,72),R(30,42),R(0,30),true,o),F('tang','0 0 120 64',R(70,90),R(14,30),R(34,46),R(0,30),false,o));
 const sy=R(20,60),sl=Math.random()<.5,st=R(20,28),sd=R(0,20);for(let i=0;i<(full?7:4);i++)h.push(F('tetra','0 0 60 26',R(34,42)*k,sy+R(-6,6),st+R(-1,1),sd+i*.9,sl,o));
 for(let i=0;i<(full?2:1);i++)h.push('<div class="jelly" style="--x:'+R(8,78).toFixed(0)+'%;--t:'+R(34,50).toFixed(0)+'s;--d:-'+R(0,30).toFixed(0)+'s;opacity:'+(full?.9:.45)+'"><svg viewBox="0 0 80 130" style="width:'+R(60,88).toFixed(0)+'px"><use href="#f-jelly"/></svg></div>');
 for(let i=0;i<(full?20:9);i++)h.push('<i class="bu" style="--x:'+R(2,96).toFixed(0)+'%;--s:'+R(5,16).toFixed(0)+'px;--t:'+R(8,18).toFixed(0)+'s;--d:-'+R(0,16).toFixed(0)+'s;--dx:'+R(-30,30).toFixed(0)+'px"></i>');
 if(full){h.push('<div class="sand"></div>');for(let i=0;i<8;i++)h.push('<div class="weed" style="--x:'+(i*13+R(-3,3)).toFixed(0)+'%;--w:'+R(28,52).toFixed(0)+'px;--t:'+R(3,5).toFixed(1)+'s"><svg viewBox="0 0 40 120"><use href="#f-weed"/></svg></div>')}
 el.innerHTML=h.join('')}
buildSea($('#sea'),false);buildSea($('#loginSea'),true);
poll();setInterval(poll,2000);setInterval(stats,60000);
</script></body></html>)WEB";
