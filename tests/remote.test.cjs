const assert=require('assert').strict,fs=require('fs'),vm=require('vm');
const html=fs.readFileSync(require("path").join(__dirname,"../HoloAquarium/remote.h"),"utf8"),script=html.split("<script>")[1].split("</script>")[0];
let state={scene:0,mirror:1,brightness:54,fish:8,bubbles:1,speed:100,style:0,autoFire:1,garden:0,shoal:0,flipX:1,shrimp:6,density:1,picks:"1".repeat(42),playing:[0,0,0]},writes=[],frames=0;
const node=()=>({classList:{toggle(){}},matches(){return false},setAttribute(){},style:{},nextElementSibling:{}});
let els=Object.fromEntries([...html.matchAll(/id="([^"]+)"/g)].map(m=>[m[1],node()]));
const groups={input:[],select:['garden','shoal','style'].map(id=>Object.assign(els[id],{id}))};
for(const [,type,id] of html.matchAll(/<input type="([^"]+)" id="([^"]+)"/g))groups.input.push(Object.assign(els[id],{type,id}));
for(const k of ['scene','style','cable','density'])groups['[data-'+k+']']=[...html.matchAll(new RegExp('data-'+k+'="([0-9]+)"','g'))].map(m=>({...node(),dataset:{[k]:m[1]}}));
groups['input[id]']=groups.input;
groups['.pick']=[...html.matchAll(/class="pick" type="checkbox" value="(\d+)"/g)].map(m=>({...node(),value:m[1]}));assert.equal(groups['.pick'].length,42);
els.view.getContext=()=>({createImageData:()=>({data:new Uint8ClampedArray(102400)}),putImageData:()=>frames++});
const document={body:node(),getElementById:id=>els[id],querySelectorAll:q=>groups[q],addEventListener(){}};
async function fetch(url,o){
 if(url==='/control'){
  assert.equal(o.method,'POST');assert.equal(o.headers['X-Tank'],'1');
  const op=Object.fromEntries(o.body);writes.push(op);
  for(const k of Object.keys(op))if(k in state)state[k]=k==="picks"?op[k]:+op[k];if(op.picks){state.style=44;state.autoFire=1}
 }
 return {ok:true,json:async()=>({...state}),arrayBuffer:async()=>new ArrayBuffer(51200)}
}
const env=vm.createContext({document,fetch,URLSearchParams,AbortController,setTimeout:()=>1,clearTimeout(){},setInterval(){}});
const flush=()=>new Promise(resolve=>setImmediate(resolve));
(async()=>{
 vm.runInContext(script,env);await flush();
 assert.equal(frames,1);assert.equal(els.fish.value,8);assert.equal(els.shrimp.value,6);assert.equal(els.prawns.hidden,false);assert.ok(els.sky.hidden);
 assert.equal(els.swimRow.hidden,false); els.nudge.onclick();await flush();assert.equal(writes[writes.length-1].nudge,'1');state.shrimp=0;await vm.runInContext('sync('+JSON.stringify(state)+')',env);assert.equal(els.swimRow.hidden,true);state.shrimp=6; els.act.onclick();await flush();assert.equal(writes[writes.length-1].tap,'0');
 groups['[data-scene]'][1].onclick();await flush();assert.equal(els.sky.hidden,false);
 for(let i=1;i<=42;i++){els.next.onclick();await flush();assert.equal(state.style,i)}
 els.next.onclick();await flush();assert.equal(state.style,1);
 els.prev.onclick();await flush();assert.equal(state.style,42);
 groups['[data-cable]'][0].onclick();await flush();assert.equal(writes[writes.length-1].cable,'1');
 groups['[data-style]'][0].onclick();await flush();assert.equal(state.style,43);els.next.onclick();await flush();assert.equal(state.style,31); for(let id of ['shoal','garden','style']){els[id].value=2;els[id].onchange();await flush();assert.equal(state[id],2)}
 assert.equal(els.prawns.hidden,true); els.view.onclick({clientX:170,clientY:80,currentTarget:{getBoundingClientRect(){return {left:10,top:0,width:320,height:320}}}});await flush();
 assert.deepEqual(writes[writes.length-1],{tap:'1',x:'240',y:'120'});
 for(let i of groups.input){if(i.type==='range')i.value='10';else i.checked=false;i.oninput();i.onchange();await flush();assert.equal(state[i.id],i.type==='range'?10:0)}
 await vm.runInContext('refresh()',env);assert.equal(frames,2);
 state.garden=0;
 for(let b of groups['[data-density]']){b.onclick();await flush();assert.equal(state.density,+b.dataset.density)}
 els.none.onclick();assert.ok(els.applyList.disabled);const begin=writes.length;
 els.applyList.onclick();await flush();assert.equal(writes.length,begin);
 const boxes=groups['.pick'];for(let j of [0,6,31,40]){boxes[j].checked=true;boxes[j].onchange()}
 await vm.runInContext('refresh()',env);assert.equal(boxes.filter(b=>b.checked).length,4);
 els.applyList.onclick();await flush();assert.equal(state.style,44);assert.equal(state.picks.length,42);assert.equal(state.picks[40],'1');assert.equal(state.picks[6],'1');
 for(let id of ['prev','next','shuffle']){els[id].onclick();await flush();assert.equal(state.style,44);assert.ok('skip' in writes[writes.length-1])}
 els.gala.onclick();assert.equal(boxes.filter(b=>b.checked).length,12);els.discard.onclick();assert.equal(boxes.filter(b=>b.checked).length,4);
 els.every.onclick();assert.equal(boxes.filter(b=>b.checked).length,42);
 console.log('UI PASS, simulated input',writes.length,'preview frames',frames)
})().catch(e=>{console.error(e);process.exitCode=1});
