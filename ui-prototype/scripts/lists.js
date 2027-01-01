import { getJson, postForm, formatNumber, escapeHtml } from './api.js';

export async function loadLists() {
  const panel = document.querySelector('#page-filters .page-panel');
  try {
    const data = await getJson('/api/lists');
    const rows = (data.lists || []).map((list, index) => `<div class="data-row"><span class="list-state ${list.enabled ? 'enabled' : ''}"></span><div class="data-main"><b>${escapeHtml(list.name)}</b><small>${escapeHtml(list.url)}</small></div><span class="row-number">${formatNumber(list.count)} domínios</span><span class="row-status">${list.enabled ? 'Ativa' : 'Inativa'}</span><span class="row-status">${list.httpCode || '—'}</span><input class="list-enabled" type="checkbox" data-index="${index}" ${list.enabled ? 'checked' : ''} aria-label="Ativar ${escapeHtml(list.name)}"></div>`).join('');
    panel.querySelector('.list-empty')?.remove();
    panel.querySelector('.data-rows')?.remove();
    const rowsEl = document.createElement('div');
    rowsEl.className = 'data-rows';
    rowsEl.innerHTML = rows || '<div class="list-empty">Nenhuma lista configurada.</div>';
    panel.append(rowsEl);
    rowsEl.querySelectorAll('.list-enabled').forEach(toggle => toggle.addEventListener('change', async () => {
      const enabled = toggle.checked;
      toggle.disabled = true;
      try {
        await postForm('/api/lists/toggle', { idx: toggle.dataset.index, enabled: enabled ? '1' : '0' });
        await loadLists();
      } catch (error) {
        toggle.checked = !enabled;
        toggle.disabled = false;
        window.alert(error.message || 'Não foi possível atualizar a lista.');
      }
    }));
  } catch {
    panel.querySelector('.data-rows')?.remove();
  }
  try {
    const rules = await getJson('/api/rules');
    const render = entries => (entries || []).map(rule => `<span class="rule-chip">${escapeHtml(typeof rule === 'string' ? rule : rule.domain || rule.name || '')}</span>`).join('') || '<span class="rule-none">Nenhuma regra personalizada.</span>';
    document.querySelector('#custom-deny').innerHTML = render(rules.deny);
    document.querySelector('#custom-allow').innerHTML = render(rules.allow);
  } catch { /* keep honest unavailable state */ }
}
