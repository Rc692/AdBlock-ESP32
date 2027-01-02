import { getJson, postForm, formatNumber, formatBytes, formatUptime, escapeHtml, notify, setBusy } from './api.js';

function setText(id, value) { document.getElementById(id).textContent = value; }

function renderChart(allowed = [], blocked = []) {
  const target = document.querySelector('#activity-chart');
  if (!allowed.some(Number) && !blocked.some(Number)) {
    target.innerHTML = '<div class="empty-state"><span class="empty-icon">⌁</span><b>Sem dados para exibir</b><small>A atividade será carregada do dispositivo quando conectado.</small></div>';
    return;
  }
  const width = 720, height = 150, top = 10, base = 126, count = Math.max(allowed.length, blocked.length, 1);
  const max = Math.max(1, ...allowed.map(Number), ...blocked.map(Number));
  const pathFor = values => values.map((value, index) => {
    const x = count === 1 ? width / 2 : index * (width / (count - 1));
    const y = base - (Number(value) / max) * (base - top);
    return `${index ? 'L' : 'M'}${x.toFixed(1)},${y.toFixed(1)}`;
  }).join(' ');
  target.innerHTML = `<svg class="chart-svg" viewBox="0 0 ${width} ${height}" role="img" aria-label="Consultas DNS permitidas e bloqueadas por hora"><line class="chart-grid-line" x1="0" y1="12" x2="${width}" y2="12"/><line class="chart-grid-line" x1="0" y1="68" x2="${width}" y2="68"/><line class="chart-grid-line" x1="0" y1="126" x2="${width}" y2="126"/><path class="chart-line-allowed" d="${pathFor(allowed)}"/><path class="chart-line-blocked" d="${pathFor(blocked)}"/></svg>`;
}

export async function loadDashboard() {
  mountAllowedMetric();
  const pill = document.querySelector('#connection-pill');
  try {
    const [data, system] = await Promise.all([
      getJson('/api/dashboard'),
      getJson('/api/status').catch(() => null)
    ]);
    pill.classList.add('online');
    pill.querySelector('span').textContent = 'Conectado';
    document.querySelector('#prototype-note').classList.add('hidden');
    const active = Boolean(data.protectionActive);
    setText('protection-label', active ? 'Filtragem DNS ativa neste dispositivo' : 'Filtragem DNS pausada ou desativada');
    setText('protection-tag', active ? 'ATIVA' : 'PAUSADA');
    document.querySelector('#protection-banner').classList.toggle('protection-off', !active);
    setText('metric-queries', formatNumber(data.totalQueries));
    setText('metric-blocked', formatNumber(data.blockedQueries));
    setText('metric-allowed', formatNumber(Math.max(0, Number(data.totalQueries) - Number(data.blockedQueries))));
    setText('metric-rate', `${Number(data.blockedPct || 0).toFixed(1).replace('.', ',')}%`);
    setText('metric-latency', `${Number(data.avgLatencyMs || 0).toFixed(1).replace('.', ',')} ms`);
    setText('metric-blocked-foot', `${formatNumber(data.totalHashes)} hashes de domínio carregados`);
    setText('health-wifi', system?.apMode ? 'Modo AP de configuração' : `Conectado · ${data.rssi} dBm`);
    const provider = data.dohProviders?.primary;
    setText('health-upstream', data.upstreamMode === 0 ? `DoH · ${provider?.failures ? 'com falhas registradas' : 'configurado'}` : 'DNS UDP');
    setText('health-heap', `${formatBytes(data.freeHeap)} livres`);
    setText('health-psram', data.totalPsram ? `${formatBytes(data.freePsram)} livres` : 'Não detectada');
    setText('health-fs', `${formatBytes(data.fsUsed)} / ${formatBytes(data.fsTotal)}`);
    setText('health-uptime', formatUptime(data.uptimeSec));
    renderChart(data.hourlyAllowed || [], data.hourlyBlocked || []);
    const top = document.querySelector('#top-blocked');
    top.innerHTML = (data.topBlocked || []).length
      ? data.topBlocked.map((item, index) => `<div class="rank-row"><span class="rank-index">${index + 1}</span><b>${escapeHtml(item.name)}</b><span>${formatNumber(item.count)}</span></div>`).join('')
      : '<span>Nenhum domínio bloqueado registrado desde a inicialização.</span>';
    const clients = data.topClients || [];
    document.querySelector('#device-summary').innerHTML = clients.length
      ? clients.slice(0, 4).map(client => `<span class="mini-client"><b>${escapeHtml(client.name || client.ip)}</b><small>${formatNumber(client.count)} consultas</small></span>`).join('')
      : '<span class="empty-icon">⌘</span><span>Nenhum aparelho observado ainda.</span>';
    return data;
  } catch (error) {
    pill.classList.remove('online');
    pill.querySelector('span').textContent = 'Sem conexão';
    document.querySelector('#prototype-note').classList.remove('hidden');
    const failure = new Error(error.message || 'Não foi possível consultar /api/dashboard.');
    failure.status = error.status; failure.code = error.code;
    throw failure;
  }
}

function mountAllowedMetric() {
  if (document.querySelector('#metric-allowed')) return;
  const blockedCard = document.querySelector('#metric-blocked')?.closest('.metric-card');
  if (!blockedCard) return;
  const card = blockedCard.cloneNode(true);
  card.querySelector('.metric-icon').textContent = '✓';
  card.querySelector('.metric-icon').className = 'metric-icon mint';
  card.querySelector('.metric-title span:last-child').textContent = 'Permitidas';
  card.querySelector('.metric-value').id = 'metric-allowed';
  card.querySelector('.metric-value').textContent = '—';
  card.querySelector('.metric-foot').id = 'metric-allowed-foot';
  card.querySelector('.metric-foot').textContent = 'Consultas sem bloqueio';
  blockedCard.after(card);
}

export async function loadDevices() {
  const grid = document.querySelector('#devices-grid');
  try {
    const data = await getJson('/api/dashboard');
    const clients = data.topClients || [];
    grid.innerHTML = clients.length ? clients.map(client => `<article class="panel client-card"><div class="client-card-head"><span class="client-avatar">${clientIcon(client.icon)}</span><div><b>${escapeHtml(client.name || 'Dispositivo')}</b><small>${escapeHtml(client.ip)}</small></div></div><div class="client-stats"><span>${formatNumber(client.count)} consultas</span><b>${formatNumber(client.blocked)} bloqueadas</b></div><form class="rename-client-form"><input type="hidden" name="ip" value="${escapeHtml(client.ip)}"><label>Nome do aparelho<input name="name" maxlength="31" value="${escapeHtml(client.name || '')}" placeholder="Nome personalizado"></label><label>Ícone<select name="icon">${iconOptions(client.icon)}</select></label><button class="button button-secondary" type="submit">Salvar</button></form></article>`).join('') : '<div class="panel list-empty">Nenhum aparelho enviou consultas DNS.</div>';
    grid.querySelectorAll('.rename-client-form').forEach(form => form.addEventListener('submit', async event => {
      event.preventDefault(); const values = Object.fromEntries(new FormData(form).entries());
      if (values.name.length > 31) return notify('O nome deve ter até 31 caracteres.', 'error');
      const button = form.querySelector('button'); setBusy(button, true);
      try { await postForm('/api/clients/rename', values); notify('Dispositivo atualizado.', 'success'); await loadDevices(); }
      catch (error) { notify(error.message || 'Falha ao renomear dispositivo.', 'error'); }
      finally { setBusy(button, false); }
    }));
  } catch (error) {
    const message = error.code === 'TIMEOUT' ? error.message : error.status === 401 ? 'Sessão expirada. Entre novamente no painel.' : 'Não foi possível carregar os aparelhos. Verifique origem, sessão e conexão com o ESP32.';
    grid.innerHTML = `<div class="panel list-empty">${escapeHtml(message)}</div>`;
  }
}

function clientIcon(value) {
  const icons = ['◉', '▯', '▣', '▰', '🎮', '▤'];
  return icons[Number(value)] || icons[0];
}

function iconOptions(value) {
  return ['Dispositivo', 'Celular', 'Computador', 'Smart TV', 'Console', 'Tablet'].map((label, index) => `<option value="${index}" ${Number(value) === index ? 'selected' : ''}>${label}</option>`).join('');
}

export function bindProtectionControls() {
  mountProtectionControls();
  document.querySelectorAll('[data-protection-mode]').forEach(button => button.addEventListener('click', async () => {
    const mode = button.dataset.protectionMode;
    if (mode === 'off' && !window.confirm('Desativar o bloqueio DNS?')) return;
    setBusy(button, true);
    try { await postForm('/api/protection', { mode }); notify('Estado do bloqueio atualizado.', 'success'); await loadDashboard(); }
    catch (error) { notify(error.message || 'Não foi possível alterar o bloqueio.', 'error'); }
    finally { setBusy(button, false); }
  }));
}

function mountProtectionControls() {
  if (document.querySelector('.protection-actions')) return;
  const banner = document.querySelector('#protection-banner'); if (!banner) return;
  const actions = document.createElement('div'); actions.className = 'button-row protection-actions';
  actions.innerHTML = `<button class="button button-secondary" type="button" data-protection-mode="on">Ativar bloqueio</button><button class="button button-secondary" type="button" data-protection-mode="pause5">Pausar por 5 min</button><button class="button button-secondary" type="button" data-protection-mode="pause30">Pausar por 30 min</button><button class="button button-danger" type="button" data-protection-mode="off">Desativar bloqueio</button>`;
  banner.after(actions);
}
