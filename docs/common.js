/* Shared UI helpers for Chapter 01 Interactive Lessons (thanh-ph08) */
window.embLang = localStorage.getItem("emb_lang") || "vi";

function applyTheme(theme) {
  document.documentElement.setAttribute("data-theme", theme);
  localStorage.setItem("emb_theme", theme);
  const btn = document.getElementById("theme-btn");
  if (btn) btn.textContent = theme === "dark" ? "☀️" : "🌙";
}

function toggleTheme() {
  const cur = document.documentElement.getAttribute("data-theme") || "dark";
  applyTheme(cur === "dark" ? "light" : "dark");
}

function setLang(lang) {
  window.embLang = lang;
  localStorage.setItem("emb_lang", lang);
  document.documentElement.lang = lang;
  const bVi = document.getElementById("btn-vi");
  const bEn = document.getElementById("btn-en");
  if (bVi) bVi.classList.toggle("active", lang === "vi");
  if (bEn) bEn.classList.toggle("active", lang === "en");
  if (typeof window.onLangChange === "function") {
    window.onLangChange(lang);
  }
}

function toggleAllDetails(selector, open) {
  document.querySelectorAll(selector).forEach(d => { d.open = open; });
}

function copyCmd(id, btn) {
  const el = document.getElementById(id);
  if (!el) return;
  navigator.clipboard.writeText(el.textContent).then(() => {
    const old = btn.textContent;
    btn.textContent = window.embLang === "vi" ? "Đã copy ✓" : "Copied ✓";
    setTimeout(() => { btn.textContent = old; }, 1400);
  });
}

function initTocSpy() {
  const links = Array.from(document.querySelectorAll("#toc-list a"));
  if (!links.length) return;
  const targets = links.map(a => document.querySelector(a.getAttribute("href"))).filter(Boolean);
  const observer = new IntersectionObserver(entries => {
    entries.forEach(entry => {
      if (entry.isIntersecting) {
        const id = "#" + entry.target.id;
        links.forEach(a => a.classList.toggle("active", a.getAttribute("href") === id));
      }
    });
  }, { rootMargin: "-15% 0px -70% 0px", threshold: 0.01 });
  targets.forEach(t => observer.observe(t));
}

function initCommon() {
  applyTheme(localStorage.getItem("emb_theme") || "dark");
  setLang(localStorage.getItem("emb_lang") || "vi");
  initTocSpy();
}
