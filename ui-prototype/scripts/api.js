const pendingGets = new Map();

async function readResponse(response) {
  const text = await response.text();
  let data;
  try { data = text ? JSON.parse(text) : null; }
  catch {
    if (!response.ok) throw new Error(`HTTP ${response.status}`);
    throw new Error('Resposta inválida recebida do firmware.');
  }
  if (!data || typeof data !== 'object' || Array.isArray(data)) {
    if (!response.ok) throw new Error(`HTTP ${response.status}`);
    throw new Error('Resposta inválida recebida do firmware.');
  }
  if (!response.ok || data.ok === false) {
    const error = new Error(data.error || `HTTP ${response.status}`);
    error.status = response.status;
    throw error;
  }
  return data;
}

async function requestJson(path, options = {}, timeoutMs = 15000) {
  const controller = new AbortController();
  const timer = window.setTimeout(() => controller.abort(), timeoutMs);
  try {
    const response = await fetch(path, { ...options, signal: controller.signal });
    return await readResponse(response);
  } catch (error) {
    if (controller.signal.aborted) {
      const timeout = new Error(`Tempo esgotado após ${Math.round(timeoutMs / 1000)} s. A operação pode ter sido recebida; confira o estado antes de repetir.`);
      timeout.code = 'TIMEOUT';
      throw timeout;
    }
    throw error;
  } finally {
    window.clearTimeout(timer);
  }
}

export function getJson(path) {
  if (pendingGets.has(path)) return pendingGets.get(path);
  const timeoutMs = path === '/api/wifi/scan' ? 30000 : 12000;
  const request = requestJson(path, { credentials: 'same-origin', cache: 'no-store' }, timeoutMs)
    .finally(() => pendingGets.delete(path));
  pendingGets.set(path, request);
  return request;
}

export async function postForm(path, values) {
  const body = new URLSearchParams();
  Object.entries(values).forEach(([key, value]) => body.set(key, String(value ?? '')));
  return requestJson(path, {
    method: 'POST', credentials: 'same-origin',
    headers: { 'Content-Type': 'application/x-www-form-urlencoded', 'X-Requested-With': 'AdBlock-ESP32' },
    body
  }, 20000);
}

export async function postFile(path, file) {
  const body = new FormData(); body.append('firmware', file, file.name);
  return requestJson(path, {
    method: 'POST', credentials: 'same-origin',
    headers: { 'X-Requested-With': 'AdBlock-ESP32', 'X-OTA-Size': String(file.size) }, body
  }, 90000);
}

export function setBusy(button, busy, label = 'Processando…') {
  if (!button) return;
  if (busy) {
    button.dataset.originalMarkup = button.innerHTML;
    button.textContent = label;
    button.disabled = true;
    button.setAttribute('aria-busy', 'true');
  } else {
    if (button.dataset.originalMarkup !== undefined) {
      button.innerHTML = button.dataset.originalMarkup;
      delete button.dataset.originalMarkup;
    }
    button.disabled = false;
    button.removeAttribute('aria-busy');
  }
}

export function notify(message, type = 'info') {
  let host = document.querySelector('#toast-region');
  if (!host) { host = document.createElement('div'); host.id = 'toast-region'; host.className = 'toast-region'; host.setAttribute('aria-live', 'polite'); document.body.append(host); }
  const item = document.createElement('div');
  item.className = `toast toast-${type}`;
  item.setAttribute('role', type === 'error' ? 'alert' : 'status');
  item.textContent = message;
  host.append(item);
  window.setTimeout(() => item.remove(), 5000);
}

export function escapeHtml(value) {
  return String(value ?? '').replace(/[&<>"']/g, char => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;', "'": '&#39;' })[char]);
}

export function formatNumber(value) {
  return new Intl.NumberFormat('pt-BR').format(Number(value) || 0);
}

export function formatBytes(value) {
  const bytes = Number(value);
  if (!Number.isFinite(bytes) || bytes < 0) return '—';
  if (bytes < 1024) return `${formatNumber(bytes)} B`;
  const units = ['KB', 'MB', 'GB'];
  let size = bytes / 1024, index = 0;
  while (size >= 1024 && index < units.length - 1) { size /= 1024; index++; }
  return `${size.toFixed(1).replace('.', ',')} ${units[index]}`;
}

export function formatUptime(value) {
  const seconds = Math.max(0, Number(value) || 0);
  const days = Math.floor(seconds / 86400), hours = Math.floor(seconds % 86400 / 3600), minutes = Math.floor(seconds % 3600 / 60);
  if (days) return `${days} d ${hours} h`;
  if (hours) return `${hours} h ${minutes} min`;
  return `${minutes} min`;
}
