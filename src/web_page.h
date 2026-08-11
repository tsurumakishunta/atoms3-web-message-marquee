#pragma once

#include <Arduino.h>

const char INDEX_HTML[] PROGMEM = R"HTML(<!doctype html>
<html lang="ja">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<meta name="theme-color" content="#07060d">
<title>一文字電光掲示板</title>
<style>
:root{color-scheme:dark;font-family:"Courier New","Yu Gothic",monospace;--light:#d8ff72;--dim:#7f9d52;--ink:#07060d;--rock:#211b31;--edge:#5b4e71}
*{box-sizing:border-box}
body{min-height:100vh;margin:0;overflow-x:hidden;display:grid;place-items:center;padding:54px 0 58px;color:#f5f0d8;background:#0b0924;background-image:radial-gradient(ellipse at 50% 22%,#29204d 0,#151138 38%,#09071d 76%),repeating-linear-gradient(0deg,transparent 0 3px,#0002 3px 4px);image-rendering:pixelated}
.night,.night:before,.night:after{position:fixed;z-index:0;left:0;width:100%;pointer-events:none;content:""}
.night{inset:0;background:radial-gradient(circle at 9% 14%,#e7ff9a 0 2px,transparent 3px),radial-gradient(circle at 79% 10%,#d5ff72 0 2px,transparent 3px),radial-gradient(circle at 25% 29%,#7560a3 0 1px,transparent 2px),radial-gradient(circle at 91% 32%,#ba7446 0 2px,transparent 3px),radial-gradient(circle at 64% 24%,#5e4d88 0 2px,transparent 3px);opacity:.9}
.night:before{bottom:0;height:43vh;min-height:230px;background:radial-gradient(circle,#b9ea65 0 1px,transparent 2px) 4px 7px/17px 19px,radial-gradient(circle,#b77842 0 1px,transparent 2px) 9px 3px/23px 21px,linear-gradient(#17152f,#090817);clip-path:polygon(0 43%,5% 43%,5% 26%,11% 26%,11% 54%,16% 54%,16% 34%,22% 34%,22% 17%,27% 17%,27% 49%,33% 49%,33% 30%,39% 30%,39% 59%,44% 59%,44% 38%,51% 38%,51% 22%,57% 22%,57% 50%,63% 50%,63% 32%,69% 32%,69% 57%,75% 57%,75% 27%,81% 27%,81% 45%,87% 45%,87% 18%,93% 18%,93% 48%,100% 48%,100% 100%,0 100%);filter:drop-shadow(0 -5px 0 #292147)}
.night:after{bottom:0;height:22vh;min-height:120px;background:repeating-linear-gradient(90deg,#b9ef69 0 2px,#527249 2px 4px,transparent 4px 8px),linear-gradient(#26374a,#090814);clip-path:polygon(0 55%,6% 43%,12% 58%,18% 31%,25% 50%,32% 39%,39% 61%,46% 35%,53% 54%,60% 28%,67% 52%,74% 36%,82% 59%,89% 33%,95% 50%,100% 41%,100% 100%,0 100%);opacity:.8}
.stars{position:fixed;z-index:1;inset:0;pointer-events:none;background:radial-gradient(circle,#d9ff7b 0 1px,transparent 2px) 7px 11px/43px 47px,radial-gradient(circle,#746199 0 1px,transparent 2px) 3px 5px/61px 53px;mask-image:linear-gradient(#000 4%,#000 62%,transparent 84%);opacity:.65}
main{position:relative;z-index:2;width:min(92vw,500px);padding:18px;background:#171225eF;border:3px solid #514664;clip-path:polygon(12px 0,calc(100% - 12px) 0,100% 12px,100% calc(100% - 12px),calc(100% - 12px) 100%,12px 100%,0 calc(100% - 12px),0 12px);box-shadow:0 0 0 4px #090711,0 16px 0 #040307,0 24px 50px #000c}
header{padding:5px 3px 17px;border-bottom:3px dashed #493d5c;text-align:center}
h1{margin:0;color:#fffbdc;font-size:clamp(1.55rem,7vw,2.15rem);line-height:1.15;letter-spacing:.04em;text-shadow:3px 3px #3e3157,0 0 12px #8e77ba66}
.tagline{margin:7px 0 0;color:#a99cbb;font-size:.76rem;letter-spacing:.04em}
.panel{margin-top:16px;padding:15px 14px 14px;background:#05050b;border:3px solid #c9c1a7;box-shadow:inset 0 0 0 3px #292235,5px 5px #0a0710}
label{display:block;margin:0 0 8px;color:#f4efd4;font-size:.9rem;font-weight:700}
label:before{content:"▶ ";color:var(--light)}
textarea{display:block;width:100%;height:96px;resize:none;padding:12px;border:0;border-left:4px solid #665775;border-bottom:4px solid #30283e;outline:0;color:#fffbdc;background:#151020;font:700 1rem/1.6 "Courier New","Yu Gothic",monospace;caret-color:var(--light);border-radius:0}
textarea:focus{border-left-color:var(--light);box-shadow:inset 0 0 0 2px #455a32}
.under{display:flex;justify-content:space-between;gap:10px;margin-top:7px;color:#8d819e;font-size:.74rem}
#count{color:var(--light)}
.speed{margin-top:16px;padding-top:13px;border-top:2px dotted #40354f}
.speed label{display:flex;justify-content:space-between;gap:8px;align-items:center}
.speed output{min-width:88px;text-align:right;color:var(--light);font-size:.78rem}
input[type="range"]{width:100%;height:22px;margin:1px 0 0;accent-color:var(--light);cursor:pointer}
.ticks{display:flex;justify-content:space-between;margin-top:-2px;color:#70647e;font-size:.64rem}
button{width:100%;margin-top:14px;padding:13px 8px;border:3px solid #efffb7;border-radius:0;color:#0d1010;background:var(--light);font:900 .95rem "Courier New","Yu Gothic",monospace;letter-spacing:.05em;box-shadow:inset -4px -4px #789449,inset 4px 4px #f5ffc9,5px 5px #221b2c;cursor:pointer}
button:hover{filter:brightness(1.08)}button:active{transform:translate(3px,3px);box-shadow:inset -4px -4px #789449,inset 4px 4px #f5ffc9,2px 2px #221b2c}button:disabled{filter:saturate(.2);cursor:wait}
#status{min-height:1.4em;margin:14px 2px 0;color:#d7b978;text-align:center;font-size:.8rem}
#status.ok{color:var(--light)}#status.bad{color:#ff9d91}
.foot{margin:13px 0 0;text-align:center;color:#766b87;font-size:.66rem}.foot:before,.foot:after{content:" ◆ ";color:#4c7041}
@media(max-width:390px){body{padding-top:45px}main{padding:13px}.panel{padding:13px 11px}}
@media(prefers-reduced-motion:no-preference){.stars{animation:twinkle 2.8s steps(2,end) infinite}@keyframes twinkle{50%{opacity:.4}}}
</style>
</head>
<body>
<div class="night" aria-hidden="true"></div><div class="stars" aria-hidden="true"></div>
<main>
  <header>
    <h1>一文字電光掲示板</h1><p class="tagline">ひと文字ずつ、光って流れる。</p>
  </header>
  <section class="panel">
    <label for="message">ながす　ことば</label>
    <textarea id="message" maxlength="80" placeholder="一文字ずつ流したい言葉を入力" spellcheck="false"></textarea>
    <div class="under"><span>80文字まで</span><span id="count">0 / 80</span></div>
    <div class="speed">
      <label for="speed">ながれる　はやさ <output id="speedValue">200 px/秒</output></label>
      <input id="speed" type="range" min="10" max="200" step="2" value="200">
      <div class="ticks" aria-hidden="true"><span>ゆっくり</span><span>はやい</span></div>
    </div>
    <button id="send" type="button">夜空へ　ながす</button>
    <p id="status" role="status" aria-live="polite">入力を　まっています。</p>
  </section>
  <p class="foot">LCDを押すと IPアドレスを表示</p>
</main>
<script>
const input=document.querySelector('#message'),count=document.querySelector('#count'),speed=document.querySelector('#speed'),speedValue=document.querySelector('#speedValue'),send=document.querySelector('#send'),status=document.querySelector('#status'),MAX=80;
const chars=s=>Array.from(s);
function update(){const a=chars(input.value);if(a.length>MAX)input.value=a.slice(0,MAX).join('');count.textContent=chars(input.value).length+' / '+MAX}
function updateSpeed(){speedValue.textContent=speed.value+' px/秒'}
function say(text,kind=''){status.textContent=text;status.className=kind}
input.addEventListener('input',update);speed.addEventListener('input',updateSpeed);
input.addEventListener('keydown',e=>{if(e.key==='Enter'&&(e.ctrlKey||e.metaKey)){e.preventDefault();send.click()}});
send.addEventListener('click',async()=>{const message=input.value.trim();if(!message){say('ことばが　まだ　からっぽです。','bad');return}send.disabled=true;say('夜空へ　はこんでいます…');try{const r=await fetch('/api/message',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:new URLSearchParams({message,speed:speed.value})});const d=await r.json();if(!r.ok)throw Error(d.error||'send failed');input.value=d.message;speed.value=d.speed;update();updateSpeed();say('一文字ずつ　流れはじめました。','ok')}catch(e){say('うまく　とどきませんでした。','bad')}finally{send.disabled=false}});
(async()=>{try{const r=await fetch('/api/message',{cache:'no-store'});if(!r.ok)throw Error();const d=await r.json();input.value=d.message||'';speed.value=d.speed||200;update();updateSpeed()}catch(e){say('ATOM S3を　みつけられません。','bad')}})();
</script>
</body>
</html>)HTML";
