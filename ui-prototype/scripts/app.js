import { loadDashboard, loadDevices, bindProtectionControls } from './dashboard.js';
import { loadLists } from './lists.js';
import { loadQueries } from './queries.js';
import { loadSettings } from './settings.js';
import { loadParental } from './parental.js';
import { initRewrites, loadRewrites } from './rewrites.js';
import { notify, setBusy } from './api.js';

const pages = new Map([
  ['overview', 'Visão geral'], ['parental', 'Controle parental'], ['filters', 'Filtros e regras'],
  ['rewrites', 'DNS Rewrites'], ['queries', 'Consultas DNS'], ['devices', 'Dispositivos'], ['settings', 'Configurações']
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
  if (page === 'rewrites') loadRewrites();
  if (page === 'queries') loadQueries();
  if (page === 'devices') loadDevices();
  if (page === 'settings') loadSettings();
  if (page === 'parental') loadParental();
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
document.querySelector('#refresh-dashboard').addEventListener('click', async event => {
  const button = event.currentTarget; setBusy(button, true, 'Atualizando…');
  try { await loadDashboard(); }
  catch (error) { notify(error.code === 'TIMEOUT' ? error.message : error.status === 401 ? 'Sessão expirada. Entre novamente no painel.' : 'Não foi possível atualizar o dashboard. Verifique origem, sessão e conexão.', 'error'); }
  finally { setBusy(button, false); }
});
document.querySelector('#refresh-lists').addEventListener('click', () => loadLists());
document.querySelector('#refresh-queries').addEventListener('click', () => loadQueries());
document.querySelector('#refresh-devices').addEventListener('click', () => loadDevices());
bindProtectionControls();
initRewrites();
navigate(location.hash.slice(1) || 'overview');
