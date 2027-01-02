import { escapeHtml, getJson, notify, postForm, setBusy } from './api.js';

const state = { ready: false, rules: [], editing: null, persistence: 'unavailable' };
const $ = selector => document.querySelector(selector);

function setControlsEnabled(enabled) {
  ['#rewrite-domain', '#rewrite-match', '#rewrite-type', '#rewrite-target', '#rewrite-enabled',
    '#rewrite-submit', '#rewrite-search'].forEach(selector => { $(selector).disabled = !enabled; });
  $('#rewrite-cancel').disabled = !enabled;
}

function showConnectionError(message) {
  state.ready = false;
  state.rules = [];
  state.persistence = 'unavailable';
  $('#rewrite-capacity').textContent = 'Tabela indisponível';
  $('#rewrite-persistence').textContent = message;
  $('#rewrite-persistence').className = 'rewrite-persistence is-error';
  $('#rewrites-body').innerHTML = '<tr><td colspan="6" class="rewrite-empty">' + escapeHtml(message) + '</td></tr>';
  setControlsEnabled(false);
}

function updateTargetHint() {
  const type = $('#rewrite-type').value;
  const label = $('#rewrite-target-label');
  const target = $('#rewrite-target');
  label.firstChild.textContent = type === 'CNAME' ? 'Domínio de destino' : type === 'AAAA' ? 'Endereço IPv6' : 'Endereço IPv4';
  target.placeholder = type === 'CNAME' ? 'servidor.home.arpa' : type === 'AAAA' ? 'fd00::20' : '192.168.1.20';
  target.inputMode = type === 'A' ? 'decimal' : 'text';
}

function ruleKey(rule) {
  return rule.domain + '|' + rule.match + '|' + rule.type;
}

function renderRules() {
  const search = $('#rewrite-search').value.trim().toLowerCase();
  const rules = state.rules.filter(rule => (rule.domain + ' ' + rule.target + ' ' + rule.type).toLowerCase().includes(search));
  if (!rules.length) {
    $('#rewrites-body').innerHTML = '<tr><td colspan="6" class="rewrite-empty">' +
      (state.rules.length ? 'Nenhuma regra corresponde à busca.' : 'Nenhuma regra DNS configurada.') + '</td></tr>';
    return;
  }
  $('#rewrites-body').innerHTML = rules.map(rule => {
    const key = escapeHtml(ruleKey(rule));
    const shownDomain = rule.match === 'wildcard' ? '*.' + rule.domain : rule.domain;
    return '<tr>' +
      '<td><span class="rewrite-state ' + (rule.enabled ? 'is-enabled' : 'is-disabled') + '">' + (rule.enabled ? 'Ativa' : 'Pausada') + '</span></td>' +
      '<td><code>' + escapeHtml(shownDomain) + '</code></td>' +
      '<td>' + (rule.match === 'wildcard' ? 'Wildcard recursivo' : 'Exata') + '</td>' +
      '<td><span class="rewrite-type">' + escapeHtml(rule.type) + '</span></td>' +
      '<td><code>' + escapeHtml(rule.target) + '</code></td>' +
      '<td class="rewrite-actions">' +
        '<button class="text-button" data-action="edit" data-key="' + key + '">Editar</button>' +
        '<button class="text-button" data-action="toggle" data-key="' + key + '" data-enabled="' + (rule.enabled ? '0' : '1') + '">' + (rule.enabled ? 'Desativar' : 'Ativar') + '</button>' +
        '<button class="text-button danger-text" data-action="delete" data-key="' + key + '">Excluir</button>' +
      '</td></tr>';
  }).join('');
}

export async function loadRewrites() {
  try {
    const result = await getJson('/api/rewrites');
    if (!result || result.ok !== true) throw new Error(result && result.error ? result.error : 'Resposta inválida do firmware.');
    state.rules = Array.isArray(result.rules) ? result.rules : [];
    state.ready = result.ready === true;
    state.persistence = result.persistence || 'error';
    $('#rewrite-capacity').textContent = (Number(result.used) || 0) + ' / ' + (Number(result.capacity) || 64) + ' registros DNS';
    const persistence = $('#rewrite-persistence');
    if (!state.ready) {
      persistence.textContent = result.lastError || 'Persistência indisponível';
      persistence.className = 'rewrite-persistence is-error';
      setControlsEnabled(false);
    } else {
      persistence.textContent = state.persistence === 'ok'
        ? 'LittleFS: gravação disponível'
        : 'LittleFS: erro' + (result.lastError ? ' — ' + result.lastError : '');
      persistence.className = 'rewrite-persistence ' + (state.persistence === 'ok' ? 'is-ok' : 'is-error');
      setControlsEnabled(true);
    }
    renderRules();
    return result;
  } catch (error) {
    showConnectionError(error.message || 'Não foi possível ler DNS Rewrites do firmware.');
    throw error;
  }
}

function beginEdit(rule) {
  state.editing = { domain: rule.domain, match: rule.match, type: rule.type };
  $('#rewrite-domain').value = rule.domain;
  $('#rewrite-match').value = rule.match;
  $('#rewrite-type').value = rule.type;
  $('#rewrite-target').value = rule.target;
  $('#rewrite-enabled').checked = rule.enabled;
  $('#rewrite-form-title').textContent = 'Editar regra';
  $('#rewrite-submit').textContent = 'Salvar alterações';
  $('#rewrite-cancel').classList.remove('hidden');
  updateTargetHint();
  $('#rewrite-domain').focus();
}

function cancelEdit() {
  state.editing = null;
  $('#rewrite-form').reset();
  $('#rewrite-enabled').checked = true;
  $('#rewrite-form-title').textContent = 'Adicionar regra';
  $('#rewrite-submit').textContent = 'Adicionar regra';
  $('#rewrite-cancel').classList.add('hidden');
  updateTargetHint();
}

function validDomain(raw, allowWildcard = false) {
  raw = raw.trim().replace(/\.$/, '');
  if (raw.length > 127) return false;
  if (raw.startsWith('*.')) {
    if (!allowWildcard) return false;
    raw = raw.slice(2);
  }
  if (!raw || raw.includes('*')) return false;
  const labels = raw.split('.');
  return labels.every(label => label && label.length <= 63 && !label.startsWith('-') &&
    !label.endsWith('-') && /^[a-z0-9-]+$/i.test(label));
}

function validIpv6(value) {
  if (!value.includes(':') || value.includes('.')) return false;
  const halves = value.split('::');
  if (halves.length > 2) return false;
  const groups = halves.join(':').split(':').filter(Boolean);
  if (groups.some(group => group.length > 4 || !/^[0-9a-f]+$/i.test(group))) return false;
  return halves.length === 2 ? groups.length < 8 : groups.length === 8;
}

function isValidInput(domain, type, target, match) {
  if (!validDomain(domain, match === 'wildcard')) return false;
  if (type === 'CNAME') return validDomain(target, false);
  if (type === 'A') return /^(25[0-5]|2[0-4]\d|1?\d?\d)(\.(25[0-5]|2[0-4]\d|1?\d?\d)){3}$/.test(target.trim());
  return type === 'AAAA' && validIpv6(target.trim());
}

async function submitRule(event) {
  event.preventDefault();
  if (!state.ready) { notify('Conecte o firmware para alterar regras DNS.', 'error'); return; }
  const domain = $('#rewrite-domain').value.trim();
  const match = $('#rewrite-match').value;
  const type = $('#rewrite-type').value;
  const target = $('#rewrite-target').value.trim();
  if (!isValidInput(domain, type, target, match)) {
    notify('Confira domínio, correspondência, tipo e destino.', 'error');
    return;
  }
  const values = { domain, match, type, target, enabled: $('#rewrite-enabled').checked ? 1 : 0 };
  const button = $('#rewrite-submit');
  setBusy(button, true, 'Gravando…');
  try {
    if (state.editing) {
      await postForm('/api/rewrites/edit', Object.assign({}, values, {
        oldDomain: state.editing.domain, oldMatch: state.editing.match, oldType: state.editing.type
      }));
    } else {
      await postForm('/api/rewrites/add', values);
    }
    cancelEdit();
    await loadRewrites();
    notify('Regra DNS gravada no firmware.', 'success');
  } catch (error) {
    notify(error.message || 'Falha ao gravar a regra DNS.', 'error');
  } finally {
    setBusy(button, false);
    if (!state.ready) setControlsEnabled(false);
  }
}

async function handleTableAction(event) {
  const button = event.target.closest('[data-action]');
  if (!button || !state.ready) return;
  const rule = state.rules.find(item => ruleKey(item) === button.dataset.key);
  if (!rule) return;
  const values = { domain: rule.domain, match: rule.match, type: rule.type };
  const action = button.dataset.action;
  if (action === 'edit') { beginEdit(rule); return; }
  if (action === 'delete' && !window.confirm('Excluir a regra ' + rule.domain + ' (' + rule.type + ')?')) return;
  setBusy(button, true, 'Aguarde…');
  try {
    if (action === 'toggle') await postForm('/api/rewrites/toggle', Object.assign({}, values, { enabled: button.dataset.enabled }));
    else if (action === 'delete') await postForm('/api/rewrites/delete', values);
    else return;
    await loadRewrites();
    notify(action === 'delete' ? 'Regra DNS excluída.' : 'Estado da regra atualizado.', 'success');
  } catch (error) {
    notify(error.message || 'Falha na operação DNS Rewrite.', 'error');
  } finally {
    if (button.isConnected) setBusy(button, false);
  }
}

export function initRewrites() {
  $('#rewrite-form').addEventListener('submit', submitRule);
  $('#rewrite-cancel').addEventListener('click', cancelEdit);
  $('#rewrite-type').addEventListener('change', updateTargetHint);
  $('#rewrite-search').addEventListener('input', renderRules);
  $('#rewrites-body').addEventListener('click', handleTableAction);
  $('#refresh-rewrites').addEventListener('click', async event => {
    const button = event.currentTarget;
    setBusy(button, true, 'Atualizando…');
    try { await loadRewrites(); }
    catch (error) { notify(error.message || 'Falha ao ler DNS Rewrites.', 'error'); }
    finally { setBusy(button, false); }
  });
  updateTargetHint();
}
