import { getJson, formatNumber, escapeHtml } from './api.js';

const labels = { 0: 'Permitida', 1: 'Lista', 2: 'Regra personalizada', 3: 'Aplicativo', 4: 'Allowlist', 5: 'Cache', 6: 'Rastreador', 7: 'Categoria', 8: 'SafeSearch', 9: 'Horário' };

export async function loadQueries() {
  const target = document.querySelector('#query-results');
  try {
    const data = await getJson('/api/querylog?view=all');
    const entries = data.entries || [];
    if (!entries.length) { target.innerHTML = '<div class="list-empty">Nenhuma consulta recente no registro.</div>'; return; }
    target.innerHTML = `<div class="query-table-head"><span>Domínio</span><span>Dispositivo</span><span>Resultado</span><span>Latência</span></div>${entries.map(entry => `<div class="query-row"><b>${escapeHtml(entry.domain)}</b><span>${escapeHtml(entry.clientName || entry.client || '—')}</span><span class="query-result ${Number(entry.status) > 0 && Number(entry.status) !== 4 && Number(entry.status) !== 5 ? 'blocked' : ''}">${labels[entry.status] || 'DNS'}</span><span>${formatNumber(entry.lat)} ms</span></div>`).join('')}`;
  } catch (error) {
    const message = error.code === 'TIMEOUT' ? error.message : error.status === 401 ? 'Sessão expirada. Entre novamente no painel.' : 'Não foi possível consultar o registro DNS. Verifique origem e conexão com o ESP32.';
    target.innerHTML = `<div class="list-empty">${escapeHtml(message)}</div>`;
  }
}
