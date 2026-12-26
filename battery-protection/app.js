'use strict';
(() => {
const $=s=>document.querySelector(s), $$=s=>[...document.querySelectorAll(s)], root=document.documentElement;
root.classList.add('js'); let lang='tr',theme='light';
try{lang=localStorage.getItem('battery-protection-lang')==='en'?'en':'tr';theme=localStorage.getItem('battery-protection-theme')==='dark'?'dark':'light'}catch{}
const tr=(a,b)=>lang==='tr'?a:b;
const translated=$$('[data-en]').map(el=>[el,el.innerHTML,el.dataset.en]);
function language(){root.lang=lang;for(const [el,t,e] of translated)el.innerHTML=lang==='tr'?t:e;$('#language').textContent=lang==='tr'?'EN':'TR';$('#language').setAttribute('aria-label',tr('English','Türkçe'));updateModeText();draw()}
function applyTheme(){root.dataset.theme=theme;$('#theme').textContent=theme==='dark'?'☀':'◐';updateModeText();draw()}
$('#theme').addEventListener('click',()=>{theme=theme==='dark'?'light':'dark';try{localStorage.setItem('battery-protection-theme',theme)}catch{}applyTheme()});
$('#language').addEventListener('click',()=>{lang=lang==='tr'?'en':'tr';try{localStorage.setItem('battery-protection-lang',lang)}catch{}language()});
if('IntersectionObserver'in window&&!matchMedia('(prefers-reduced-motion: reduce)').matches){
 const obs=new IntersectionObserver(es=>es.forEach(e=>{if(e.isIntersecting){e.target.classList.add('enter');obs.unobserve(e.target)}}),{threshold:.08});
 $$('.reveal').forEach(el=>obs.observe(el));
}
const D=window.BATTERY_DATA, cv=$('#chart'), ctx=cv.getContext('2d'), tip=$('#tip');
const configs={
 normal:{key:'normal',scale:1000,shift:0,x:[0,20],y:[0,18],unit:'ms',yunit:'V',series:[{col:1,name:'VIN',color:'--muted',dash:[5,4]},{col:2,name:'VOUT',color:'--accent2'},{col:3,name:'GATE',color:'--rust'}],note:['16,8 V kaynak · 0,1 Ω kaynak direnci · 8,2 Ω yük.','16.8 V source · 0.1 Ω source resistance · 8.2 Ω load.']},
 inrush:{key:'inrush',scale:1000,shift:0,x:[0,1],y:[0,65],unit:'ms',yunit:'A',series:[{col:5,name:'(VIN − FUSED) / 12.5 mΩ',color:'--accent2'}],note:['İlk 1 ms · yuvarlatılmış gerilim verilerinden hesaplanan giriş akımı; .meas tepe değeri 59,58 A.','First 1 ms · current derived from rounded voltage traces; .meas peak 59.58 A.']},
 reverse:{key:'reverse',scale:1000,shift:0,x:[0,20],y:[-18,2],unit:'ms',yunit:'V',series:[{col:1,name:'VIN',color:'--muted',dash:[5,4]},{col:2,name:'VOUT',color:'--accent2'},{col:3,name:'GATE',color:'--rust'}],note:['−16,8 V kaynak · başlangıçta boş çıkış kondansatörü.','−16.8 V source · initially discharged output capacitor.']},
 reverseDetail:{key:'reverse-detail',scale:1000,shift:0,x:[0,1],y:[-60,10],unit:'ms',yunit:'mV',series:[{col:2,name:'VOUT',color:'--accent2',scale:1000}],note:['Ters polaritede ilk 1 ms · en büyük çıkış sapması 52,4 mV.','First 1 ms under reverse polarity · maximum output excursion 52.4 mV.']},
 surge:{key:'surge',scale:1000,shift:0,x:[0,10],y:[12,24],unit:'ms',yunit:'V',series:[{col:1,name:'VIN',color:'--muted',dash:[5,4]},{col:2,name:'VOUT',color:'--accent2'}],note:['30 V açık devre kaynak darbesi · 1 Ω kaynak empedansı · 5–6 ms. VIN, seri direnç sonrasıdır.','30 V open-circuit source pulse · 1 Ω source impedance · 5–6 ms. VIN is after the series resistance.']},
 surgeCurrent:{key:'surge',scale:1000,shift:0,x:[0,10],y:[0,5],unit:'ms',yunit:'A',series:[{col:5,name:'−I(D2)',color:'--rust'}],note:['TVS ters yön akımı · tepe 4,439 A · 5–6,1 ms ölçüm aralığı.','Reverse TVS current · peak 4.439 A · 5–6.1 ms measurement window.']}
};
let mode='normal', xrange=configs.normal.x.slice(), geom=null, hover=null, drag=null;
const css=k=>getComputedStyle(root).getPropertyValue(k).trim(),fmt=(n,d=2)=>n.toLocaleString(lang==='tr'?'tr-TR':'en-US',{minimumFractionDigits:d,maximumFractionDigits:d,useGrouping:false});
const transx=(r,c)=>(r[0]-c.shift)*c.scale;
const transy=(r,s)=>r[s.col]*(s.scale||1);
function updateModeText(){const c=configs[mode];$('#chartnote').textContent=c.note[lang==='tr'?0:1];$('#legend').replaceChildren(...c.series.map(s=>{const span=document.createElement('span'),i=document.createElement('i');i.style.background=css(s.color);span.append(i,document.createTextNode(s.name));return span}));}
function pick(t,c){const rows=D[c.key];let lo=0,hi=rows.length-1;while(lo<hi){const m=(lo+hi)>>1;if(transx(rows[m],c)<t)lo=m+1;else hi=m}if(lo&&Math.abs(transx(rows[lo-1],c)-t)<Math.abs(transx(rows[lo],c)-t))lo--;return rows[lo]}
function draw(){
 if(!D||!ctx)return;
 const b=cv.getBoundingClientRect(),ratio=devicePixelRatio||1,w=b.width,h=b.height;if(w<50||h<50)return;
 if(cv.width!==Math.round(w*ratio)||cv.height!==Math.round(h*ratio)){cv.width=Math.round(w*ratio);cv.height=Math.round(h*ratio)}ctx.setTransform(ratio,0,0,ratio,0,0);ctx.clearRect(0,0,w,h);
 const c=configs[mode],r=D[c.key],pad={l:w<450?52:65,r:15,t:19,b:42},gw=w-pad.l-pad.r,gh=h-pad.t-pad.b, [xmin,xmax]=xrange,[ymin,ymax]=c.y;
 const X=t=>pad.l+(t-xmin)/(xmax-xmin)*gw,Y=v=>pad.t+(ymax-v)/(ymax-ymin)*gh;
 geom={pad,gw,gh,X,Y,w,h};
 ctx.font=(w<450?'10':'11')+'px system-ui';ctx.lineWidth=1;
 const xsteps=w<500?4:7,ysteps=5;
 if((mode==='surge'||mode==='surgeCurrent')&&xmax>5&&xmin<6){ctx.fillStyle=css('--accent')+'20';ctx.fillRect(X(Math.max(5,xmin)),pad.t,Math.max(0,X(Math.min(6,xmax))-X(Math.max(5,xmin))),gh)}
 const xdec=(xmax-xmin)<1?3:(xmax-xmin)<5?2:1, ydec=mode==='surgeCurrent'?1:1;
 ctx.strokeStyle=css('--grid');ctx.fillStyle=css('--muted');ctx.textBaseline='middle';
 for(let i=0;i<=ysteps;i++){const v=ymin+(ymax-ymin)*i/ysteps,yy=Y(v);ctx.beginPath();ctx.moveTo(pad.l,yy);ctx.lineTo(w-pad.r,yy);ctx.stroke();ctx.textAlign='right';ctx.fillText(fmt(v,ydec),pad.l-8,yy)}
 for(let i=0;i<=xsteps;i++){const t=xmin+(xmax-xmin)*i/xsteps,xx=X(t);ctx.beginPath();ctx.moveTo(xx,pad.t);ctx.lineTo(xx,h-pad.b);ctx.stroke();ctx.textAlign='center';ctx.fillText(fmt(t,xdec),xx,h-pad.b+15)}
 ctx.fillStyle=css('--muted');ctx.textAlign='center';ctx.fillText(tr('Zaman','Time')+' ('+c.unit+')',pad.l+gw/2,h-8);ctx.save();ctx.translate(10,pad.t+gh/2);ctx.rotate(-Math.PI/2);ctx.fillText(c.yunit,0,0);ctx.restore();
 ctx.save();ctx.beginPath();ctx.rect(pad.l,pad.t,gw,gh);ctx.clip();
 for(const s of c.series){ctx.strokeStyle=css(s.color);ctx.lineWidth=1.7;ctx.setLineDash(s.dash||[]);let begun=false;ctx.beginPath();
 for(const row of r){const t=transx(row,c);if(t<xmin-(xmax-xmin)*.04||t>xmax+(xmax-xmin)*.04)continue;const xx=X(t),yy=Y(transy(row,s));if(!begun){ctx.moveTo(xx,yy);begun=true}else ctx.lineTo(xx,yy)}ctx.stroke();ctx.setLineDash([])}
 if(hover!==null){const row=pick(hover,c),t=transx(row,c);if(t>=xmin&&t<=xmax){const xx=X(t);ctx.strokeStyle=css('--muted');ctx.setLineDash([3,3]);ctx.beginPath();ctx.moveTo(xx,pad.t);ctx.lineTo(xx,pad.t+gh);ctx.stroke();ctx.setLineDash([]);for(const s of c.series){ctx.fillStyle=css(s.color);ctx.beginPath();ctx.arc(xx,Y(transy(row,s)),3.5,0,Math.PI*2);ctx.fill()}}}
 ctx.restore();$('#readout').textContent=fmt(xmin,xdec)+' – '+fmt(xmax,xdec)+' '+c.unit;
}
function setMode(m){mode=m;xrange=configs[mode].x.slice();hover=null;tip.hidden=true;$$('[data-mode]').forEach(el=>{el.classList.toggle('active',el.dataset.mode===m);el.setAttribute('aria-pressed',el.dataset.mode===m?'true':'false')});updateModeText();draw()}
$$('[data-mode]').forEach(el=>el.addEventListener('click',()=>setMode(el.dataset.mode)));
function clamp(a,b){const c=configs[mode],lo=c.x[0],hi=c.x[1],span=Math.min(b-a,hi-lo);a=Math.max(lo,Math.min(a,hi-span));return[a,a+span]}
function zoom(f,anchor){const c=configs[mode],span=xrange[1]-xrange[0],next=Math.max((c.x[1]-c.x[0])/90,Math.min(c.x[1]-c.x[0],span*f));let q=(anchor-xrange[0])/span; q=Math.min(1,Math.max(0,q));xrange=clamp(anchor-q*next,anchor+(1-q)*next);hover=null;tip.hidden=true;draw()}
const mid=()=>xrange[0]+(xrange[1]-xrange[0])/2;
$('#zoomin').onclick=()=>zoom(.65,mid());$('#zoomout').onclick=()=>zoom(1/.65,mid());$('#reset').onclick=()=>setMode(mode);
function pointertime(e){const b=cv.getBoundingClientRect();return xrange[0]+(e.clientX-b.left-geom.pad.l)/geom.gw*(xrange[1]-xrange[0])}
cv.addEventListener('wheel',e=>{if(!geom)return;e.preventDefault();zoom(e.deltaY>0?1.25:.8,pointertime(e))},{passive:false});
cv.addEventListener('pointerdown',e=>{if(!geom)return;drag={x:e.clientX,range:xrange.slice()};if(e.pointerType!=='touch')cv.setPointerCapture(e.pointerId);tip.hidden=true});
cv.addEventListener('pointermove',e=>{if(!geom)return;const b=cv.getBoundingClientRect();
 if(drag&&Math.abs(e.clientX-drag.x)>3){const delta=(e.clientX-drag.x)/geom.gw*(drag.range[1]-drag.range[0]);xrange=clamp(drag.range[0]-delta,drag.range[1]-delta);hover=null;tip.hidden=true;draw();return}
 const t=pointertime(e);if(t<xrange[0]||t>xrange[1]){hover=null;tip.hidden=true;draw();return}
 hover=t;const c=configs[mode],row=pick(t,c);tip.replaceChildren();
 for(const content of [tr('Zaman','Time')+': '+fmt(transx(row,c),c.unit==='ms'?5:3)+' '+c.unit,...c.series.map(s=>s.name+': '+fmt(transy(row,s),s.center===undefined?6:4)+' '+c.yunit)]){const d=document.createElement('div');d.textContent=content;tip.append(d)}
 tip.hidden=false;const left=e.clientX-b.left+14;tip.style.left=Math.max(1,Math.min(left,b.width-tip.offsetWidth-5))+'px';tip.style.top=Math.max(2,Math.min(e.clientY-b.top+12,b.height-tip.offsetHeight-4))+'px';draw()
});
function release(){drag=null}cv.addEventListener('pointerup',release);cv.addEventListener('pointercancel',release);cv.addEventListener('pointerleave',()=>{drag=null;hover=null;tip.hidden=true;draw()});
cv.addEventListener('keydown',e=>{if(['+','=','-','ArrowLeft','ArrowRight','Escape'].includes(e.key)){e.preventDefault();if(e.key==='+'||e.key==='=')zoom(.7,mid());else if(e.key==='-')zoom(1.4,mid());else if(e.key==='Escape')setMode(mode);else{let d=(xrange[1]-xrange[0])*.15*(e.key==='ArrowLeft'?-1:1);xrange=clamp(xrange[0]+d,xrange[1]+d);draw()}}});
if('ResizeObserver'in window)new ResizeObserver(draw).observe(cv);else window.addEventListener('resize',draw);
applyTheme();language();setMode('normal');
})();
