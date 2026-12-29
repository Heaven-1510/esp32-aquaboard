// animations.h - all motion for the web app (CSS), used by webpage.h and the Wi-Fi setup portal
#pragma once
const char ANIM_CSS[] PROGMEM = R"ANIM(
@keyframes drift{0%,100%{background-position:0% 0%}50%{background-position:100% 100%}}
@keyframes fadeup{from{opacity:0;transform:translateY(14px)}}
@keyframes pin{from{opacity:0;transform:translateY(-18px) scale(.96)}}
@keyframes glow{0%,100%{filter:drop-shadow(0 0 3px rgba(255,236,150,.7))}50%{filter:drop-shadow(0 0 12px rgba(255,236,150,1))}}
@keyframes hglow{0%,100%{filter:drop-shadow(0 0 4px rgba(255,214,150,.75));transform:scale(1)}50%{filter:drop-shadow(0 0 14px rgba(255,244,200,1));transform:scale(1.07)}}
@keyframes pulse{0%,100%{box-shadow:0 0 0 0 rgba(18,224,138,.35)}50%{box-shadow:0 10px 38px 2px rgba(18,224,138,.35)}}
@keyframes hpulse{0%,100%{box-shadow:0 0 0 0 rgba(255,122,47,.38)}50%{box-shadow:0 10px 38px 2px rgba(255,94,58,.42)}}
@keyframes faultpulse{0%,100%{box-shadow:inset 0 0 0 2px #ff5d6c,0 0 0 0 rgba(255,93,108,.35)}50%{box-shadow:inset 0 0 0 2px #ff5d6c,0 0 20px 2px rgba(255,93,108,.45)}}
@keyframes rise{0%{transform:translateY(0) scale(.5);opacity:0}25%{opacity:.9}100%{transform:translateY(-52px) scale(1.1);opacity:0}}
@keyframes heat{0%{transform:translateY(4px) scale(.6);opacity:0}35%{opacity:.85}100%{transform:translateY(-38px) scale(1.2);opacity:0}}
@keyframes ripple{from{transform:scale(0);opacity:.45}to{transform:scale(4);opacity:0}}
@keyframes sway{0%,100%{transform:rotate(-5deg)}50%{transform:rotate(5deg)}}
@keyframes spin{to{transform:rotate(360deg)}}
@keyframes blink{50%{opacity:.35}}
.pg.a{animation:fadeup .4s ease both}
.card{animation:fadeup .5s ease both}.card:nth-child(2){animation-delay:.06s}.card:nth-child(3){animation-delay:.12s}.card:nth-child(4){animation-delay:.18s}
.pop{animation:pin .3s ease}
.tile.on{animation:pulse 3.2s ease-in-out infinite}
.tile.htr.on{animation:hpulse 2.4s ease-in-out infinite}
.tile.fault{animation:faultpulse 1.8s ease-in-out infinite}
.tile.on .ti .ic{animation:glow 2.4s ease-in-out infinite}
.tile.htr.on .ti .ic{animation:hglow 1.9s ease-in-out infinite}
.tile.on .ti .ic.plugi{animation:sway 2.8s ease-in-out infinite}
.ti{position:relative;width:60px;height:48px}
.bub{position:absolute;bottom:2px;left:var(--x);width:8px;height:8px;border-radius:50%;border:1.5px solid rgba(3,38,26,.6);opacity:0}
.tile.on .bub{animation:rise 2.3s var(--d) ease-in infinite}
.spk{position:absolute;bottom:4px;left:var(--x);width:6px;height:6px;border-radius:50%;background:rgba(255,244,214,.85);opacity:0}
.tile.htr.on .spk{animation:heat 1.8s var(--d) ease-out infinite}
.rip{position:absolute;left:50%;top:50%;width:60px;height:60px;margin:-30px;border-radius:50%;background:rgba(255,255,255,.5);pointer-events:none;animation:ripple .7s ease-out forwards}
.dot.ok{animation:blink 2.6s ease-in-out infinite}
.spin{animation:spin 1s linear infinite}
nav button.a .ic{transform:translateY(-1px) scale(1.12)}
nav button .ic{transition:transform .3s}
.marker{transition:left .8s ease}
@keyframes swim{from{transform:translateX(-30vw)}to{transform:translateX(130vw)}}
@keyframes swimL{from{transform:translateX(130vw)}to{transform:translateX(-30vw)}}
@keyframes bob{from{transform:translateY(-12px)}to{transform:translateY(12px)}}
@keyframes wag{from{transform:skewY(-4deg) rotate(-2deg)}to{transform:skewY(4deg) rotate(2deg)}}
@keyframes raysw{from{transform:rotate(calc(var(--a) - 5deg))}to{transform:rotate(calc(var(--a) + 5deg))}}
@keyframes bubup{0%{transform:translate(0,0);opacity:0}10%{opacity:.9}100%{transform:translate(var(--dx),-115vh);opacity:.15}}
@keyframes jfloat{from{transform:translate(0,0)}50%{transform:translate(34px,-62vh)}to{transform:translate(-24px,-128vh)}}
@keyframes jpulse{0%,100%{transform:scale(1,1)}50%{transform:scale(1.14,.86)}}
@keyframes weeds{from{transform:rotate(-7deg)}to{transform:rotate(7deg)}}
@keyframes spinr{to{transform:rotate(360deg)}}
.ray{position:absolute;top:-12%;width:20vw;height:125%;background:linear-gradient(180deg,rgba(255,255,255,.34),rgba(255,255,255,0) 72%);transform-origin:top center;filter:blur(7px);mix-blend-mode:screen;animation:raysw var(--t) ease-in-out infinite alternate}
.fish{position:absolute;left:0;top:var(--y);animation:swim var(--t) linear var(--d) infinite;will-change:transform}.fish.l{animation-name:swimL}
.fish>i{display:block;animation:bob 3.6s ease-in-out infinite alternate}.fish>i>b{display:block}.fish.l>i>b{transform:scaleX(-1)}
.fish svg{display:block;height:auto;animation:wag .55s ease-in-out infinite alternate;transform-origin:30% 50%;filter:drop-shadow(0 4px 6px rgba(0,20,60,.35))}
.jelly{position:absolute;left:var(--x);bottom:-30vh;animation:jfloat var(--t) ease-in-out var(--d) infinite;filter:drop-shadow(0 0 14px rgba(159,123,255,.7))}
.jelly svg{display:block;height:auto;animation:jpulse 3s ease-in-out infinite;transform-origin:50% 22%}
.bu{position:absolute;bottom:-24px;left:var(--x);width:var(--s);height:var(--s);border-radius:50%;border:1px solid rgba(255,255,255,.55);background:radial-gradient(circle at 30% 30%,rgba(255,255,255,.65),transparent 55%);animation:bubup var(--t) linear var(--d) infinite}
.weed{position:absolute;bottom:0;left:var(--x);width:var(--w);transform-origin:bottom center;animation:weeds var(--t) ease-in-out infinite alternate}.weed svg{display:block;width:100%;height:auto}
.sand{position:absolute;left:-10%;right:-10%;bottom:-6vh;height:20vh;background:radial-gradient(ellipse at 50% 100%,#d8c08a 0%,rgba(160,130,80,.75) 42%,transparent 72%)}
@media (prefers-reduced-motion:reduce){*{animation:none!important;transition:none!important}}
)ANIM";
