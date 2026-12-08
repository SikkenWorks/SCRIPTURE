'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),vm=require('node:vm');
const {webcrypto}=require('node:crypto');
const html=fs.readFileSync('WebInstaller.html','utf8');
const raw=fs.readFileSync('RUPTURE-SCRIPTURE-V0.52.fwsc');
const payload=html.match(/<script id="firmware" type="application\/octet-stream">([^<]+)<\/script>/)[1];
assert.deepEqual(Buffer.from(payload,'base64'),raw);
assert.ok(!html.includes('firmware-experimental'));
const [transport,controller]=[...html.matchAll(/<script>([\s\S]*?)<\/script>/g)].map(x=>x[1]);
const elements=new Map();const classes=()=>({add(){},remove(){},toggle(){}});
function el(id){if(!elements.has(id))elements.set(id,{value:'',textContent:'',hidden:false,disabled:false,checked:false,setAttribute(k,v){this[k]=v},removeAttribute(k){delete this[k]},append(n){this.textContent+=n},scrollHeight:0,scrollTop:0,clientHeight:0,classList:classes(),parentElement:{classList:classes()}});return elements.get(id);}
el('firmware').textContent=payload;el('firmware-choice').value='stable';
const window={atob,crypto:webcrypto,addEventListener(){},matchMedia(){return {matches:true}}};
let confirmed=0,installed=0;
const ctx=vm.createContext({window,document:{getElementById:el,querySelectorAll:()=>[],createTextNode:s=>s},crypto:webcrypto,Uint8Array,Blob,URL:{createObjectURL:()=> 'blob:mock',revokeObjectURL(){}},Date,console,confirm:()=>{confirmed++;return true},setTimeout,clearTimeout,setInterval,clearInterval});
(async()=>{
 vm.runInContext(transport,ctx);vm.runInContext(controller,ctx);await vm.runInContext('load()',ctx);
 const ota=window.ETCHOta;assert.equal(ota.productOf(new Uint8Array(raw)),'FM-1_2717');
 assert.equal(vm.runInContext('pkg.product',ctx),'FM-1_2717');assert.equal(el('connect').disabled,false);
 assert.equal(el('firmware-download').download,'RUPTURE-SCRIPTURE-V0.52.fwsc');
 assert.equal(ota.Engine.known('SCRIPTURE MIDI'),true);
 for(const n of [0,1,25,93,98,99]){
  vm.runInContext(`stage('write',${n},'OTA WRITE · ${n}%')`,ctx);
  assert.equal(el('progress-percent').textContent,n+'%');assert.equal(el('progress')['aria-valuenow'],String(n));assert.ok(el('log').textContent.includes('OTA WRITE · '+n+'%'));
 }
 vm.runInContext("stage('loader',95,'Waiting')",ctx);assert.equal(el('progress-percent').textContent,'--');assert.equal(el('progress')['aria-valuenow'],undefined);
 vm.runInContext("stage('reboot',100,'Transfer complete')",ctx);assert.equal(el('progress-percent').textContent,'100%');
 vm.runInContext("setVisual('ready',0);transferComplete=false;postBootPending=false",ctx);
 assert.equal(ota.isApprovedOtaLoader({text:'ota-FM-1_015',loader:true}),true);
 assert.equal(ota.isApprovedOtaLoader({text:'ota-FM-1_9999',loader:true}),false);
 ctx.fakeEngine={install:async(d,p)=>{installed++;assert.equal(p.product,'FM-1_2717');return {transferred:true,verified:true,identity:'FM-1_2717'}},cleanup:async()=>{}};
 vm.runInContext("engine=fakeEngine;connected={id:{text:'FM-1_968'}}",ctx);
 await el('install').onclick();assert.equal(installed,0);
 el('confirm').checked=true;await el('install').onclick();assert.equal(installed,1);assert.equal(confirmed,1);assert.ok(el('status').textContent.includes('RECONNECTED'));
 const broken=Buffer.from(raw);broken[1234]^=1;el('firmware').textContent=broken.toString('base64');await vm.runInContext('load()',ctx);assert.equal(vm.runInContext('pkg',ctx),null);assert.equal(el('install').disabled,true);
 el('firmware').textContent=payload;el('firmware-choice').value='core2';await vm.runInContext('load()',ctx);assert.equal(vm.runInContext('pkg',ctx),null);assert.equal(el('connect').disabled,true);
 console.log('PASS exact embedded bytes, real package ID/hash, backup consent, mock reboot, tamper rejection and missing edition rejection');
})().catch(e=>{console.error(e);process.exitCode=1;});
