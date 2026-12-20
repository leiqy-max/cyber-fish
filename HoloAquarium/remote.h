#pragma once
const char remotePage[] PROGMEM = R"PAGE(<!doctype html>
<html lang="zh-CN"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover"><meta name="theme-color" content="#09161d"><title>浮光 · 草缸与花火</title>
<style>
:root{color-scheme:dark;--ink:#ecf6f7;--sub:#9cb3bb;--a:#71ebcc;--muted:#1a303a;--line:#26404a;font:15px -apple-system,BlinkMacSystemFont,"PingFang SC",sans-serif;color:var(--ink);background:#08131b}
*{box-sizing:border-box}body{margin:0;background:radial-gradient(ellipse at 80% 0,#103438,transparent 55%);min-height:100vh}body.night{--a:#d7b0ff;background:radial-gradient(ellipse at 80% 0,#312143,transparent 50%)}
main{margin:auto;padding:calc(18px + env(safe-area-inset-top)) 19px calc(28px + env(safe-area-inset-bottom));max-width:470px}
header,.bar,label,.row,.head{display:flex;align-items:center;justify-content:space-between;gap:10px}
.logo{display:flex;gap:10px;align-items:center;font-size:23px;font-weight:650;letter-spacing:3px}
small{font-size:12px;color:var(--sub);letter-spacing:0;font-weight:400}
svg{width:29px;stroke:var(--a);fill:none;stroke-width:1.7;stroke-linecap:round}
#status{font-size:12px;color:var(--a)}.off{color:#ffb894!important}
button,input,canvas{touch-action:manipulation;cursor:pointer;-webkit-tap-highlight-color:transparent}button{border:0;color:var(--sub);font:inherit;border-radius:12px;background:var(--muted);min-height:44px;padding:0 13px}
.bar{background:#061017a6;border:1px solid #ffffff15;border-radius:17px;padding:4px;margin:19px 0 16px;gap:4px}
.bar button{background:none;flex:1;font-weight:600}.bar button.on{color:var(--a);background:#ffffff15;box-shadow:inset 0 0 0 1px #ffffff09}
.screen{width:min(100%,32vh,270px);aspect-ratio:1;margin:auto;position:relative;overflow:hidden;border-radius:19px;background:#000;box-shadow:0 0 0 1px #ffffff1f,0 12px 30px #0004}
canvas{width:100%;height:100%;display:block}#ping{position:absolute;border:2px solid var(--a);border-radius:50%;pointer-events:none;width:13px;height:13px;opacity:0}
.hint{text-align:center;font-size:13px;margin:11px 0 15px;color:var(--sub)}
#act{width:100%;background:var(--a);color:#08181a;font-weight:650;min-height:47px;font-size:16px}
input[type=range]{width:53%;accent-color:var(--a);height:36px;margin:0}output{min-width:50px;text-align:right;font-size:14px;font-variant-numeric:tabular-nums;color:var(--a)}
section{margin-top:15px;border-radius:18px;border:1px solid #ffffff12;background:#ffffff06;padding:0 15px}
label,.row{min-height:55px}section>*+*,#water>label+label,#sky>label{border-top:1px solid #ffffff10}
label span{flex:1;white-space:nowrap}input[type=checkbox]{appearance:none;width:45px;height:27px;margin:0;border-radius:18px;background:#41535d;position:relative;transition:.2s}
input:checked{background:var(--a)}input[type=checkbox]:after{content:"";width:21px;height:21px;background:white;border-radius:50%;position:absolute;left:3px;top:3px;transition:.2s}input:checked:after{left:21px;background:#10252d}
.options{display:flex;gap:6px;padding:13px 0}.options button{flex:1;padding:0;font-size:14px}.options button.on{color:var(--a);box-shadow:0 0 0 1px var(--a) inset}
footer{text-align:center;margin:18px 0 0;color:var(--sub);font-size:12px;line-height:1.8}button:active{transform:scale(.98)}[hidden]{display:none!important}
select{color:var(--a);background:#10242e;border:1px solid #ffffff1c;border-radius:10px;font:inherit;padding:9px 8px;min-height:42px;max-width:67%}
#sky .options button{font-size:13px}
#sky .options{padding-top:6px}
#sky select{width:64%}
#pose{color:var(--sub);font-size:12px;text-align:center;padding:10px 0 13px}
#cables{display:grid;grid-template-columns:1fr 1fr;gap:8px}
#tempo{padding:12px 0 4px}#tempo .on{background:var(--a);color:#181126;font-weight:650}
.caption{font-size:12px;color:var(--sub);margin:8px 0 13px;text-align:center}
details{border-top:1px solid #ffffff14;margin:6px 0 12px}
summary{cursor:pointer;padding:15px 0 6px;font-weight:600}summary span{float:right;color:var(--a);font-weight:400;font-size:13px}
.pickGrid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:6px}
.pickGrid label{background:#ffffff09;padding:0 6px;gap:7px;justify-content:start;border-radius:10px;font-size:13px;min-height:43px}
.pickGrid label:has(:checked){color:var(--a);background:#bb8bff1a}
.pickGrid input.pick{appearance:auto;accent-color:var(--a);width:17px;height:17px;flex:none}
.pickGrid input:after{display:none}
h3{font-weight:500;font-size:12px;color:var(--sub);margin:14px 0 8px}
#savebar{position:sticky;bottom:0;background:#121725;padding:10px 0 calc(10px + env(safe-area-inset-bottom));margin-top:12px;z-index:3}
#savebar #applyList{flex:2;color:#1b1022;background:var(--a);font-weight:650}
button:disabled{opacity:.58} @media(max-width:355px){.pickGrid label{font-size:12px;gap:4px;padding:0 4px}}
</style></head><body><main>
<header><div class="logo"><svg viewBox="0 0 32 32"><path d="M2 13Q9 6 16 13T30 13M2 19Q9 12 16 19T30 19M6 25Q10 22 16 25T26 25"/><circle cx="23" cy="5" r="2.7"/></svg>浮光<small>草缸与花火 · V3.4</small></div><span id="status" role="status">连接中…</span></header>
<nav class="bar"><button data-scene="0">生态鱼缸</button><button data-scene="1">赛博烟花</button></nav>
<div class="screen"><canvas width="160" height="160" id="view" aria-label="点按画面进行互动"></canvas><i id="ping"></i></div>
<div class="hint" id="hint">正在获取设备画面…</div><button id="act">投喂鱼群</button>
<section><div id="water">
<label><span>水草造景</span><select id="garden"><option value="0">旧时光 · 阳光草坪</option><option value="1">月光草缸</option><option value="2">苔石白砂</option></select></label>
<label><span>鱼群搭配</span><select id="shoal"><option value="0">我的鱼缸 · 混养</option><option value="1">红绿灯鱼群</option><option value="2">三色孔雀鱼</option><option value="3">红绿灯与红线灯</option><option value="4">缤纷热带鱼</option></select></label>
<label><span>鱼群数量</span><input type="range" id="fish" min="1" max="18"><output></output></label>
<label id="prawns"><span>草缸米虾</span><input type="range" id="shrimp" min="0" max="10"><output></output></label>
<div class="options" id="swimRow" hidden><button id="nudge" style="color:var(--a)">逗逗虾 · 弹尾换个位置</button></div>
<label><span>上升气泡</span><input type="checkbox" id="bubbles"></label></div>
<div id="sky" hidden>
<div class="options" id="tempo"><button data-density="0">单发</button><button data-density="1">连放</button><button data-density="2">齐放</button></div>
<p class="caption" id="now" aria-live="polite"></p>
<details id="editor"><summary>勾选轮播花型 <span id="total">0 / 42</span></summary>
<div class="options"><button id="every">全选</button><button id="none">清空</button><button id="gala">只选浏阳</button></div>
<h3>经典花火</h3><div class="pickGrid"><label><input class="pick" type="checkbox" value="1"><span>01 霞光锦菊</span></label><label><input class="pick" type="checkbox" value="2"><span>02 金丝垂柳</span></label><label><input class="pick" type="checkbox" value="3"><span>03 三重星环</span></label><label><input class="pick" type="checkbox" value="4"><span>04 蓝心牡丹</span></label><label><input class="pick" type="checkbox" value="5"><span>05 双层花冠</span></label><label><input class="pick" type="checkbox" value="6"><span>06 银色椰树</span></label></div>
<h3>流光与瀑布</h3><div class="pickGrid"><label><input class="pick" type="checkbox" value="7"><span>07 深海水母</span></label><label><input class="pick" type="checkbox" value="8"><span>08 双色半球</span></label><label><input class="pick" type="checkbox" value="9"><span>09 星河土星</span></label><label><input class="pick" type="checkbox" value="10"><span>10 孔雀开屏</span></label><label><input class="pick" type="checkbox" value="11"><span>11 银河瀑布</span></label><label><input class="pick" type="checkbox" value="12"><span>12 丰收麦穗</span></label></div>
<h3>星空图案</h3><div class="pickGrid"><label><input class="pick" type="checkbox" value="13"><span>13 怦然心动</span></label><label><input class="pick" type="checkbox" value="14"><span>14 金色五星</span></label><label><input class="pick" type="checkbox" value="15"><span>15 幻彩蝴蝶</span></label><label><input class="pick" type="checkbox" value="16"><span>16 樱花五瓣</span></label><label><input class="pick" type="checkbox" value="17"><span>17 六角冰晶</span></label><label><input class="pick" type="checkbox" value="18"><span>18 双生螺旋</span></label></div>
<h3>彩色光束</h3><div class="pickGrid"><label><input class="pick" type="checkbox" value="19"><span>19 流星雨</span></label><label><input class="pick" type="checkbox" value="20"><span>20 旋转风车</span></label><label><input class="pick" type="checkbox" value="21"><span>21 金银交响</span></label><label><input class="pick" type="checkbox" value="22"><span>22 七彩花球</span></label><label><input class="pick" type="checkbox" value="23"><span>23 变色牡丹</span></label><label><input class="pick" type="checkbox" value="24"><span>24 林间萤火</span></label></div>
<h3>复合花火</h3><div class="pickGrid"><label><input class="pick" type="checkbox" value="25"><span>25 八重花火</span></label><label><input class="pick" type="checkbox" value="26"><span>26 七子花</span></label><label><input class="pick" type="checkbox" value="27"><span>27 二段碎金</span></label><label><input class="pick" type="checkbox" value="28"><span>28 龙爪菊</span></label><label><input class="pick" type="checkbox" value="29"><span>29 海浪逐光</span></label><label><input class="pick" type="checkbox" value="30"><span>30 锦冠星雨</span></label></div>
<h3>浏阳夜空</h3><div class="pickGrid"><label><input class="pick" type="checkbox" value="31"><span>31 浏阳开屏</span></label><label><input class="pick" type="checkbox" value="32"><span>32 锦冠金柳</span></label><label><input class="pick" type="checkbox" value="33"><span>33 翡翠椰林</span></label><label><input class="pick" type="checkbox" value="34"><span>34 银闪蓝芯</span></label><label><input class="pick" type="checkbox" value="35"><span>35 交叉银梭</span></label><label><input class="pick" type="checkbox" value="36"><span>36 紫藤花海</span></label><label><input class="pick" type="checkbox" value="37"><span>37 金转红菊</span></label><label><input class="pick" type="checkbox" value="38"><span>38 七彩花束</span></label><label><input class="pick" type="checkbox" value="39"><span>39 流金马尾</span></label><label><input class="pick" type="checkbox" value="40"><span>40 千轮碎星</span></label><label><input class="pick" type="checkbox" value="41"><span>41 江畔追光</span></label><label><input class="pick" type="checkbox" value="42"><span>42 万花金瀑</span></label></div>
<div id="savebar" class="options"><button id="discard">取消</button><button id="applyList">保存并轮播</button></div></details>
<div class="options"><button data-style="43">浏阳花火秀</button><button data-style="0">全部轮播</button><button data-style="44">我的轮播</button></div>
<label><span>烟花图鉴</span><select id="style"><option value="0">全部轮播 · 42 款</option><option value="44">我的轮播 · 已勾选</option><option value="43">浏阳花火秀 · 12 幕循环</option><optgroup label="浏阳夜空 · 写实编排"><option value="31">31　浏阳开屏</option><option value="32">32　锦冠金柳</option><option value="33">33　翡翠椰林</option><option value="34">34　银闪蓝芯</option><option value="35">35　交叉银梭</option><option value="36">36　紫藤花海</option><option value="37">37　金转红菊</option><option value="38">38　七彩花束</option><option value="39">39　流金马尾</option><option value="40">40　千轮碎星</option><option value="41">41　江畔追光</option><option value="42">42　万花金瀑</option></optgroup><optgroup label="经典花火"><option value="1">01　霞光锦菊</option><option value="2">02　金丝垂柳</option><option value="3">03　三重星环</option><option value="4">04　蓝心牡丹</option><option value="5">05　双层花冠</option><option value="6">06　银色椰树</option></optgroup><optgroup label="流光与瀑布"><option value="7">07　深海水母</option><option value="8">08　双色半球</option><option value="9">09　星河土星</option><option value="10">10　孔雀开屏</option><option value="11">11　银河瀑布</option><option value="12">12　丰收麦穗</option></optgroup><optgroup label="星空图案"><option value="13">13　怦然心动</option><option value="14">14　金色五星</option><option value="15">15　幻彩蝴蝶</option><option value="16">16　樱花五瓣</option><option value="17">17　六角冰晶</option><option value="18">18　双生螺旋</option></optgroup><optgroup label="彩色光束"><option value="19">19　流星雨</option><option value="20">20　旋转风车</option><option value="21">21　金银交响</option><option value="22">22　七彩花球</option><option value="23">23　变色牡丹</option><option value="24">24　林间萤火</option></optgroup><optgroup label="复合花火"><option value="25">25　八重花火</option><option value="26">26　七子花</option><option value="27">27　二段碎金</option><option value="28">28　龙爪菊</option><option value="29">29　海浪逐光</option><option value="30">30　锦冠星雨</option></optgroup></select></label>
<div class="options"><button id="prev">上一款</button><button id="shuffle">随机选一款</button><button id="next">下一款</button></div>
<label><span>自动燃放</span><input type="checkbox" id="autoFire"></label></div></section>
<section>
<label><span>屏幕亮度</span><input type="range" id="brightness" min="5" max="100"><output></output></label>
<label><span>动画速度</span><input type="range" id="speed" min="50" max="160" step="5"><output></output></label>
</section>
<section><div id="cables" class="options"><button data-cable="1">充电线朝后</button><button data-cable="0">充电线朝前</button></div>
<label><span>左右翻转</span><input type="checkbox" id="flipX"></label>
<label><span>上下翻转</span><input type="checkbox" id="mirror"></label>
<div id="pose">阳光草坪校准 · 左下灰圆石，右下粉红草</div></section>
<footer>画面定时更新，设置自动保存到设备<br>KEY3 短按切换场景 · 按 1 秒翻转上下 · 按 3 秒配网</footer></main>
<script>
'use strict';
const $=id=>document.getElementById(id),all=q=>Array.from(document.querySelectorAll(q)),cx=$('view').getContext('2d');
let styleId=0,scene=0,pending=0,chain=Promise.resolve(),reading=false,rev=0,ready=false;
function online(ok){$('status').textContent=ok?'● 已连接':'连接中断 · 正在重试';$('status').className=ok?'':'off'}
function output(el){if(el.type==='range')el.nextElementSibling.textContent=el.id==='fish'?el.value+' 条':el.id==='shrimp'?el.value+' 只':el.value+'%'}
const checks=all('.pick'),names=["","霞光锦菊","金丝垂柳","三重星环","蓝心牡丹","双层花冠","银色椰树","深海水母","双色半球","星河土星","孔雀开屏","银河瀑布","丰收麦穗","怦然心动","金色五星","幻彩蝴蝶","樱花五瓣","六角冰晶","双生螺旋","流星雨","旋转风车","金银交响","七彩花球","变色牡丹","林间萤火","八重花火","七子花","二段碎金","龙爪菊","海浪逐光","锦冠星雨","浏阳开屏","锦冠金柳","翡翠椰林","银闪蓝芯","交叉银梭","紫藤花海","金转红菊","七彩花束","流金马尾","千轮碎星","江畔追光","万花金瀑"];
let savedList='',editing=false,saving='';
function draft(){return checks.map(c=>c.checked?'1':'0').join('')}
function countList(){
 const bits=draft(),n=bits.split('1').length-1;
 $('total').textContent=n+' / 42'+(editing?' · 未保存':'');
 $('applyList').disabled=!n||!ready||!!saving;
 $('applyList').textContent=!n?'请至少选一款':saving?'保存中…':'保存并轮播 · '+n+' 款';
}
function drawList(bits,dirty){
 checks.forEach((c,i)=>c.checked=bits[i]==='1');editing=dirty;countList()
}
checks.forEach(c=>c.onchange=()=>{editing=draft()!==savedList;countList()});
$('every').onclick=()=>drawList('1'.repeat(42),true);
$('none').onclick=()=>drawList('0'.repeat(42),true);
$('gala').onclick=()=>drawList('0'.repeat(30)+'1'.repeat(12),true);
$('discard').onclick=()=>{drawList(savedList,false);$('editor').open=false};
$('applyList').onclick=()=>{
 const picks=draft();if(!ready||!picks.includes('1')||saving)return;
 saving=picks;countList();send({picks})
};
function playlist(s){
 savedList=s.picks;
 if(saving&&saving===s.picks&&s.style===44){
   if(draft()===saving){editing=false;$('editor').open=false}
   saving=''
 }
 if(!editing&&!saving)drawList(savedList,false);else countList();
 const shown=(s.playing||[]).filter(Boolean).map(k=>names[k]);
 $('now').textContent=shown.length?'最近燃放 · '+shown.join(' ＋ '):['单组依次升空','余火未散，下一束接续升空','左右齐放，多朵同时绽开'][s.density];
 all('[data-density]').forEach(b=>{let active=+b.dataset.density===s.density;b.classList.toggle('on',active);b.setAttribute('aria-pressed',String(active))});
}
all('[data-density]').forEach(b=>b.onclick=()=>send({density:b.dataset.density}));
function sync(s){
 $('prawns').hidden=s.garden===2;
 $('swimRow').hidden=!!s.scene||s.garden===2||!s.shrimp;
 styleId=s.style;scene=s.scene;
 all('select').forEach(el=>{if(el!==document.activeElement)el.value=s[el.id]});
 all('[data-cable]').forEach(b=>{let active=+b.dataset.cable===s.flipX&&s.mirror!==s.flipX;b.classList.toggle('on',active);b.setAttribute('aria-pressed',String(active))});
 document.body.classList.toggle('night',!!scene);
 $('water').hidden=!!scene;$('sky').hidden=!scene;
 $('act').textContent=scene?(s.density===2?'齐放烟花':'燃放一束烟花'):'投喂鱼群';
 $('hint').textContent=scene?'点按预览，选择烟花绽放的位置':'点按预览，在指定位置投喂';
 for(const key of ['scene','style'])all('[data-'+key+']').forEach(b=>{const sel=+b.dataset[key]===s[key];b.classList.toggle('on',sel);b.setAttribute('aria-pressed',String(sel))});
 all('input[id]').forEach(i=>{if(i.matches(':active'))return;if(i.type==='checkbox')i.checked=!!s[i.id];else i.value=s[i.id];output(i)});
 ready=true;playlist(s);online(true)
}
async function api(url,cmd){
 const controller=new AbortController(),timer=setTimeout(()=>controller.abort(),4300);
 try{const r=await fetch(url,{cache:'no-store',signal:controller.signal,...(cmd?{method:'POST',headers:{'X-Tank':'1','Content-Type':'application/x-www-form-urlencoded'},body:new URLSearchParams(cmd)}:{})});
 if(!r.ok)throw Error();return await (url==='/frame'?r.arrayBuffer():r.json())}finally{clearTimeout(timer)}
}
async function refresh(){
 if(document.hidden||pending||reading)return;
 reading=true;const v=rev;
 try{let state=await api('/state');if(v!==rev)return;sync(state);
 const raw=new Uint16Array(await api('/frame'));if(raw.length!==25600||v!==rev)return;
 const im=cx.createImageData(160,160),d=im.data;
 for(let i=0;i<raw.length;i++){let c=raw[i];d[i*4]=(c>>11)*255/31;d[i*4+1]=(c>>5&63)*255/63;d[i*4+2]=(c&31)*255/31;d[i*4+3]=255}cx.putImageData(im,0,0)
 }catch(e){online(false)}finally{reading=false}
}
function send(cmd){
 rev++;pending++;
 chain=chain.then(()=>api('/control',cmd)).then(s=>{if(pending===1)sync(s)}).catch(()=>{if(cmd.picks){saving='';editing=true;countList()}online(false)}).finally(()=>{pending--;setTimeout(refresh,170)})
}
all('input[id]').forEach(i=>{i.oninput=()=>output(i);i.onchange=()=>send({[i.id]:i.type==='checkbox'?+i.checked:i.value})});
all('select').forEach(el=>el.onchange=()=>send({[el.id]:el.value}));
all('[data-cable]').forEach(el=>el.onclick=()=>send({cable:el.dataset.cable}));
function pick(k){$('style').value=k;styleId=k;send({style:k});setTimeout(refresh,1050)}
$('next').onclick=()=>styleId===44?send({skip:1}):pick(styleId===43?31:styleId%42+1);
$('prev').onclick=()=>styleId===44?send({skip:0}):pick(styleId<=1?42:styleId-1);
$('shuffle').onclick=()=>styleId===44?send({skip:2}):pick(styleId&&styleId<=42?1+(styleId+Math.floor(Math.random()*41))%42:1+Math.floor(Math.random()*42));
for(const k of ['scene','style'])all('[data-'+k+']').forEach(b=>b.onclick=()=>send({[k]:b.dataset[k]}));
function tap(x,y){
 if(!ready)return;
 const p=$('ping');p.style.left=(x*100)+'%';p.style.top=(y*100)+'%';
 if(p.animate)p.animate([{opacity:1,transform:'translate(-50%,-50%) scale(1)'},{opacity:0,transform:'translate(-50%,-50%) scale(6)'}],560);
 send({tap:scene,x:Math.round(x*479),y:Math.round(y*479)});if(scene)setTimeout(refresh,1150)
}
$('view').onclick=e=>{const r=e.currentTarget.getBoundingClientRect();tap((e.clientX-r.left)/r.width,(e.clientY-r.top)/r.height)};
$('nudge').onclick=()=>{
 const b=$('nudge');if(!ready||b.disabled)return;
 b.disabled=true;b.textContent='米虾游动中…';send({nudge:1});
 setTimeout(refresh,720);
 setTimeout(()=>{b.disabled=false;b.textContent='逗逗虾 · 弹尾换个位置'},2400);
};
$('act').onclick=()=>tap(.3+Math.random()*.4,.25+Math.random()*.22);
document.addEventListener('visibilitychange',refresh);refresh();setInterval(refresh,1900)
</script></body></html>)PAGE";
