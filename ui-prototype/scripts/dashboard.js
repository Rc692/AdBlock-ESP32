import { getJson, formatNumber, formatBytes, formatUptime, escapeHtml } from './api.js';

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
  const pill = document.querySelector('#connection-pill');
  try {
    const data = await getJson('/api/dashboard');
    pill.classList.add('online');
    pill.querySelector('span').textContent = 'Conectado';
    document.querySelector('#prototype-note').classList.add('hidden');
    const active = Boolean(data.protectionActive);
    setText('protection-label', active ? 'Filtragem DNS ativa neste dispositivo' : 'Filtragem DNS pausada ou desativada');
    setText('protection-tag', active ? 'ATIVA' : 'PAUSADA');
    document.querySelector('#protection-banner').classList.toggle('protection-off', !active);
    setText('metric-queries', formatNumber(data.totalQueries));
    setText('metric-blocked', formatNumber(data.blockedQueries));
    setText('metric-rate', `${Number(data.blockedPct || 0).toFixed(1).replace('.', ',')}%`);
    setText('metric-latency', `${Number(data.avgLatencyMs || 0).toFixed(1).replace('.', ',')} ms`);
    setText('metric-blocked-foot', `${formatNumber(data.totalHashes)} hashes de domínio carregados`);
    setText('health-wifi', `${data.ssid || 'Conectado'} · ${data.rssi} dBm`);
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
  } catch {
    pill.classList.remove('online');
    pill.querySelector('span').textContent = 'Sem conexão';
    document.querySelector('#prototype-note').classList.remove('hidden');
    throw new Error('Não foi possível consultar /api/dashboard.');
  }
}

export async function loadDevices() {
  const grid = document.querySelector('#devices-grid');
  try {
    const data = await getJson('/api/dashboard');
    const clients = data.topClients || [];
    grid.innerHTML = clients.length ? clients.map(client => `<article class="panel client-card"><div class="client-card-head"><span class="client-avatar">${escapeHtml((client.name || '?').slice(0, 1).toUpperCase())}</span><div><b>${escapeHtml(client.name || 'Dispositivo')}</b><small>${escapeHtml(client.ip)}</small></div></div><div class="client-stats"><span>${formatNumber(client.count)} consultas</span><b>${formatNumber(client.blocked)} bloqueadas</b></div></article>`).join('') : '<div class="panel list-empty">Nenhum aparelho enviou consultas DNS.</div>';
  } catch {
    grid.innerHTML = '<div class="panel list-empty">Conecte o dispositivo para carregar os aparelhos observados.</div>';
  }
}
