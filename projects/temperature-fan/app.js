(() => {
  'use strict';
  const root = document.documentElement;
  const $ = id => document.getElementById(id);
  let lang = 'tr', theme = 'light';
  try {
    lang = localStorage.getItem('portfolio-language') === 'en' ? 'en' : 'tr';
    theme = localStorage.getItem('portfolio-theme') === 'dark' ? 'dark' : 'light';
  } catch {}
  const items = [...document.querySelectorAll('[data-en]')].map(el => [el,el.innerHTML,el.dataset.en]);
  const tr = (a,b) => lang === 'tr' ? a : b;
  const fmt = (n, digits=2) => Number.isFinite(n) ? n.toLocaleString(tr('tr-TR','en-US'),{minimumFractionDigits:digits,maximumFractionDigits:digits}) : '—';
  const R1=4700,R2=4700,R8=330000,B=3900;
  const ntc = (t,r25) => r25*Math.exp(B*(1/(t+273.15)-1/298.15));
  const vnode = (t,r25,vcc,vo) => {
    const a=R1+ntc(t,r25);
    return (vcc/a+vo/R8)/(1/a+1/R2+1/R8);
  };
  // Algebraically invert the switching KCL equation to solve the ideal threshold.
  const threshold = (vcc,vref,vo,r25) => {
    const den=vref/R2+(vref-vo)/R8;
    const r=(vcc-vref)/den-R1;
    if (!(den>0) || !(r>0)) return NaN;
    const inv=1/298.15+Math.log(r/r25)/B;
    return inv>0 ? 1/inv-273.15 : NaN;
  };
  const degrees = n => Number.isFinite(n) ? fmt(n,1)+' °C' : '—';
  function update() {
    const vcc=Number($('vcc').value),r25=Number($('r25').value),pot=Number($('pot').value);
    const vref=vcc*.5*pot/100;
    const ton=threshold(vcc,vref,0,r25),toff=threshold(vcc,vref,vcc,r25);
    $('pot-value').textContent=pot+'%';
    $('ref-out').textContent=fmt(vref)+' V';
    $('on-out').textContent=degrees(ton);
    $('off-out').textContent=degrees(toff);
    $('width-out').textContent=Number.isFinite(ton-toff)?fmt(ton-toff,1)+' °C':'—';
    const left=56,right=620,top=18,bottom=272,ymax=vcc*.55;
    const x=t=>left+t/100*(right-left);
    const y=v=>bottom-(v/ymax)*(bottom-top);
    const path=vo=>Array.from({length:101},(_,t)=>(t===0?'M':'L')+x(t).toFixed(2)+' '+y(vnode(t,r25,vcc,vo)).toFixed(2)).join(' ');
    let parts=['<title>'+tr('Sıcaklık-gerilim eğrileri ve ayarlanabilir referans','Temperature-voltage curves and adjustable reference')+'</title>'];
    for (let t=0;t<=100;t+=20) {
      parts.push('<line class="gridline" x1="'+x(t)+'" y1="'+top+'" x2="'+x(t)+'" y2="'+bottom+'"/>');
      parts.push('<text x="'+x(t)+'" y="'+(bottom+20)+'" text-anchor="middle">'+t+'</text>');
    }
    for(let i=0;i<=5;i++){
      const v=ymax*i/5;
      parts.push('<line class="gridline" x1="'+left+'" y1="'+y(v)+'" x2="'+right+'" y2="'+y(v)+'"/>');
      parts.push('<text x="'+(left-8)+'" y="'+(y(v)+4)+'" text-anchor="end">'+fmt(v,1)+'</text>');
    }
    if(Number.isFinite(ton) && Number.isFinite(toff) && ton>=0 && toff<=100) {
      const a=x(Math.max(0,toff)),b=x(Math.min(100,ton));
      if(b>=a)parts.push('<rect x="'+a+'" y="'+top+'" width="'+(b-a)+'" height="'+(bottom-top)+'" fill="var(--accent)" opacity=".12"/>');
    }
    parts.push('<path class="curve-lo" d="'+path(0)+'"/>','<path class="curve-hi" d="'+path(vcc)+'"/>');
    parts.push('<line class="refline" x1="'+left+'" y1="'+y(vref)+'" x2="'+right+'" y2="'+y(vref)+'"/>');
    for(const [t,cl] of [[ton,'var(--accent2)'],[toff,'var(--accent)']]){
      if(Number.isFinite(t)&&t>=0&&t<=100)parts.push('<circle cx="'+x(t)+'" cy="'+y(vref)+'" r="4" fill="'+cl+'" stroke="var(--surface)" stroke-width="1.5"/>');
    }
    parts.push('<text x="'+((left+right)/2)+'" y="313" text-anchor="middle">'+tr('Sıcaklık (°C)','Temperature (°C)')+'</text>','<text x="16" y="142" text-anchor="middle" transform="rotate(-90 16 142)">'+tr('Gerilim (V)','Voltage (V)')+'</text>');
    $('model-plot').innerHTML=parts.join('');
    $('model-plot').setAttribute('aria-label',tr('Teorik NTC gerilim eğrileri; açma '+degrees(ton)+', kapama '+degrees(toff),'Theoretical NTC voltage curves; turn-on '+degrees(ton)+', turn-off '+degrees(toff)));
  }
  function setLang() {
    root.lang=lang;
    for(const [el,a,b] of items)el.innerHTML=lang==='tr'?a:b;
    document.title=tr('Sıcaklık Kontrollü Fan ve Alarm Devresi | Samet Arslan','Temperature-Controlled Fan and Alarm Circuit | Samet Arslan');
    $('language').textContent=tr('EN','TR');
    $('language').setAttribute('aria-label',tr('İngilizceye geç','Switch to Turkish'));
    $('theme').setAttribute('aria-label',tr('Temayı değiştir','Toggle theme'));
    update();
  }
  function setTheme(){root.dataset.theme=theme;$('theme').textContent=theme==='dark'?'☀':'◐';}
  $('language').addEventListener('click',()=>{lang=lang==='tr'?'en':'tr';try{localStorage.setItem('portfolio-language',lang)}catch{}setLang()});
  $('theme').addEventListener('click',()=>{theme=theme==='light'?'dark':'light';try{localStorage.setItem('portfolio-theme',theme)}catch{}setTheme()});
  for(const id of ['vcc','r25','pot'])$(id).addEventListener('input',update);
  setTheme();setLang();
})();
