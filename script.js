(() => {
  "use strict";
  const elements = document.querySelectorAll("[data-en]");
  const labeled = document.querySelectorAll("[data-en-label]");
  const buttons = document.querySelectorAll("[data-lang]");
  const nav = document.getElementById("navigation");
  const menu = document.querySelector(".menu-toggle");
  const themeToggle = document.querySelector(".theme-toggle");
  const themeIcon = themeToggle.querySelector(".theme-icon");
  const themeMeta = document.querySelector('meta[name="theme-color"]');
  const meta = document.querySelector('meta[name="description"]');
  const originalDescription = meta.content;
  const titleElement = document.querySelector("title");
  const originalTitle = document.title;
  const englishTitle = titleElement.dataset.pageTitleEn || "Samet Arslan | Engineering Portfolio";
  const englishDescription = meta.dataset.descriptionEn || "Samet Arslan — Electrical and Electronics Engineering student. PCB design, embedded systems and electronics hardware projects.";
  elements.forEach(el => { el.dataset.tr = el.textContent; });
  labeled.forEach(el => { el.dataset.trLabel = el.getAttribute("aria-label"); });

  function closeMenu() {
    nav.classList.remove("open");
    menu.setAttribute("aria-expanded", "false");
  }

  // Theme starts light on every fresh page load; no persistent theme preference.
  function updateThemeControl() {
    const dark = document.documentElement.dataset.theme === "dark";
    const en = document.documentElement.lang === "en";
    const label = dark
      ? (en ? "Switch to light mode" : "Açık moda geç")
      : (en ? "Switch to dark mode" : "Koyu moda geç");
    themeToggle.setAttribute("aria-pressed", String(dark));
    themeToggle.setAttribute("aria-label", label);
    themeToggle.title = label;
    themeIcon.textContent = dark ? "☀" : "☾";
    themeMeta.content = dark ? "#10141b" : "#F5F7FA";
  }

  themeToggle.addEventListener("click", () => {
    document.documentElement.dataset.theme =
      document.documentElement.dataset.theme === "dark" ? "light" : "dark";
    updateThemeControl();
  });

  function setLanguage(lang) {
    if (lang !== "tr" && lang !== "en") lang = "tr";
    document.documentElement.lang = lang;
    updateThemeControl();
    elements.forEach(el => { el.textContent = el.dataset[lang]; });
    labeled.forEach(el => { el.setAttribute("aria-label", el.dataset[lang + "Label"]); });
    buttons.forEach(btn => {
      btn.setAttribute("aria-pressed", String(btn.dataset.lang === lang));
    });
    document.title = lang === "tr" ? originalTitle : englishTitle;
    meta.content = lang === "tr" ? originalDescription : englishDescription;
    try { localStorage.setItem("portfolio-language", lang); } catch (_) { /* Storage unavailable. */ }
  }

  buttons.forEach(btn => btn.addEventListener("click", () => setLanguage(btn.dataset.lang)));
  menu.addEventListener("click", () => {
    const open = nav.classList.toggle("open");
    menu.setAttribute("aria-expanded", String(open));
  });
  nav.querySelectorAll("a").forEach(link => link.addEventListener("click", closeMenu));
  document.addEventListener("keydown", event => {
    if (event.key === "Escape" && nav.classList.contains("open")) {
      closeMenu();
      menu.focus();
    }
  });
  window.matchMedia("(min-width: 1081px)").addEventListener("change", event => {
    if (event.matches) closeMenu();
  });
  const filterButtons = Array.from(document.querySelectorAll("[data-project-filter]"));
  const projectGroups = Array.from(document.querySelectorAll("[data-project-group]"));
  if (filterButtons.length && projectGroups.length) {
    function showGroup(key) {
      filterButtons.forEach(button => button.setAttribute("aria-pressed", String(button.dataset.projectFilter === key)));
      projectGroups.forEach(group => { group.hidden = group.dataset.projectGroup !== key; });
    }
    filterButtons.forEach(button => button.addEventListener("click", () => showGroup(button.dataset.projectFilter)));
    showGroup(filterButtons[0].dataset.projectFilter);
    document.documentElement.classList.add("projects-enhanced");
  }
  // Match navigation links to sections as the visitor scrolls.
  function installSectionTracking(links) {
    const pairs = Array.from(links).map(link => {
      const href = link.getAttribute("href");
      return { link, target: href && href.startsWith("#") ? document.getElementById(href.slice(1)) : null };
    }).filter(pair => pair.target);
    if (!pairs.length) return;
    let queued = false;
    let active = null;
    function select(pair) {
      if (active === pair) return;
      active = pair;
      pairs.forEach(item => {
        if (item === pair) item.link.setAttribute("aria-current", "location");
        else item.link.removeAttribute("aria-current");
      });
    }
    function update() {
      queued = false;
      const offset = (document.querySelector(".site-header")?.getBoundingClientRect().height || 76) + 28;
      let current = pairs[0];
      for (const pair of pairs) {
        if (pair.target.getBoundingClientRect().top <= offset) current = pair;
      }
      const pageHeight = document.documentElement.scrollHeight;
      if (pageHeight > window.innerHeight + 20 && window.scrollY + window.innerHeight >= pageHeight - 4) {
        current = pairs[pairs.length - 1];
      }
      select(current);
    }
    function scheduleUpdate() {
      if (!queued) {
        queued = true;
        window.requestAnimationFrame(update);
      }
    }
    pairs.forEach(pair => pair.link.addEventListener("click", () => select(pair)));
    window.addEventListener("scroll", scheduleUpdate, { passive: true });
    window.addEventListener("resize", scheduleUpdate);
    window.addEventListener("load", scheduleUpdate);
    scheduleUpdate();
  }
  installSectionTracking(nav.querySelectorAll('a[href^="#"]'));
  installSectionTracking(document.querySelectorAll('.project-toc a[href^="#"]'));
  let initial = "tr";
  try { initial = localStorage.getItem("portfolio-language") || "tr"; } catch (_) { /* Use Turkish. */ }
  setLanguage(initial);
  document.getElementById("year").textContent = new Date().getFullYear();
})();
