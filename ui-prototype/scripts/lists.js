import { getJson, postForm, formatNumber, escapeHtml, notify, setBusy } from './api.js';

function showError(error) {
  const message = error.code === 'TIMEOUT' ? error.message : error.status === 401 ? 'Sessão não autorizada. Entre novamente no painel do dispositivo.' : error.status === 404 || error instanceof TypeError ? 'API indisponível. Verifique origem, sessão e conexão com o ESP32.' : error.message || 'Falha ao comunicar com o dispositivo.';
  notify(message, 'error');
}

function mountControls(panel) {
  if (panel.querySelector('#add-list-form')) return;
  panel.querySelector('.list-empty')?.remove();
  const controls = document.createElement('div');
  controls.className = 'list-controls';
  controls.innerHTML = `<form id="add-list-form" class="inline-form"><label>Nome<input name="name" maxlength="39" required></label><label>URL HTTPS da lista<input name="url" type="url" maxlength="191" pattern="https://.+" placeholder="https://exemplo.org/hosts.txt" required></label><button class="button button-primary" type="submit">Adicionar lista</button></form><div class="data-rows" id="blocklist-rows"></div>`;
  panel.append(controls);
  document.querySelectorAll('#page-filters .two-panels > .panel').forEach((rulePanel, index) => {
    if (rulePanel.querySelector('.rule-form')) return;
    const type = index === 0 ? 'deny' : 'allow';
    const heading = document.createElement('form');
    heading.className = 'rule-form inline-form';
    heading.innerHTML = `<input type="hidden" name="type" value="${type}"><label>Domínio<input name="domain" maxlength="253" placeholder="exemplo.com" required></label><button class="button button-secondary" type="submit">Adicionar</button>`;
    rulePanel.append(heading);
  });
  controls.querySelector('#add-list-form').addEventListener('submit', async event => {
    event.preventDefault(); const form = event.currentTarget; const button = form.querySelector('button');
    const values = Object.fromEntries(new FormData(form).entries());
    if (!values.url.startsWith('https://')) return notify('A URL da lista deve começar com https://.', 'error');
    setBusy(button, true);
    try { await postForm('/api/lists/add', values); form.reset(); notify('Lista adicionada. A sincronização incremental foi solicitada.', 'success'); await loadLists(); }
    catch (error) { showError(error); } finally { setBusy(button, false); }
  });
}

export async function loadLists() {
  const panel = document.querySelector('#page-filters .page-panel');
  mountControls(panel);
  bindRuleForms();
  const rows = panel.querySelector('#blocklist-rows');
  try {
    const data = await getJson('/api/lists');
    rows.innerHTML = (data.lists || []).map((list, index) => `<div class="data-row"><span class="list-state ${list.enabled ? 'enabled' : ''}"></span><div class="data-main"><b>${escapeHtml(list.name)}</b><small>${escapeHtml(list.url)}</small></div><span class="row-number">${formatNumber(list.count)} domínios</span><span class="row-status">HTTP ${Number(list.httpCode) || '—'}</span><label class="row-toggle"><input class="list-enabled" type="checkbox" data-index="${index}" ${list.enabled ? 'checked' : ''} aria-label="Ativar ${escapeHtml(list.name)}"> ${list.enabled ? 'Ativa' : 'Inativa'}</label><button class="text-button list-delete" type="button" data-index="${index}" aria-label="Remover ${escapeHtml(list.name)}">Remover</button></div>`).join('') || '<div class="list-empty">Nenhuma lista configurada.</div>';
    rows.querySelectorAll('.list-enabled').forEach(toggle => toggle.addEventListener('change', async () => {
      const enabled = toggle.checked; toggle.disabled = true;
      try { await postForm('/api/lists/toggle', { idx: toggle.dataset.index, enabled: enabled ? '1' : '0' }); notify(`Lista ${enabled ? 'ativada' : 'desativada'}.`, 'success'); await loadLists(); }
      catch (error) { toggle.checked = !enabled; toggle.disabled = false; showError(error); }
    }));
    rows.querySelectorAll('.list-delete').forEach(button => button.addEventListener('click', async () => {
      const list = data.lists[Number(button.dataset.index)];
      if (!window.confirm(`Remover a lista “${list.name}” e reconstruir o filtro?`)) return;
      setBusy(button, true, 'Removendo…');
      try { await postForm('/api/lists/delete', { idx: button.dataset.index }); notify('Lista removida. A reconstrução foi solicitada.', 'success'); await loadLists(); }
      catch (error) { showError(error); } finally { setBusy(button, false); }
    }));
  } catch (error) { rows.innerHTML = '<div class="list-empty">Não foi possível carregar listas do dispositivo.</div>'; showError(error); }

  try {
    const rules = await getJson('/api/rules');
    const render = (entries, type) => (entries || []).map(rule => {
      const domain = typeof rule === 'string' ? rule : rule.domain || rule.name || '';
      return `<span class="rule-chip">${escapeHtml(domain)}<button class="rule-remove" type="button" data-type="${type}" data-domain="${escapeHtml(domain)}" aria-label="Remover regra ${escapeHtml(domain)}">×</button></span>`;
    }).join('') || '<span class="rule-none">Nenhuma regra personalizada.</span>';
    document.querySelector('#custom-deny').innerHTML = render(rules.deny, 'deny');
    document.querySelector('#custom-allow').innerHTML = render(rules.allow, 'allow');
    document.querySelectorAll('.rule-remove').forEach(button => button.addEventListener('click', async () => {
      setBusy(button, true, '…');
      try { await postForm('/api/rules/remove', { type: button.dataset.type, domain: button.dataset.domain }); notify('Regra removida.', 'success'); await loadLists(); }
      catch (error) { showError(error); } finally { setBusy(button, false); }
    }));
  } catch (error) { showError(error); }
}

let rulesBound = false;
export function bindRuleForms() {
  if (rulesBound) return; rulesBound = true;
  document.querySelectorAll('.rule-form').forEach(form => form.addEventListener('submit', async event => {
    event.preventDefault(); const values = Object.fromEntries(new FormData(form).entries());
    const domain = String(values.domain || '').trim().toLowerCase();
    if (!/^(?=.{1,253}$)([a-z0-9](?:[a-z0-9-]{0,61}[a-z0-9])?)(\.([a-z0-9](?:[a-z0-9-]{0,61}[a-z0-9])?))*$/.test(domain)) return notify('Informe um domínio válido, sem protocolo ou caminho.', 'error');
    values.domain = domain; const button = form.querySelector('button'); setBusy(button, true);
    try { await postForm('/api/rules/add', values); form.reset(); notify('Regra salva.', 'success'); await loadLists(); }
    catch (error) { showError(error); } finally { setBusy(button, false); }
  }));
}
