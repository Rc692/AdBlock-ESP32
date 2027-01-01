import { loadDashboard, loadDevices } from './dashboard.js';
import { loadLists } from './lists.js';
import { loadQueries } from './queries.js';

const pages = new Map([
  ['overview', 'Visão geral'], ['parental', 'Controle parental'], ['filters', 'Filtros e regras'],
  ['queries', 'Consultas DNS'], ['devices', 'Dispositivos'], ['settings', 'Configurações']
]);

function navigate(page) {
  if (!pages.has(page)) return;
  document.querySelectorAll('.page-view').forEach(view => view.classList.toggle('hidden', view.id !== `page-${page}`));
  document.querySelectorAll('.nav-link').forEach(link => link.classList.toggle('active', link.dataset.page === page));
  document.querySelector('#page-crumb').textContent = pages.get(page);
  history.replaceState(null, '', `#${page}`);
  closeMobileNav();
  if (page === 'overview') loadDashboard().catch(() => {});
  if (page === 'filters') loadLists();
  if (page === 'queries') loadQueries();
  if (page === 'devices') loadDevices();
}

function closeMobileNav() {
  document.querySelector('#sidebar').classList.remove('open');
  document.querySelector('#mobile-scrim').classList.add('hidden');
  document.querySelector('#menu-toggle').setAttribute('aria-expanded', 'false');
}

document.querySelectorAll('.nav-link').forEach(link => link.addEventListener('click', () => navigate(link.dataset.page)));
document.querySelectorAll('[data-goto]').forEach(link => link.addEventListener('click', () => navigate(link.dataset.goto)));
document.querySelectorAll('.settings-link').forEach(link => link.addEventListener('click', () => {
  document.querySelectorAll('.settings-link').forEach(item => item.classList.toggle('active', item === link));
  document.querySelectorAll('.settings-section').forEach(section => section.classList.toggle('hidden', section.id !== `settings-${link.dataset.settings}`));
}));

document.querySelector('#menu-toggle').addEventListener('click', event => {
  const open = !document.querySelector('#sidebar').classList.contains('open');
  document.querySelector('#sidebar').classList.toggle('open', open);
  document.querySelector('#mobile-scrim').classList.toggle('hidden', !open);
  event.currentTarget.setAttribute('aria-expanded', String(open));
});
document.querySelector('#mobile-scrim').addEventListener('click', closeMobileNav);
window.addEventListener('hashchange', () => navigate(location.hash.slice(1) || 'overview'));
document.querySelector('#refresh-dashboard').addEventListener('click', () => loadDashboard().catch(() => {}));
document.querySelector('#refresh-lists').addEventListener('click', () => loadLists());
document.querySelector('#refresh-queries').addEventListener('click', () => loadQueries());
document.querySelector('#refresh-devices').addEventListener('click', () => loadDevices());
navigate(location.hash.slice(1) || 'overview');
