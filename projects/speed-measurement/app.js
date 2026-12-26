(() => {
  const root = document.documentElement;
  const $ = (s) => document.querySelector(s);
  let lang = 'tr', theme = 'light';
  try { lang = localStorage.getItem('portfolio-language') === 'en' ? 'en' : 'tr'; theme = localStorage.getItem('portfolio-theme') === 'dark' ? 'dark' : 'light'; } catch {}
  const items = [...document.querySelectorAll('[data-en]')].map(el => [el, el.innerHTML, el.dataset.en]);
  const tr = (a,b) => lang === 'tr' ? a : b;
  function setLang(){
    root.lang = lang;
    for (const [el,a,b] of items) el.innerHTML = lang === 'tr' ? a : b;
    document.title = tr('PIC18F45K22 Tabanlı Hız Ölçüm Sistemi | Samet Arslan','PIC18F45K22 Speed Measurement System | Samet Arslan');
    $('#language').textContent = tr('EN','TR');
    $('#language').setAttribute('aria-label',tr('İngilizceye geç','Switch to Turkish'));
    $('#theme').setAttribute('aria-label',tr('Temayı değiştir','Toggle theme'));
    update();
  }
  function setTheme(){root.dataset.theme=theme; $('#theme').textContent=theme==='dark'?'☀':'◐';}
  function update(){
    const dt=Number($('#time').value), speed=180/dt;
    $('#time-value').textContent=dt.toLocaleString(lang==='tr'?'tr-TR':'en-US')+' ms';
    $('#speed').textContent=speed.toLocaleString(lang==='tr'?'tr-TR':'en-US',{minimumFractionDigits:2,maximumFractionDigits:2})+tr(' km/sa',' km/h');
    const alarm=speed>5;
    $('#calc-status').textContent=alarm?tr('Limit aşıldı · flaşör etkin','Over limit · flasher active'):tr('Limit içinde · flaşör kapalı','Within limit · flasher off');
    $('#calc-status').classList.toggle('alarm',alarm);
  }
  $('#language').addEventListener('click',()=>{lang=lang==='tr'?'en':'tr';try{localStorage.setItem('portfolio-language',lang)}catch{}setLang()});
  $('#theme').addEventListener('click',()=>{theme=theme==='light'?'dark':'light';try{localStorage.setItem('portfolio-theme',theme)}catch{}setTheme()});
  $('#time').addEventListener('input',update);
  setTheme();setLang();
})();
