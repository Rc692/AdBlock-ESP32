import { getJson, postForm, postFile, notify, setBusy, escapeHtml } from './api.js';

const sectionTemplates = {
  network: `<form id="network-form" class="form-grid"><label>Nome da rede Wi-Fi<input name="ssid" maxlength="32" autocomplete="off" required></label><button class="button button-secondary" id="scan-wifi" type="button">Procurar redes Wi-Fi</button><label>Nova senha Wi-Fi<input name="pass" type="password" maxlength="64" autocomplete="new-password" placeholder="Em branco mantém a senha atual"></label><label>Hostname<input name="host" maxlength="30" pattern="[A-Za-z0-9-]+" required></label><label class="check-field"><input name="useStatic" type="checkbox" value="1"> Usar endereço IPv4 estático</label><label>Endereço IP<input name="ip" inputmode="decimal" placeholder="192.168.1.53"></label><label>Gateway<input name="gw" inputmode="decimal" placeholder="192.168.1.1"></label><label>Máscara de rede<input name="sn" inputmode="decimal" placeholder="255.255.255.0"></label><div class="form-actions"><button class="button button-primary" type="submit">Salvar rede e reiniciar</button><small>A alteração de rede reinicia o ESP32 após salvar.</small></div><div id="wifi-results" class="wifi-results" aria-live="polite"></div></form><h3>Access point de recuperação</h3><form id="ap-form" class="form-grid"><label>Nome do AP<input name="apSsid" maxlength="32" required></label><label>Nova senha WPA2<input name="apPass" type="password" minlength="8" maxlength="63" autocomplete="new-password" placeholder="Em branco mantém a senha atual"></label><label class="check-field"><input name="apHidden" type="checkbox" value="1"> Ocultar rede</label><label class="check-field"><input name="recAp" type="checkbox" value="1"> Habilitar AP de recuperação</label><div class="form-actions"><button class="button button-primary" type="submit">Salvar AP</button></div></form>`,
  dns: `<form id="dns-form" class="form-grid"><label>Modo upstream<select name="upmode"><option value="0">DNS sobre HTTPS (DoH)</option><option value="1">DNS UDP</option></select></label><label>Resposta para domínio bloqueado<select name="bmode"><option value="0">Endereço nulo</option><option value="1">NXDOMAIN</option></select></label><label class="wide">URL DoH primária<input name="doh1" type="url" maxlength="159" placeholder="https://dns.google/dns-query"></label><label class="wide">URL DoH secundária<input name="doh2" type="url" maxlength="159" placeholder="https://unfiltered.adguard-dns.com/dns-query"></label><label>Upstream UDP primário<input name="up1" inputmode="decimal" maxlength="15" placeholder="1.1.1.1"></label><label>Upstream UDP secundário<input name="up2" inputmode="decimal" maxlength="15" placeholder="9.9.9.9"></label><label class="check-field"><input name="cache" type="checkbox" value="1"> Cache DNS habilitado</label><label class="check-field"><input name="ipv6" type="checkbox" value="1"> Bloquear anúncios via IPv6</label><div class="form-actions"><button class="button button-primary" type="submit">Salvar DNS</button></div></form>`,
  lists: `<div class="form-grid"><label>Atualização automática<select id="schedule-mode"><option value="0">Manual</option><option value="1">Diária</option><option value="2">Semanal</option></select></label><div class="form-actions"><button class="button button-secondary" id="save-schedule" type="button">Salvar agendamento</button><button class="button button-primary" id="start-sync" type="button">Atualizar listas agora</button></div></div><p class="settings-hint" id="sync-state" aria-live="polite">Estado da sincronização indisponível.</p>`,
  data: `<form id="retention-form" class="form-grid"><label>Retenção do histórico<select name="days"><option>1</option><option>7</option><option>14</option><option>30</option><option>60</option><option>90</option></select></label><div class="form-actions"><button class="button button-primary" type="submit">Salvar retenção</button><button class="button button-danger" id="clear-cache" type="button">Limpar cache DNS</button><button class="button button-danger" id="reset-stats" type="button">Apagar estatísticas</button></div></form><p class="settings-hint">A retenção e as estatísticas são persistidas pelo firmware.</p>`,
  system: `<form id="account-form" class="form-grid"><label>Nome de usuário<input name="user" minlength="3" maxlength="31" autocomplete="username" required></label><label>Nova senha<input name="pass" type="password" minlength="4" autocomplete="new-password" required></label><div class="form-actions"><button class="button button-primary" type="submit">Atualizar conta</button></div></form><h3>Atualização de firmware OTA</h3><form id="ota-form" class="form-grid"><label class="wide">Arquivo de firmware (.bin)<input name="firmware" type="file" accept=".bin,application/octet-stream" required></label><div class="form-actions"><button class="button button-primary" type="submit">Enviar firmware e reiniciar</button><progress id="ota-progress" max="100" value="0" hidden></progress></div><small>Para esta placa, selecione o arquivo adblock-esp32.bin do ESP32-S3 N16R8.</small></form><h3>Ações do sistema</h3><div class="button-row"><button class="button button-secondary" id="reboot-device" type="button">Reiniciar ESP32</button><button class="button button-danger" id="factory-reset" type="button">Restaurar padrão de fábrica</button></div>`
};
let settingsLoaded = false;

function setForm(form, values, mapping = {}) {
  if (!form) return;
  for (const [name, key] of Object.entries(mapping)) {
    const control = form.elements.namedItem(name);
    if (!control || values[key] === undefined) continue;
    if (control.type === 'checkbox') control.checked = Boolean(values[key]);
    else control.value = String(values[key]);
  }
}

function showError(error) {
  const message = error.code === 'TIMEOUT' ? error.message : error.status === 401 ? 'Sessão não autorizada. Entre novamente no painel do dispositivo.' : error.status === 404 || error instanceof TypeError ? 'API indisponível. Verifique origem, sessão e conexão com o ESP32.' : error.message || 'Falha ao comunicar com o dispositivo.';
  notify(message, 'error');
}

async function submitForm(form, endpoint, values, message, after) {
  const button = form.querySelector('[type="submit"]'); setBusy(button, true);
  try { await postForm(endpoint, values); notify(message, 'success'); if (after) await after(); }
  catch (error) { showError(error); }
  finally { setBusy(button, false); }
}

function valuesFrom(form) {
  return Object.fromEntries(new FormData(form).entries());
}

function checkboxValue(form, field) { return form.elements.namedItem(field).checked ? '1' : '0'; }
function validIpv4(value) { const parts = value.split('.'); return parts.length === 4 && parts.every(part => /^\d{1,3}$/.test(part) && Number(part) <= 255); }

export async function loadSettings() {
  if (settingsLoaded) return;
  Object.entries(sectionTemplates).forEach(([key, html]) => {
    const host = document.querySelector(`#settings-${key} .settings-empty`);
    if (host && !host.dataset.mounted) { host.outerHTML = `<div class="settings-controls">${html}</div>`; }
  });
  bindSettingsEvents();
  try {
    const [settings, lists, system] = await Promise.all([getJson('/api/settings'), getJson('/api/lists'), getJson('/api/status')]);
    const network = document.querySelector('#network-form');
    setForm(network, settings, { ssid: 'wifiSsid', host: 'hostname', useStatic: 'useStaticIp', ip: 'staticIp', gw: 'gateway', sn: 'subnet' });
    setForm(document.querySelector('#ap-form'), settings, { apSsid: 'apSsid', apHidden: 'apHidden', recAp: 'recoveryApEnabled' });
    setForm(document.querySelector('#dns-form'), settings, { upmode: 'upstreamMode', doh1: 'dohUrl1', doh2: 'dohUrl2', up1: 'upstream1', up2: 'upstream2', bmode: 'blockMode', cache: 'cacheEnabled', ipv6: 'blockIPv6Ads' });
    setForm(document.querySelector('#retention-form'), settings, { days: 'retentionDays' });
    setForm(document.querySelector('#account-form'), settings, { user: 'adminUser' });
    const username = settings.adminUser || 'Administrador';
    document.querySelector('.user-name').textContent = username;
    document.querySelector('.avatar').textContent = username.slice(0, 1).toUpperCase();
    document.querySelector('#schedule-mode').value = String(lists.autoUpdateMode);
    if (!system.otaSupported) {
      const ota = document.querySelector('#ota-form');
      ota.hidden = true;
      const note = document.createElement('p'); note.className = 'settings-hint'; note.textContent = 'OTA não está habilitado nesta compilação do firmware.'; ota.after(note);
    }
    document.querySelector('#prototype-note').classList.add('hidden');
    refreshSyncStatus();
    settingsLoaded = true;
    return settings;
  } catch (error) { showError(error); throw error; }
}

let bound = false;
let syncPollTimer = 0;
function bindSettingsEvents() {
  if (bound) return; bound = true;
  const network = document.querySelector('#network-form');
  document.querySelector('#scan-wifi').addEventListener('click', async event => {
    const button = event.currentTarget; setBusy(button, true, 'Procurando…');
    try {
      const result = await getJson('/api/wifi/scan');
      const select = document.createElement('select'); select.setAttribute('aria-label', 'Redes Wi-Fi encontradas');
      select.innerHTML = '<option value="">Selecione uma rede encontrada</option>' + (result.networks || []).map(item => `<option value="${escapeHtml(item.ssid)}">${escapeHtml(item.ssid)} · ${Number(item.rssi)} dBm${item.open ? ' · aberta' : ''}</option>`).join('');
      select.addEventListener('change', () => { if (select.value) network.elements.ssid.value = select.value; });
      document.querySelector('#wifi-results').replaceChildren(select);
      if (!result.networks?.length) notify('Nenhuma rede Wi-Fi encontrada.', 'info');
    } catch (error) { showError(error); }
    finally { setBusy(button, false); }
  });
  network.elements.useStatic.addEventListener('change', () => {
    ['ip', 'gw', 'sn'].forEach(name => { network.elements[name].required = network.elements.useStatic.checked; });
  });
  network.addEventListener('submit', event => {
    event.preventDefault();
    const v = valuesFrom(network); v.useStatic = checkboxValue(network, 'useStatic');
    if (v.useStatic === '1' && ![v.ip, v.gw, v.sn].every(value => value.trim())) return notify('Preencha IP, gateway e máscara para usar IP estático.', 'error');
    if (!window.confirm('Salvar rede e reiniciar o ESP32? A conexão atual pode ser interrompida.')) return;
    submitForm(network, '/api/settings/network', v, 'Configurações de rede salvas. O ESP32 vai reiniciar.');
  });
  const dns = document.querySelector('#dns-form');
  dns.addEventListener('submit', event => {
    event.preventDefault(); const v = valuesFrom(dns);
    v.cache = checkboxValue(dns, 'cache'); v.ipv6 = checkboxValue(dns, 'ipv6');
    if (v.upmode === '0' && (!v.doh1.startsWith('https://') || (v.doh2 && !v.doh2.startsWith('https://')))) return notify('As URLs DoH devem começar com https://.', 'error');
    if (v.upmode === '1' && (!validIpv4(v.up1) || !validIpv4(v.up2))) return notify('Informe endereços IPv4 válidos para os upstreams UDP.', 'error');
    submitForm(dns, '/api/settings/dns', v, 'Configurações DNS salvas.');
  });
  document.querySelector('#save-schedule').addEventListener('click', async event => {
    const button = event.currentTarget; setBusy(button, true);
    try { await postForm('/api/lists/schedule', { mode: document.querySelector('#schedule-mode').value }); notify('Agendamento de listas salvo.', 'success'); }
    catch (error) { showError(error); } finally { setBusy(button, false); }
  });
  document.querySelector('#start-sync').addEventListener('click', async event => {
    const button = event.currentTarget; setBusy(button, true, 'Iniciando…');
    try { await postForm('/api/sync/start', {}); notify('Sincronização iniciada.', 'success'); await refreshSyncStatus(); }
    catch (error) { showError(error); } finally { setBusy(button, false); }
  });
  document.querySelector('#ap-form').addEventListener('submit', event => {
    event.preventDefault(); const form = event.currentTarget; const v = valuesFrom(form);
    v.apHidden = checkboxValue(form, 'apHidden'); v.recAp = checkboxValue(form, 'recAp');
    if (v.apPass && (v.apPass.length < 8 || v.apPass.length > 63)) return notify('A senha do AP deve ter de 8 a 63 caracteres.', 'error');
    submitForm(form, '/api/settings/ap', v, 'Configurações do AP salvas; reinicie o ESP32 para aplicá-las.');
  });
  document.querySelector('#retention-form').addEventListener('submit', event => { event.preventDefault(); submitForm(event.currentTarget, '/api/settings/retention', valuesFrom(event.currentTarget), 'Retenção salva.'); });
  document.querySelector('#account-form').addEventListener('submit', event => {
    event.preventDefault(); const form = event.currentTarget; const values = valuesFrom(form);
    submitForm(form, '/api/settings/account', values, 'Conta atualizada.', () => {
      document.querySelector('.user-name').textContent = values.user;
      document.querySelector('.avatar').textContent = values.user.slice(0, 1).toUpperCase();
    });
  });
  document.querySelector('#ota-form').addEventListener('submit', async event => {
    event.preventDefault(); const form = event.currentTarget; const file = form.elements.firmware.files[0];
    if (!file || !file.name.toLowerCase().endsWith('.bin')) return notify('Selecione um arquivo .bin.', 'error');
    if (file.size < 256 * 1024 || file.size > 1536 * 1024) return notify('O firmware N16R8 deve ter entre 256 KiB e 1,5 MiB.', 'error');
    if (!window.confirm(`Enviar ${file.name} (${file.size.toLocaleString('pt-BR')} bytes) e reiniciar o ESP32?`)) return;
    const button = form.querySelector('button'); const progress = document.querySelector('#ota-progress'); progress.hidden = false; progress.removeAttribute('value'); setBusy(button, true, 'Enviando…');
    try { await postFile('/api/system/firmware', file); progress.value = 100; notify('Firmware recebido. O dispositivo vai reiniciar.', 'success'); }
    catch (error) { showError(error); } finally { setBusy(button, false); }
  });
  document.querySelector('#clear-cache').addEventListener('click', event => runAction(event.currentTarget, '/api/cache/clear', 'Limpar o cache DNS?', 'Cache DNS limpo.'));
  document.querySelector('#reset-stats').addEventListener('click', event => runAction(event.currentTarget, '/api/system/reset-stats', 'Apagar todas as estatísticas salvas?', 'Estatísticas apagadas.'));
  document.querySelector('#reboot-device').addEventListener('click', event => runAction(event.currentTarget, '/api/system/reboot', 'Reiniciar o ESP32 agora?', 'Reinicialização solicitada.'));
  document.querySelector('#factory-reset').addEventListener('click', event => runAction(event.currentTarget, '/api/system/factory-reset', 'Restaurar a configuração de fábrica? A conta e as configurações serão apagadas.', 'Restauração solicitada.'));
}

async function runAction(button, path, question, success) {
  if (!window.confirm(question)) return;
  setBusy(button, true);
  try { await postForm(path, {}); notify(success, 'success'); } catch (error) { showError(error); } finally { setBusy(button, false); }
}

export async function refreshSyncStatus() {
  const node = document.querySelector('#sync-state'); if (!node) return;
  try {
    const state = await getJson('/api/sync/status');
    node.textContent = state.running ? `Sincronizando: ${state.message || 'processando'}${state.currentListName ? ` · ${state.currentListName}` : ''}` : state.hadError ? `Última sincronização com erro: ${state.message || 'verifique as listas'}` : state.done ? `Concluída: ${state.message || 'listas atualizadas'}` : 'Nenhuma sincronização em andamento.';
    if (syncPollTimer) window.clearTimeout(syncPollTimer);
    if (state.running) syncPollTimer = window.setTimeout(refreshSyncStatus, 2500);
  } catch { node.textContent = 'Estado da sincronização indisponível.'; }
}
