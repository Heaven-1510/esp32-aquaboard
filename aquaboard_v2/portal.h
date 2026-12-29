// portal.h - the AquaBoard Wi-Fi setup hotspot page.
// Lives in a .h file so Arduino's sketch preprocessor doesn't try to parse the JS inside R"HTML(...)HTML".
// Reuses ANIM_CSS (animations.h) and ICON_SPRITE (icons.h) from flash so no assets are duplicated.
#pragma once
#include "icons.h"
#include "animations.h"

const char PORTAL_HEAD[] PROGMEM = R"HTML(<!DOCTYPE html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover"><title>AquaBoard Setup</title>
<meta name="theme-color" content="#04121a"><style>
:root{--ink:#eaf6f8;--dim:#96b8c4;--line:rgba(255,255,255,.18);--c1:#3fe0ff;--c2:#8b5cf6;--bad:#ff5d6c;--warn:#ffb020;--heat1:#ff9447;--heat2:#f24d4d;--ok:#19f0a0}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}html,body{margin:0;background:#030a1e}
body{min-height:100vh;color:var(--ink);font:15px/1.4 system-ui,-apple-system,"Segoe UI",sans-serif;padding:calc(16px + env(safe-area-inset-top)) 16px calc(36px + env(safe-area-inset-bottom))}
#sea{position:fixed;inset:0;z-index:0;overflow:hidden;pointer-events:none;background:linear-gradient(180deg,#48c8ef 0%,#1274b5 24%,#083a6e 52%,#041a40 78%,#030a1e 100%)}
#sea:after{content:"";position:absolute;inset:0;background:radial-gradient(ellipse at 88% 104%,rgba(139,92,246,.38),transparent 55%),radial-gradient(ellipse at 10% -6%,rgba(63,224,255,.32),transparent 50%)}
.wrap{position:relative;z-index:2;max-width:520px;margin:0 auto}
.ser{font-family:Georgia,"Times New Roman",serif;font-style:italic;font-weight:400;background:linear-gradient(90deg,var(--c1),var(--c2));-webkit-background-clip:text;background-clip:text;color:transparent}
.top{display:flex;align-items:center;justify-content:space-between;padding:4px 4px 12px}
.brand{display:flex;align-items:center;gap:9px}.brand .ic{color:var(--c1)}.brand b{font-weight:300;font-size:25px;letter-spacing:.3px}
.pillap{display:inline-flex;align-items:center;gap:6px;padding:5px 11px;border-radius:99px;font-size:11px;font-weight:600;letter-spacing:.05em;background:rgba(255,255,255,.12);border:1px solid var(--line);color:var(--ink)}
.pillap i{width:7px;height:7px;border-radius:50%;background:var(--c1);box-shadow:0 0 8px var(--c1)}
.ic{width:20px;height:20px;fill:none;stroke:currentColor;stroke-width:1.8;stroke-linecap:round;stroke-linejoin:round;flex:none}.ic.lg{width:28px;height:28px}
.card{background:linear-gradient(145deg,rgba(255,255,255,.18),rgba(255,255,255,.06));border:1px solid var(--line);border-radius:26px;padding:18px;margin-bottom:14px;backdrop-filter:blur(20px);-webkit-backdrop-filter:blur(20px);box-shadow:0 16px 46px rgba(0,12,38,.42),inset 0 1px 0 rgba(255,255,255,.32)}
.card h2{margin:0 0 10px;font-size:12px;font-weight:600;letter-spacing:.12em;text-transform:uppercase;color:#d6edf5;display:flex;align-items:center;gap:8px}.card h2 .ic{color:var(--c1)}
.htrc h2 .ic{color:#ffaa6e}
.sub{font-size:13px;color:rgba(234,246,248,.78);margin:-4px 0 10px}
select,input[type=text],input[type=password],input[type=time],input[type=number],input[type=file]{width:100%;font:inherit;color:var(--ink);background:rgba(4,16,38,.42);border:1px solid var(--line);border-radius:14px;padding:11px 13px;margin:4px 0;outline:none}
input:focus,select:focus{border-color:var(--c1)}input::placeholder{color:rgba(255,255,255,.55)}select option{background:#091d3a;color:var(--ink)}
label.l{display:block;font-size:12px;color:rgba(234,246,248,.72);margin:8px 0 2px}
.btn{display:flex;align-items:center;justify-content:center;gap:7px;width:100%;padding:13px;margin-top:9px;border:1px solid rgba(255,255,255,.16);border-radius:16px;font:inherit;font-weight:600;cursor:pointer;color:var(--ink);background:rgba(255,255,255,.11);transition:.2s}
.btn:active{transform:scale(.98)}.btn.p{background:linear-gradient(135deg,var(--c1),var(--c2));color:#06122c;border-color:transparent}.btn.d{background:rgba(255,93,108,.18);color:#ffb0b8;border-color:rgba(255,93,108,.36)}
.row{display:flex;gap:10px;align-items:center}.row>*{flex:1;min-width:0}.sp{justify-content:space-between}
.sw{position:relative;flex:none!important;width:44px;height:25px;cursor:pointer}.sw input{opacity:0;width:0;height:0}.sw i{position:absolute;inset:0;border-radius:99px;background:rgba(255,255,255,.2);transition:.3s}.sw i:after{content:"";position:absolute;top:3px;left:3px;width:19px;height:19px;border-radius:50%;background:#fff;transition:.3s}.sw input:checked+i{background:linear-gradient(135deg,var(--c1),var(--c2))}.sw input:checked+i:after{transform:translateX(19px)}.sw.heat input:checked+i{background:linear-gradient(135deg,var(--heat1),var(--heat2))}
.swblk{padding:12px;border-radius:18px;background:rgba(4,16,38,.28);border:1px solid rgba(255,255,255,.12);margin-top:10px}
.swblk.htr{border-color:rgba(255,148,71,.4);background:linear-gradient(145deg,rgba(255,148,71,.14),rgba(4,16,38,.32))}
.ipbox{display:none;margin-top:12px;padding:14px;border-radius:18px;background:linear-gradient(135deg,rgba(25,240,160,.2),rgba(63,224,255,.14));border:1px solid rgba(25,240,160,.45);text-align:center}
.ipbox.a{display:block}.ipbox b{display:block;font-size:30px;font-weight:300;letter-spacing:-.5px;color:#eafff6;margin:2px 0}.ipbox small{color:rgba(234,246,248,.85);font-size:13px}
.bar{height:9px;border-radius:9px;background:rgba(255,255,255,.12);overflow:hidden;margin:10px 0 6px}.bar i{display:block;height:100%;border-radius:9px;background:linear-gradient(90deg,var(--c1),var(--c2));transition:width .3s}
.m{font-size:13px;color:rgba(234,246,248,.76);margin-top:8px}.m.ok{color:#86ffd0}.m.err{color:#ffb0b8}
)HTML";

const char PORTAL_BODY[] PROGMEM = R"HTML(
<div id="sea"></div>
<div class="wrap">
 <div class="top">
  <div class="brand"><svg class="ic lg"><use href="#i-drop"/></svg><b>Aqua<i class="ser">Board</i></b></div>
  <span class="pillap"><i></i>Setup Wi-Fi</span>
 </div>
 <div class="card">
  <h2><svg class="ic"><use href="#i-wifi"/></svg>Connect to Home Wi-Fi</h2>
  <div class="sub">Pick your 2.4 GHz network so your tank is online from anywhere.</div>
  <label class="l">Nearby networks</label>
  <select id="net"></select>
  <button class="btn" onclick="scan()">Rescan networks</button>
  <label class="l">Wi-Fi password</label>
  <input id="pw" type="password" placeholder="Enter network password">
  <button class="btn p" onclick="conn()">Connect</button>
  <div id="st" class="m">Ready to connect</div>
  <div id="ipbox" class="ipbox"><small>Open this address on your home Wi-Fi</small><b id="ip"></b><small id="hint"></small></div>
 </div>
 <div class="card htrc">
  <h2><svg class="ic"><use href="#i-sliders"/></svg>Switches &amp; Heater</h2>
  <div class="sub">Adjust socket names, schedules, or heater settings offline.</div>
  <div id="cfg"></div>
  <button class="btn" id="cfgbtn" onclick="loadCfg()">Load switch &amp; heater settings</button>
 </div>
 <div class="card">
  <h2><svg class="ic"><use href="#i-up"/></svg>Update Firmware</h2>
  <select id="ut"><option value="">Firmware (.ino.bin)</option><option value="fs">Icons / assets (LittleFS .bin)</option></select>
  <input type="file" id="uf" accept=".bin">
  <div class="bar"><i id="ub" style="width:0"></i></div>
  <div id="us" class="m">Choose a compiled .bin file to install.</div>
  <button class="btn p" onclick="upd()">Upload and install</button>
 </div>
 <div class="card">
  <h2><svg class="ic"><use href="#i-power"/></svg>Device</h2>
  <div class="row">
   <button class="btn" style="margin-top:0" onclick="if(confirm('Restart the board?'))fetch('/portal/reboot',{method:'POST'})">Restart</button>
   <button class="btn d" style="margin-top:0" onclick="fr()">Factory reset</button>
  </div>
  <div class="m">Factory reset erases Wi-Fi, switch names, schedules, and heater settings.</div>
 </div>
</div>
<script>
const $=s=>document.querySelector(s),sl=t=>new Promise(r=>setTimeout(r,t)),esc=s=>String(s).replace(/[&<>"]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;'}[c]));
let busy=0,cNames=[];
async function j(p,o){return(await fetch(p,o)).json()}
function buildSea(el){const R=(a,b)=>a+Math.random()*(b-a),h=[],F=(sp,vb,wd,y,t,d,l,o)=>'<div class="fish'+(l?' l':'')+'" style="--y:'+y.toFixed(0)+'%;--t:'+t.toFixed(0)+'s;--d:-'+d.toFixed(1)+'s;opacity:'+o+'"><i><b><svg viewBox="'+vb+'" style="width:'+wd.toFixed(0)+'px"><use href="#f-'+sp+'"/></svg></b></i></div>';
 [[6,'-14deg',9],[32,'6deg',12],[60,'-4deg',10],[82,'12deg',14]].forEach(r=>h.push('<i class="ray" style="left:'+r[0]+'%;--a:'+r[1]+';--t:'+r[2]+'s"></i>'));
 h.push(F('clown','0 0 120 64',R(66,84),R(18,38),R(24,34),R(0,30),Math.random()<.5,.85),F('tang','0 0 120 64',R(76,96),R(44,70),R(28,40),R(0,30),Math.random()<.5,.85));
 const sy=R(22,60),dir=Math.random()<.5,st=R(20,28),sd=R(0,20);for(let i=0;i<5;i++)h.push(F('tetra','0 0 60 26',R(30,38),sy+R(-6,6),st+R(-1,1),sd+i*.9,dir,.8));
 h.push('<div class="jelly" style="--x:'+R(10,76).toFixed(0)+'%;--t:'+R(36,48).toFixed(0)+'s;--d:-'+R(0,28).toFixed(0)+'s;opacity:.75"><svg viewBox="0 0 80 130" style="width:'+R(56,78).toFixed(0)+'px"><use href="#f-jelly"/></svg></div>');
 for(let i=0;i<14;i++)h.push('<i class="bu" style="--x:'+R(2,96).toFixed(0)+'%;--s:'+R(5,14).toFixed(0)+'px;--t:'+R(8,18).toFixed(0)+'s;--d:-'+R(0,16).toFixed(0)+'s;--dx:'+R(-28,28).toFixed(0)+'px"></i>');
 h.push('<div class="sand"></div>');for(let i=0;i<6;i++)h.push('<div class="weed" style="--x:'+(i*17+R(-3,3)).toFixed(0)+'%;--w:'+R(28,48).toFixed(0)+'px;--t:'+R(3.2,5).toFixed(1)+'s"><svg viewBox="0 0 40 120"><use href="#f-weed"/></svg></div>');
 el.innerHTML=h.join('')}
async function scan(){const s=$('#net');s.innerHTML='<option>Scanning...</option>';
 for(let i=0;i<15;i++){try{const d=await j('/portal/scan');if(d.nets){s.innerHTML='';
  if(!d.nets.length)s.add(new Option('No networks found',''));
  d.nets.forEach(n=>s.add(new Option(n.ssid+' ('+n.rssi+' dBm)'+(n.open?'':' \uD83D\uDD12'),n.ssid)));return}}catch(e){}await sl(1000)}
 s.innerHTML='<option value="">Scan failed, tap Rescan</option>'}
async function conn(){const ssid=$('#net').value;if(!ssid)return;busy=1;$('#st').className='m';$('#st').textContent='Connecting to '+ssid+'...';$('#ipbox').classList.remove('a');
 try{await j('/portal/connect',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({ssid,pass:$('#pw').value})})}catch(e){}poll()}
async function poll(){for(let i=0;i<40;i++){try{const d=await j('/portal/status');
  if(d.state=='connected'){busy=0;$('#st').className='m ok';$('#st').textContent='Connected to '+d.ssid;$('#ip').textContent='http://'+d.ip;$('#hint').textContent='Reconnect your phone to '+d.ssid+' to open AquaBoard.';$('#ipbox').classList.add('a');return}
  if(d.state=='failed'){busy=0;$('#st').className='m err';$('#st').textContent='Could not connect. Check the password and try again.';return}
  if(d.state=='idle'&&!busy)return;$('#st').className='m';$('#st').textContent='Connecting...'}catch(e){$('#st').textContent='Connecting... (this page may reconnect for a moment)'}await sl(1500)}}
async function loadCfg(){const c=await j('/api/config');cNames=c.names;const h=c.heater||{en:0,ch:3,on:24.5,off:25.5};
 const opts=c.names.map((n,i)=>'<option value="'+i+'"'+(i==h.ch?' selected':'')+'>Socket '+(i+1)+' \u00b7 '+esc(n)+'</option>').join('');
 $('#cfg').innerHTML='<div class="swblk htr"><div class="row sp"><b style="font-size:14px">Heater Thermostat</b><label class="sw heat"><input type="checkbox" id="h_en"'+(h.en?' checked':'')+'><i></i></label></div>'
 +'<label class="l">Heater socket</label><select id="h_ch">'+opts+'</select>'
 +'<div class="row"><div><label class="l">ON below (&deg;C)</label><input type="number" id="h_on" step="0.1" min="15" max="35" value="'+Number(h.on).toFixed(1)+'"></div><div><label class="l">OFF at (&deg;C)</label><input type="number" id="h_off" step="0.1" min="15" max="35" value="'+Number(h.off).toFixed(1)+'"></div></div></div>'
 +c.names.map((n,i)=>'<div class="swblk"><input type="text" id="n'+i+'" value="'+esc(n)+'"><div class="row sp" style="margin-top:8px"><span class="m" style="margin:0">Schedule</span><label class="sw"><input type="checkbox" id="e'+i+'"'+(c.sch[i].en?' checked':'')+'><i></i></label></div><div class="row"><input type="time" id="a'+i+'" value="'+c.sch[i].on+'"><input type="time" id="b'+i+'" value="'+c.sch[i].off+'"></div></div>').join('')
 +'<button class="btn p" onclick="saveCfg()">Save switch &amp; heater settings</button>';
 $('#cfgbtn').style.display='none'}
async function saveCfg(){const b={names:[0,1,2,3].map(i=>$('#n'+i).value||'Switch '+(i+1)),sch:[0,1,2,3].map(i=>({en:$('#e'+i).checked?1:0,on:$('#a'+i).value||'00:00',off:$('#b'+i).value||'00:00'})),heater:{en:$('#h_en').checked?1:0,ch:+$('#h_ch').value,on:parseFloat($('#h_on').value),off:parseFloat($('#h_off').value)}};
 const r=await j('/api/config',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(b)});alert(r.ok===0?r.err:'Saved')}
function upd(){const f=$('#uf').files[0];if(!f){alert('Choose a .bin file first');return}const x=new XMLHttpRequest(),fd=new FormData();fd.append('f',f,f.name);
 x.upload.onprogress=e=>{const p=(e.loaded/e.total*100);$('#ub').style.width=p+'%';$('#us').textContent='Uploading '+p.toFixed(0)+'%'};
 x.onload=()=>{if(x.status==200){$('#us').className='m ok';$('#us').textContent='Installed. The board is restarting...'}else{$('#us').className='m err';$('#us').textContent='Failed: '+x.responseText}};
 x.onerror=()=>{$('#us').className='m err';$('#us').textContent='Connection lost'};x.open('POST','/update'+($('#ut').value?'?type=fs':''));x.send(fd)}
function fr(){if(confirm('Erase ALL settings and restart?'))fetch('/portal/reset',{method:'POST'}).then(()=>alert('Resetting. Reconnect to the aquaboard control Wi-Fi.'))}
buildSea($('#sea'));scan();poll();
</script></body></html>)HTML";
