(function(){
'use strict';
var names=['MINIMAP','STATUS / HBE','PLAYER STATS','COMPASS','SPEEDOMETER'];
var defaults=[[0,0,100],[0,0,100],[0,0,100],[0,0,100],[0,0,100]];
var MIN_SCALE=10, MAX_SCALE=1000;
var data=defaults.map(function(v){return {x:v[0],y:v[1],s:v[2],r:0};});
var stage=document.getElementById('stage'), mocks=[].slice.call(document.querySelectorAll('.mock'));
var selected=0, scale=document.getElementById('scale'), status=document.getElementById('status');
var speedoAvailable=false;
var speedoItem=document.getElementById('speedoItem'), speedoMock=document.getElementById('speedoMock');
var hbeSub=document.getElementById('hbeSub'), hbeMode=1;
var hbeMock=document.querySelector('.mock.hbe'), hbeMockLabel=hbeMock?hbeMock.querySelector('span').textContent:'';
var HBE_NATURAL={4:[316,64],5:[492,68],6:[520,68]}, HBE_LABEL={4:'TYPE 4 · HEKSAGON',5:'TYPE 5 · KNOB ARC',6:'TYPE 6 · NEON ARC'};
var HBE_GAME_SCALE=0.96, HBE_BASE_LEFT=1.6, HBE_BASE_BOTTOM=2.4;
var speedoSub=document.getElementById('speedoSub'), speedoMode=1;
var speedoMockHtml=speedoMock?speedoMock.querySelector('span').innerHTML:'';
var SPEEDO4_W=20, SPEEDO4_RATIO=270/528, SPEEDO4_RIGHT=0, SPEEDO4_BOTTOM=0;
var mapSub=document.getElementById('mapSub'), mapMode=1, mapMock=document.querySelector('.mock.minimap');
var compassSub=document.getElementById('compassSub'), compassMode=1, compassMock=document.querySelector('.mock.compass');
var statsSub=document.getElementById('statsSub'), statsMode=1;

function clamp(v,lo,hi){return Math.max(lo,Math.min(hi,v));}

function ratio(){var r=stage.getBoundingClientRect();return (r.width/(stage.clientWidth||1))||1;}
function emit(name){try{if(window.cef&&typeof window.cef.emit==='function')window.cef.emit.apply(window.cef,arguments);}catch(e){}}

function setSpeedoAvailable(available){
 speedoAvailable=!!available;
 if(speedoItem) speedoItem.classList.toggle('speedo-unavailable',!speedoAvailable);
 if(speedoMock) speedoMock.classList.toggle('speedo-unavailable',!speedoAvailable);
 if(!speedoAvailable && selected===4) choose(0);
}

function fence(id){
 var el=mocks[id], d=data[id];
 var W=stage.clientWidth, H=stage.clientHeight;
 var w=el.offsetWidth, h=el.offsetHeight;
 if(!W||!H||!w||!h) return;
 var cx=el.offsetLeft+w/2, cy=el.offsetTop+h/2;
 var maxS=Math.floor(Math.min(W/w,H/h)*100);
 d.s=clamp(toInt(d.s),MIN_SCALE,Math.max(MIN_SCALE,maxS));
 var k=d.s/100, bw=w*k, bh=h*k;
 var tx=clamp(d.x/1000*W,-(cx-bw/2),W-(cx+bw/2));
 var ty=clamp(d.y/1000*H,-(cy-bh/2),H-(cy+bh/2));
 d.x=toInt(tx/W*1000);
 d.y=toInt(ty/H*1000);
}

function toInt(v){return Math.round(v)|0;}

function emitChange(id){
 if(id===4&&!speedoAvailable)return;
 var d=data[id];
 emit('settinghud:change',id|0,toInt(d.x),toInt(d.y),toInt(d.s));
 emit('settinghud:rotchange',id|0,toInt(d.r||0));
}

function fitStage(){
 var wrap=stage.parentNode;
 var vw=window.innerWidth||1920, vh=window.innerHeight||1080;
 var ar=vw/vh;
 var w=Math.max(1,Math.min(wrap.clientWidth,720,wrap.clientHeight*ar));
 stage.style.aspectRatio='auto';
 stage.style.width=w+'px';
 stage.style.height=(w/ar)+'px';
 var res=document.querySelector('.resolution');
 if(res)res.textContent=Math.round(vw)+' x '+Math.round(vh)+' · LIVE';
 applyHbeMock();
 applySpeedoMock();
}

function applyHbeMock(){
 if(!hbeMock)return;
 if(hbeMode>=4){
  var AW=window.innerWidth||1920, AH=window.innerHeight||1080, n=HBE_NATURAL[hbeMode];
  hbeMock.style.width=(n[0]*HBE_GAME_SCALE/AW*100)+'%';
  hbeMock.style.height=(n[1]*HBE_GAME_SCALE/AH*100)+'%';
  hbeMock.style.left=HBE_BASE_LEFT+'%';
  hbeMock.style.bottom=HBE_BASE_BOTTOM+'%';
  hbeMock.querySelector('span').textContent=HBE_LABEL[hbeMode];
 }else{
  hbeMock.style.width='';hbeMock.style.height='';hbeMock.style.left='';hbeMock.style.bottom='';
  hbeMock.querySelector('span').textContent=hbeMockLabel;
 }
 hbeMock.classList.toggle('t4',hbeMode===4);
 hbeMock.classList.toggle('t5',hbeMode===5);
 hbeMock.classList.toggle('t6',hbeMode===6);
}

function paint(){
 mocks.forEach(function(el){
  var id=+el.getAttribute('data-id');
  fence(id);
  var d=data[id];
  el.style.transform='translate('+(d.x/1000*stage.clientWidth)+'px,'+(d.y/1000*stage.clientHeight)+'px) scale('+(d.s/100)+') rotate('+(d.r||0)+'deg)';
  el.classList.toggle('selected',id===selected);
 });
 document.getElementById('selectedName').textContent=names[selected];
 scale.value=data[selected].s;
 document.getElementById('scaleLabel').textContent=data[selected].s+'%';
 document.getElementById('rot').value=data[selected].r||0;
 document.getElementById('rotLabel').innerHTML=(data[selected].r||0)+'&deg;';
}

function setHbeMode(m,send){
 hbeMode=(m>=1&&m<=6)?m:1;
 document.querySelectorAll('#hbeSub .subitem').forEach(function(b){b.classList.toggle('active',+b.dataset.mode===hbeMode);});
 applyHbeMock();
 paint();
 if(send) emit('settinghud:hbemode',hbeMode);
}

function setSpeedoMode(m,send){
 speedoMode=(m>=1&&m<=4)?m:1;
 document.querySelectorAll('#speedoSub .subitem').forEach(function(b){b.classList.toggle('active',+b.dataset.smode===speedoMode);});
 if(speedoMock){ speedoMock.classList.toggle('t2',speedoMode===2); speedoMock.classList.toggle('t3',speedoMode===3); speedoMock.classList.toggle('t4',speedoMode===4); }
 applySpeedoMock();
 paint();
 if(send) emit('settinghud:speedomode',speedoMode);
}

function applySpeedoMock(){
 if(!speedoMock)return;
 var sp=speedoMock.querySelector('span');
 if(speedoMode===4){
  var AW=window.innerWidth||1920, AH=window.innerHeight||1080;
  speedoMock.style.width=SPEEDO4_W+'%';
  speedoMock.style.height=(SPEEDO4_W*(AW/AH)*SPEEDO4_RATIO)+'%';
  speedoMock.style.right=SPEEDO4_RIGHT+'%';
  speedoMock.style.bottom=SPEEDO4_BOTTOM+'%';
  sp.textContent='TYPE 4 · GAUGE L';
 }else{
  speedoMock.style.width='';speedoMock.style.height='';speedoMock.style.right='';speedoMock.style.bottom='';
  sp.innerHTML=speedoMockHtml;
 }
}

function setMapMode(m,send){
 mapMode=(m>=1&&m<=3)?m:1;
 document.querySelectorAll('#mapSub .subitem').forEach(function(b){b.classList.toggle('active',+b.dataset.mapmode===mapMode);});
 if(mapMock){ mapMock.classList.toggle('t2',mapMode===2); mapMock.classList.toggle('t3',mapMode===3); }
 if(send) emit('settinghud:mapmode',mapMode);
}

function setStatsMode(m,send){
 statsMode=(m===2)?2:1;
 document.querySelectorAll('#statsSub .subitem').forEach(function(b){b.classList.toggle('active',+b.dataset.stmode===statsMode);});
 if(send) emit('settinghud:statsmode',statsMode);
}
function setCompassMode(m,send){
 compassMode=(m===2)?2:1;
 document.querySelectorAll('#compassSub .subitem').forEach(function(b){b.classList.toggle('active',+b.dataset.cmode===compassMode);});
 if(compassMock) compassMock.classList.toggle('t2',compassMode===2);
 if(send) emit('settinghud:compassmode',compassMode);
}

function choose(id){
 if(id===4&&!speedoAvailable)return;
 selected=id;
 if(hbeSub)hbeSub.classList.toggle('open',id===1);
 if(speedoSub)speedoSub.classList.toggle('open',id===4);
 if(mapSub)mapSub.classList.toggle('open',id===0);
if(compassSub)compassSub.classList.toggle('open',id===3);
if(statsSub)statsSub.classList.toggle('open',id===2);
 document.querySelectorAll('.item').forEach(function(b){b.classList.toggle('active',+b.dataset.id===id);});
 paint();
}
document.querySelectorAll('.item').forEach(function(b){
 b.addEventListener('click',function(){choose(+b.dataset.id);});
});

document.querySelectorAll('#hbeSub .subitem').forEach(function(b){
 b.addEventListener('click',function(e){
  e.stopPropagation();
  setHbeMode(+b.dataset.mode,true);
  status.textContent='HBE tipe '+hbeMode+' dipilih';
 });
});

document.querySelectorAll('#mapSub .subitem').forEach(function(b){
 b.addEventListener('click',function(e){
  e.stopPropagation();
  setMapMode(+b.dataset.mapmode,true);
  status.textContent='MINIMAP tipe '+mapMode+' dipilih';
 });
});

document.querySelectorAll('#speedoSub .subitem').forEach(function(b){
 b.addEventListener('click',function(e){
  e.stopPropagation();
  setSpeedoMode(+b.dataset.smode,true);
  status.textContent='SPEEDOMETER tipe '+speedoMode+' dipilih';
 });
});

var drag=null;
mocks.forEach(function(el){
 var id=+el.dataset.id;
 var handle=document.createElement('i');
 handle.className='resize';
 el.appendChild(handle);

 var rh=document.createElement('i');
 rh.className='rot';
 el.appendChild(rh);
 rh.addEventListener('pointerdown',function(e){
  if(id===4&&!speedoAvailable)return;
  e.stopPropagation();
  e.preventDefault();
  choose(id);
  drag={mode:'rotate',id:id,pid:e.pointerId};
 });

 el.addEventListener('pointerdown',function(e){
  if(id===4&&!speedoAvailable)return;
  choose(id);
  drag={mode:'move',id:id,pid:e.pointerId,x:e.clientX,y:e.clientY,
        ox:data[id].x/1000*stage.clientWidth,oy:data[id].y/1000*stage.clientHeight};
  e.preventDefault();
 });

 handle.addEventListener('pointerdown',function(e){
  if(id===4&&!speedoAvailable)return;
  e.stopPropagation();
  e.preventDefault();
  choose(id);
  var r=el.getBoundingClientRect();
  var cx=r.left+r.width/2, cy=r.top+r.height/2;
  drag={mode:'resize',id:id,pid:e.pointerId,base:data[id].s,
        dist:Math.max(1,Math.hypot(e.clientX-cx,e.clientY-cy))};
 });
});

document.addEventListener('pointermove',function(e){
 if(!drag||e.pointerId!==drag.pid)return;
 var d=data[drag.id];
 if(drag.mode==='move'){
  var k=ratio();
  d.x=(drag.ox+(e.clientX-drag.x)/k)/stage.clientWidth*1000;
  d.y=(drag.oy+(e.clientY-drag.y)/k)/stage.clientHeight*1000;
 }else if(drag.mode==='rotate'){
  var rr=mocks[drag.id].getBoundingClientRect();
  var ang=Math.atan2(e.clientX-(rr.left+rr.width/2),-(e.clientY-(rr.top+rr.height/2)))*180/Math.PI;
  d.r=toInt(clamp(ang,-180,180));
 }else{
  var r=mocks[drag.id].getBoundingClientRect();
  var dist=Math.hypot(e.clientX-(r.left+r.width/2),e.clientY-(r.top+r.height/2));
  d.s=drag.base*dist/drag.dist;
 }
 paint();
 emitChange(drag.id);
});
function endDrag(e){if(drag&&e.pointerId===drag.pid)drag=null;}
document.addEventListener('pointerup',endDrag);
document.addEventListener('pointercancel',endDrag);

var rotInput=document.getElementById('rot');
rotInput.addEventListener('input',function(){
 data[selected].r=+rotInput.value;
 paint();
 emitChange(selected);
});

document.querySelectorAll('.sbtn').forEach(function(btn){
 btn.addEventListener('click',function(e){
  e.stopPropagation();
  var target=btn.dataset.target, dir=+btn.dataset.dir||0;
  var stepEl=document.getElementById(target+'Step');
  var st=Math.max(1,Math.abs(toInt(stepEl?stepEl.value:1))||1);
  var d=data[selected];
  if(target==='scale'){ d.s=clamp(toInt(d.s)+dir*st,MIN_SCALE,MAX_SCALE); }
  else{ d.r=clamp(toInt(d.r||0)+dir*st,-180,180); }
  paint();
  emitChange(selected);
 });
});

scale.min=MIN_SCALE; scale.max=MAX_SCALE;
scale.addEventListener('input',function(){
 data[selected].s=+scale.value;
 paint();
 emitChange(selected);
});

document.getElementById('reset').addEventListener('click',function(){
 data[selected]={x:0,y:0,s:100,r:0};
 paint();
 emitChange(selected);
 status.textContent='Posisi komponen dikembalikan';
});

document.getElementById('save').addEventListener('click',function(){
 for(var i=0;i<5;i++)emitChange(i);
 emit('settinghud:save');
 status.textContent='Pengaturan tersimpan';
});

function close(){emit('settinghud:close');}
document.getElementById('close').addEventListener('click',close);
document.addEventListener('keydown',function(e){if(e.key==='Escape')close();});
window.addEventListener('resize',function(){fitStage();paint();});

function bind(){
 if(!window.cef||typeof window.cef.on!=='function')return false;
 window.cef.on('settinghud:item',function(id,x,y,s){
  if(id>=0&&id<5){data[id]={x:Number(x)||0,y:Number(y)||0,s:Number(s)||100};paint();}
 });
 window.cef.on('settinghud:speedoavailability',function(available){setSpeedoAvailable(Number(available)===1);});
 window.cef.on('settinghud:mode',function(m){setHbeMode(Number(m),false);});
 window.cef.on('settinghud:speedomode',function(m){setSpeedoMode(Number(m),false);});
 window.cef.on('settinghud:mapmode',function(m){setMapMode(Number(m),false);});
window.cef.on('settinghud:compassmode',function(m){setCompassMode(Number(m),false);});
window.cef.on('settinghud:statsmode',function(m){setStatsMode(Number(m),false);});
window.cef.on('settinghud:rotitem',function(i,r){ if(data[+i]){ data[+i].r=+r||0; paint(); } });
 return true;
}
function announceReady(tries){
 if(bind()){emit('settinghud:ready');return;}
 if(tries>0)setTimeout(function(){announceReady(tries-1);},250);
}

 document.querySelectorAll('#compassSub .subitem').forEach(function(b){
 b.addEventListener('click',function(e){
  e.stopPropagation();
  setCompassMode(+b.dataset.cmode,true);
  status.textContent='KOMPAS tipe '+compassMode+' dipilih';
 });
});
document.querySelectorAll('#statsSub .subitem').forEach(function(b){
 b.addEventListener('click',function(e){
  e.stopPropagation();
  setStatsMode(+b.dataset.stmode,true);
  status.textContent='STATS tipe '+statsMode+' dipilih';
 });
});
setSpeedoAvailable(false);setHbeMode(1,false);setSpeedoMode(1,false);setMapMode(1,false);setCompassMode(1,false);setStatsMode(1,false);fitStage();paint();announceReady(80);
})();
