import { getJson, postForm, notify, setBusy } from './api.js';

const nativeNames = ['Xiaomi', 'Samsung', 'Apple', 'Windows / Office', 'Smart TV LG', 'Telemetria Android', 'Huawei / Oppo'];
const categoryNames = ['Conteúdo adulto', 'Jogos de azar', 'Namoro', 'Redes sociais'];
const appNames = ['TikTok', 'Facebook', 'Instagram', 'X / Twitter', 'YouTube', 'WhatsApp', 'Discord', 'Twitch', 'Netflix', 'Reddit', 'Snapchat', 'Telegram', 'Roblox', 'Fortnite', 'Minecraft', 'Free Fire', 'League of Legends', 'Steam', 'PlayStation', 'Xbox'];

function groupMarkup(group, names, mask) {
  return names.map((name, bit) => {
    if (group === 'app' && (bit === 8 || bit === 17)) return '';
    return `<label class="check-row"><input type="checkbox" data-group="${group}" data-bit="${bit}" ${(Number(mask) & (1 << bit)) ? 'checked' : ''}><span>${name}</span></label>`;
  }).join('');
}

export async function loadParental() {
  const panel = document.querySelector('#page-parental .page-panel');
  if (!panel.querySelector('#parental-controls')) panel.innerHTML = `<div class="panel-heading"><div><h2>Filtros e horários</h2><p>Preferências fornecidas pelo firmware.</p></div><button class="button button-secondary" id="refresh-parental" type="button">Atualizar</button></div><div id="parental-controls"></div>`;
  const host = panel.querySelector('#parental-controls');
  try {
    const rules = await getJson('/api/rules');
    host.innerHTML = `<form id="parental-form" class="form-grid"><label>YouTube Restricted Mode<select name="ytMode"><option value="0">Desativado</option><option value="1">Moderado</option><option value="2">Restrito</option></select></label><label class="check-field"><input name="safeSearch" type="checkbox" value="1"> SafeSearch</label><label class="check-field"><input name="bedEnabled" type="checkbox" value="1"> Ativar horário de pausa</label><label>Início (hora)<input name="bedStart" type="number" min="0" max="23" required></label><label>Fim (hora)<input name="bedEnd" type="number" min="0" max="23" required></label><label>Fuso UTC<input name="tzOffset" type="number" min="-12" max="14" required></label><div class="form-actions"><button class="button button-primary" type="submit">Salvar controle parental</button><small id="bedtime-state">${rules.bedtimeActive ? 'Horário de pausa ativo agora.' : 'Horário de pausa inativo agora.'}</small></div></form><h3>Telemetria e rastreadores</h3><div class="toggle-grid">${groupMarkup('native', nativeNames, rules.nativeMask)}</div><h3>Categorias</h3><div class="toggle-grid">${groupMarkup('category', categoryNames, rules.categoriesMask)}</div><h3>Sites e aplicativos</h3><div class="toggle-grid">${groupMarkup('app', appNames, rules.appsMask)}</div>`;
    const form = host.querySelector('#parental-form');
    form.elements.ytMode.value = String(rules.youtubeRestrict || 0);
    form.elements.safeSearch.checked = Boolean(rules.safeSearch);
    form.elements.bedEnabled.checked = Boolean(rules.bedtimeEnabled);
    form.elements.bedStart.value = String(rules.bedtimeStart ?? 22);
    form.elements.bedEnd.value = String(rules.bedtimeEnd ?? 7);
    form.elements.tzOffset.value = String(rules.tzOffsetHours ?? -3);
    form.addEventListener('submit', async event => {
      event.preventDefault(); const values = Object.fromEntries(new FormData(form).entries());
      values.safeSearch = form.elements.safeSearch.checked ? '1' : '0'; values.bedEnabled = form.elements.bedEnabled.checked ? '1' : '0';
      const button = form.querySelector('button'); setBusy(button, true);
      try { await postForm('/api/parental', values); notify('Controles parentais salvos.', 'success'); await loadParental(); }
      catch (error) { notify(error.message || 'Falha ao salvar controles parentais.', 'error'); }
      finally { setBusy(button, false); }
    });
    host.querySelectorAll('[data-group]').forEach(input => input.addEventListener('change', async () => {
      const enabled = input.checked; input.disabled = true;
      try { await postForm('/api/filters/toggle', { group: input.dataset.group, bit: input.dataset.bit, enabled: enabled ? '1' : '0' }); notify('Filtro atualizado.', 'success'); }
      catch (error) { input.checked = !enabled; notify(error.message || 'Falha ao atualizar filtro.', 'error'); }
      finally { input.disabled = false; }
    }));
  } catch (error) {
    host.innerHTML = '<p class="settings-hint">Não foi possível carregar os controles disponíveis.</p>';
    notify(error.code === 'TIMEOUT' ? error.message : error.status === 401 ? 'Sessão não autorizada. Entre novamente no painel do dispositivo.' : error.status === 404 || error instanceof TypeError ? 'API indisponível. Verifique origem, sessão e conexão com o ESP32.' : error.message || 'Falha ao carregar as regras.', 'error');
  }
}
