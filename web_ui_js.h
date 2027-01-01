#pragma once
#include <Arduino.h>

static const char WEB_UI_JS[] PROGMEM = R"ui_js(
const ICONS = {
  home:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M3 9l9-7 9 7v11a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2z"/><polyline points="9 22 9 12 15 12 15 22"/></svg>',
  parental:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M12 22s8-4 8-10V5l-8-3-8 3v7c0 6 8 10 8 10z"/><circle cx="12" cy="10" r="2.5"/><path d="M8.5 16c.8-1.8 2.1-2.5 3.5-2.5s2.7.7 3.5 2.5"/></svg>',
  privacy:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="11" width="18" height="11" rx="2" ry="2"/><path d="M7 11V7a5 5 0 0 1 10 0v4"/></svg>',
  logs:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><line x1="8" y1="6" x2="21" y2="6"/><line x1="8" y1="12" x2="21" y2="12"/><line x1="8" y1="18" x2="21" y2="18"/><line x1="3" y1="6" x2="3.01" y2="6"/><line x1="3" y1="12" x2="3.01" y2="12"/><line x1="3" y1="18" x2="3.01" y2="18"/></svg>',
  devices:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><rect x="2" y="3" width="20" height="14" rx="2" ry="2"/><line x1="8" y1="21" x2="16" y2="21"/><line x1="12" y1="17" x2="12" y2="21"/></svg>',
  settings:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="3"/><path d="M19.4 15a1.65 1.65 0 0 0 .33 1.82l.06.06a2 2 0 1 1-2.83 2.83l-.06-.06a1.65 1.65 0 0 0-1.82-.33 1.65 1.65 0 0 0-1 1.51V21a2 2 0 1 1-4 0v-.09A1.65 1.65 0 0 0 9 19.4a1.65 1.65 0 0 0-1.82.33l-.06.06a2 2 0 1 1-2.83-2.83l.06-.06a1.65 1.65 0 0 0 .33-1.82 1.65 1.65 0 0 0-1.51-1H3a2 2 0 1 1 0-4h.09A1.65 1.65 0 0 0 4.6 9a1.65 1.65 0 0 0-.33-1.82l-.06-.06a2 2 0 1 1 2.83-2.83l.06.06a1.65 1.65 0 0 0 1.82.33H9a1.65 1.65 0 0 0 1-1.51V3a2 2 0 1 1 4 0v.09a1.65 1.65 0 0 0 1 1.51 1.65 1.65 0 0 0 1.82-.33l.06-.06a2 2 0 1 1 2.83 2.83l-.06.06a1.65 1.65 0 0 0-.33 1.82V9c.26.6.85 1 1.51 1H21a2 2 0 1 1 0 4h-.09a1.65 1.65 0 0 0-1.51 1z"/></svg>'
};

const DEV_ICONS = [
  {id:0, label:'Genérico', svg:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><circle cx="12" cy="12" r="9"/><path d="M2 12h20"/></svg>'},
  {id:1, label:'Celular', svg:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><rect x="6" y="2" width="12" height="20" rx="2"/><line x1="12" y1="18" x2="12.01" y2="18"/></svg>'},
  {id:2, label:'Computador', svg:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><rect x="2" y="3" width="20" height="14" rx="2"/><line x1="8" y1="21" x2="16" y2="21"/><line x1="12" y1="17" x2="12" y2="21"/></svg>'},
  {id:3, label:'Smart TV', svg:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><rect x="2" y="5" width="20" height="14" rx="2"/><path d="M8 21h8"/></svg>'},
  {id:4, label:'Videogame', svg:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><rect x="2" y="7" width="20" height="10" rx="4"/><path d="M6 12h4M8 10v4M15 11h.01M18 13h.01"/></svg>'},
  {id:5, label:'Tablet', svg:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><rect x="4" y="2" width="16" height="20" rx="2"/><line x1="12" y1="18" x2="12.01" y2="18"/></svg>'}
];

const NAV_ITEMS = [
  {id:'dashboard', label:'Visão geral', short:'Início', icon:ICONS.home},
  {id:'parental', label:'Controle Parental', short:'Parental', icon:ICONS.parental},
  {id:'privacy', label:'Filtros e regras', short:'Filtros', icon:ICONS.privacy},
  {id:'querylog', label:'Consultas DNS', short:'Consultas', icon:ICONS.logs},
  {id:'devices', label:'Dispositivos', short:'Aparelhos', icon:ICONS.devices},
  {id:'settings', label:'Configurações', short:'Ajustes', icon:ICONS.settings}
];

const NATIVE_TRACKERS = [
  {bit:0, name:'Xiaomi (MIUI / HyperOS)', desc:'Telemetria e anúncios nativos da Xiaomi (HaGeZi)'},
  {bit:1, name:'Samsung (Galaxy & TV)', desc:'Métricas, ACR e Samsung Ads (HaGeZi)'},
  {bit:2, name:'Apple (iOS / macOS)', desc:'Métricas e rastreamento nativo Apple (HaGeZi)'},
  {bit:3, name:'Windows & Office', desc:'Diagnóstico e telemetria Microsoft (HaGeZi)'},
  {bit:4, name:'Smart TVs (LG / Roku)', desc:'Anúncios de tela inicial e ACR de TVs (HaGeZi)'},
  {bit:5, name:'Android / Google', desc:'Coleta de logs, Firebase e adservice'},
  {bit:6, name:'Huawei / Oppo / Vivo', desc:'Telemetria nativa de aparelhos Huawei/Oppo/Vivo'}
];

const CATEGORIES = [
  {bit:0, name:'Pornografia', desc:'Bloqueia conteúdo adulto, sites de acompanhantes, pornhub.com e lista completa HaGeZi NSFW.'},
  {bit:1, name:'Jogos de Azar', desc:'Bloqueia sites e apps de apostas e cassinos (Bet365, Betano, Blaze, .bet.br) + lista HaGeZi.'},
  {bit:2, name:'Namoro', desc:'Bloqueia todos os sites e apps de namoro (Tinder, Bumble, Badoo, Happn, Grindr, etc.).'},
  {bit:3, name:'Redes Sociais', desc:'Bloqueia as principais redes sociais (Facebook, Instagram, TikTok, X, Reddit, Kwai).'}
];

const APPS_GAMES = [
  {bit:0, name:'TikTok', cat:'social', tag:'Rede'}, {bit:1, name:'Facebook', cat:'social', tag:'Rede'},
  {bit:2, name:'Instagram', cat:'social', tag:'Rede'}, {bit:3, name:'Twitter / X', cat:'social', tag:'Rede'},
  {bit:4, name:'YouTube', cat:'social', tag:'Vídeo'}, {bit:5, name:'WhatsApp', cat:'social', tag:'App'},
  {bit:6, name:'Discord', cat:'social', tag:'App'}, {bit:7, name:'Twitch', cat:'social', tag:'Vídeo'},
  {bit:9, name:'Reddit', cat:'social', tag:'Site'},
  {bit:10, name:'Snapchat', cat:'social', tag:'App'}, {bit:11, name:'Telegram', cat:'social', tag:'App'},
  {bit:12, name:'Roblox', cat:'game', tag:'Jogo'}, {bit:13, name:'Fortnite (Epic)', cat:'game', tag:'Jogo'},
  {bit:14, name:'Minecraft', cat:'game', tag:'Jogo'}, {bit:15, name:'Free Fire', cat:'game', tag:'Jogo'},
  {bit:16, name:'League of Legends', cat:'game', tag:'Jogo'},
  {bit:18, name:'PlayStation Network', cat:'game', tag:'Jogo'}, {bit:19, name:'Xbox Live', cat:'game', tag:'Jogo'}
];

const FALLBACK_CATALOG = [
  {name:'AdGuard DNS filter', description:'Lista principal oficial do AdGuard Home contra anúncios e rastreadores.', downloadUrl:'https://adguardteam.github.io/HostlistsRegistry/assets/filter_1.txt', cat:'general'},
  {name:'AdAway Default Blocklist', description:'Lista leve focada em anúncios mobile e web.', downloadUrl:'https://adguardteam.github.io/HostlistsRegistry/assets/filter_2.txt', cat:'general'},
  {name:'OISD Blocklist Small', description:'Lista otimizada e sem falsos positivos para dispositivos leves.', downloadUrl:'https://adguardteam.github.io/HostlistsRegistry/assets/filter_5.txt', cat:'general'},
  {name:"HaGeZi's Normal Blocklist", description:'Bloqueio equilibrado de anúncios, trackers e telemetria.', downloadUrl:'https://adguardteam.github.io/HostlistsRegistry/assets/filter_34.txt', cat:'general'},
  {name:"Steven Black's List", description:'Lista unificada clássica de adware e malware.', downloadUrl:'https://adguardteam.github.io/HostlistsRegistry/assets/filter_33.txt', cat:'general'},
  {name:'1Hosts (Lite)', description:'Lista enxuta e rápida contra anúncios e trackers.', downloadUrl:'https://adguardteam.github.io/HostlistsRegistry/assets/filter_24.txt', cat:'general'},
  {name:'AdGuard DNS Popup Hosts', description:'Bloqueia domínios de popups invasivos.', downloadUrl:'https://adguardteam.github.io/HostlistsRegistry/assets/filter_59.txt', cat:'general'},
  {name:'Malicious URL Blocklist (URLHaus)', description:'Bloqueio atualizado de malware e sites maliciosos.', downloadUrl:'https://adguardteam.github.io/HostlistsRegistry/assets/filter_11.txt', cat:'security'},
  {name:'Phishing Army', description:'Proteção contra sites de phishing e golpes.', downloadUrl:'https://adguardteam.github.io/HostlistsRegistry/assets/filter_18.txt', cat:'security'},
  {name:'HaGeZi Threat Intelligence Feeds', description:'Proteção avançada contra golpes, phishing e malware.', downloadUrl:'https://adguardteam.github.io/HostlistsRegistry/assets/filter_44.txt', cat:'security'}
];

let gState = {
  ip:'', hostname:'adblock-esp32',
  otaSupported:false,
  dashData:null, chartMode:'24h',
  queryLog:[], blockedLog:[], logView:'all',
  rulesData:null, appFilter:'all',
  currentTab:'dashboard', cfgSub:'dns',
  syncTimer:null, dashTimer:null,
  modalDevIp:'', modalDevIcon:0, confirmCb:null,
  catalogCache:null, listUrls:new Set(), wasSyncing:false, dohDiagnosticsReturnFocus:null
};

function $(id){ return document.getElementById(id); }
function toast(msg){
  const t=$('toast'); t.textContent=msg; t.classList.add('show');
  clearTimeout(t._tm); t._tm=setTimeout(()=>t.classList.remove('show'),3400);
}
function esc(s){
  return String(s||'').replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
}
function fmtNum(n){ return Number(n||0).toLocaleString('pt-BR'); }
function fmtBytes(b){
  if(b<1024) return b+' B';
  if(b<1048576) return (b/1024).toFixed(1)+' KB';
  return (b/1048576).toFixed(2)+' MB';
}
function fmtUptime(s){
  const d=Math.floor(s/86400), h=Math.floor((s%86400)/3600), m=Math.floor((s%3600)/60);
  if(d>0) return `${d}d ${h}h ${m}m`;
  if(h>0) return `${h}h ${m}m`;
  return `${m}m ${s%60}s`;
}
function toggleStaticFields(chkId, boxId){ $(boxId).classList.toggle('hidden', !$(chkId).checked); }
function toggleUpstreamModeUi(){ $('doh-box').classList.toggle('hidden', $('set-upmode').value !== '0'); }
function showFloatSync(){}
function dismissFloatSync(){}

function copyDnsIp(){
  const ip = gState.ip || '192.168.1.53';
  if(navigator.clipboard && navigator.clipboard.writeText){
    navigator.clipboard.writeText(ip).then(()=>toast('IP DNS copiado: '+ip)).catch(()=>fallbackCopy(ip));
  } else fallbackCopy(ip);
}
function fallbackCopy(txt){
  const ta=document.createElement('textarea'); ta.value=txt; document.body.appendChild(ta);
  ta.select(); document.execCommand('copy'); document.body.removeChild(ta);
  toast('IP DNS copiado: '+txt);
}

// Always include CSRF custom header on all API requests
async function api(url, opts={}){
  const headers = Object.assign({'X-Requested-With':'AdBlock-ESP32'}, opts.headers || {});
  const res = await fetch(url, Object.assign({}, opts, {headers}));
  const txt = await res.text();
  let data = {};
  try{ data = JSON.parse(txt); }catch(e){ data = {ok:false, error:txt}; }
  if(res.status === 401){ showLogin(); throw new Error('unauthorized'); }
  return data;
}

function waitForFirmwareRestart(status, button, progress){
  if(progress._restartMonitor) return;
  progress._restartMonitor = true;
  const startedAt = Date.now();
  const rebootPanel = $('ota-reboot-panel');
  const rebootTitle = $('ota-reboot-title');
  const rebootDetail = $('ota-reboot-detail');
  const countdown = $('ota-reboot-countdown');
  let sawDisconnect = false;
  const updateCountdown = ()=>{
    const remaining = Math.max(0, 60 - Math.floor((Date.now() - startedAt) / 1000));
    countdown.textContent = `${remaining} s`;
    return remaining;
  };
  status.classList.add('hidden');
  progress.classList.add('hidden');
  rebootPanel.classList.remove('hidden');
  rebootTitle.textContent = 'Validando firmware e reiniciando';
  rebootDetail.textContent = 'A carga chegou a 100%. Não desligue a placa enquanto a verificação termina.';
  updateCountdown();
  const countdownTimer = setInterval(updateCountdown, 1000);
  progress._stopRestartMonitor = ()=>{
    clearInterval(countdownTimer);
    rebootPanel.classList.add('hidden');
  };

  async function checkDevice(){
    if(Date.now() - startedAt >= 60000){
      clearInterval(countdownTimer);
      rebootTitle.textContent = 'A placa ainda não respondeu';
      rebootDetail.textContent = 'O tempo de espera terminou. Confira o Wi-Fi e abra o painel novamente.';
      countdown.textContent = '60 s';
      button.disabled = false;
      button.textContent = 'Enviar e Atualizar';
      return;
    }
    let abortTimer = 0;
    try{
      const controller = new AbortController();
      abortTimer = setTimeout(()=>controller.abort(), 1500);
      const response = await fetch('/api/status',{cache:'no-store',signal:controller.signal});
      clearTimeout(abortTimer);
      if(!response.ok) throw new Error('disconnected');
      const device = await response.json();
      if(sawDisconnect || Date.now() - startedAt >= 8000){
        clearInterval(countdownTimer);
        const version = device.firmwareVersion ? ` v${device.firmwareVersion}` : '';
        rebootPanel.classList.add('hidden');
        status.classList.remove('hidden');
        status.textContent = `Placa online novamente. Firmware${version} ativo.`;
        button.disabled = false;
        button.textContent = 'Enviar e Atualizar';
        if(device.firmwareVersion && $('footer-version')) $('footer-version').textContent = 'v' + device.firmwareVersion;
        return;
      }
    }catch(e){
      if(abortTimer) clearTimeout(abortTimer);
      sawDisconnect = true;
    }
    setTimeout(checkDevice, 2000);
  }
  setTimeout(checkDevice, 2000);
}

async function uploadFirmware(){
  const file = $('ota-file').files[0];
  if(!file){
    $('ota-status').textContent = 'Escolha primeiro o arquivo .bin do firmware N16R8.';
    return;
  }
  if(!file.name.toLowerCase().endsWith('.bin') || file.size === 0 || file.size > 1.5 * 1024 * 1024){
    $('ota-status').textContent = 'Arquivo inválido. Selecione um .bin N16R8 de até 1,5 MB.';
    return;
  }

  const button = $('ota-upload-btn');
  const progress = $('ota-progress');
  const status = $('ota-status');
  button.disabled = true;
  progress.value = 0;
  progress.classList.remove('hidden');
  status.textContent = 'Enviando firmware; não desligue a placa.';

  const request = new XMLHttpRequest();
  request.open('POST', '/api/system/firmware');
  request.withCredentials = true;
  request.setRequestHeader('X-Requested-With', 'AdBlock-ESP32');
  request.setRequestHeader('X-OTA-Size', String(file.size));

  request.upload.onprogress = (event)=>{
    if(event.lengthComputable){
      progress.value = Math.round((event.loaded / event.total) * 100);
      if(progress.value >= 100){
        progress.value = 100;
        status.textContent = 'Envio concluído; validando a Flash e reiniciando...';
        button.textContent = 'Validando firmware...';
        if(!progress._restartMonitor) waitForFirmwareRestart(status, button, progress);
      }else{
        status.textContent = `Enviando firmware: ${progress.value}%`;
      }
    }
  };
  request.onload = ()=>{
    if(progress.value >= 100 && !progress._restartMonitor){
      waitForFirmwareRestart(status, button, progress);
    }
    let result = {};
    try{ result = JSON.parse(request.responseText); }catch(e){}
    if(request.status === 401){
      showLogin();
      return;
    }
    if(request.status >= 200 && request.status < 300 && result.ok){
      status.textContent = 'Firmware validado. Reiniciando o ESP32; não desligue a placa.';
      button.textContent = 'Reiniciando...';
      toast('Firmware validado. O ESP32 está reiniciando.');
      waitForFirmwareRestart(status, button, progress);
    } else {
      if(progress._stopRestartMonitor) progress._stopRestartMonitor();
      progress._restartMonitor = false;
      progress.classList.remove('hidden');
      status.classList.remove('hidden');
      status.textContent = result.error || 'Falha ao atualizar. O firmware atual foi mantido.';
      button.disabled = false;
      button.textContent = 'Enviar e Atualizar';
    }
  };
  request.onerror = ()=>{
    if(progress.value >= 100){
      status.textContent = 'Envio concluído. Validando a Flash e aguardando reinicialização.';
      button.textContent = 'Aguardando reinício...';
      if(!progress._restartMonitor) waitForFirmwareRestart(status, button, progress);
    }else{
      status.textContent = 'Conexão interrompida antes do envio terminar. O firmware atual pode ter sido mantido.';
      button.disabled = false;
      button.textContent = 'Enviar e Atualizar';
    }
  };
  request.onabort = ()=>{
    status.textContent = 'Envio cancelado pelo navegador. O firmware atual foi mantido.';
    button.disabled = false;
  };
  const body = new FormData();
  body.append('firmware', file, file.name);
  request.send(body);
}

// ==================== INIT NAV & SELECTS ====================
function initChrome(){
  $('sb-nav').innerHTML = NAV_ITEMS.map(n=>`${n.id==='parental'?'<div class="sb-divider" aria-hidden="true"></div>':''}<button class="sb-item" data-tab="${n.id}" onclick="switchTab('${n.id}')">${n.icon}<span>${n.label}</span></button>`).join('');
  $('bn-nav').innerHTML = NAV_ITEMS.map(n=>`<button class="bn-item" data-tab="${n.id}" onclick="switchTab('${n.id}')">${n.icon}<span>${n.short}</span></button>`).join('');
  let hOpts = '';
  for(let h=0;h<24;h++) hOpts += `<option value="${h}">${String(h).padStart(2,'0')}:00</option>`;
  $('par-bed-start').innerHTML = hOpts;
  $('par-bed-end').innerHTML = hOpts;
}

// ==================== BOOT / ROUTING ====================
async function boot(){
  initChrome();
  try{
    const st = await api('/api/status');
    $('footer-version').textContent = 'v' + (st.firmwareVersion || '—');
    gState.ip = st.ip || '';
    gState.hostname = st.hostname || 'adblock-esp32';
    gState.otaSupported = !!st.otaSupported;
    $('ota-card').classList.toggle('hidden', !gState.otaSupported || gState.cfgSub !== 'sys');
    $('sb-ota-link').classList.toggle('hidden', !gState.otaSupported);
    if(!st.accountCreated){ showSetup(1); }
    else if(!st.wifiConfigured){ if(!st.authenticated) showLogin(); else showSetup(2); }
    else if(!st.authenticated){ showLogin(); }
    else { showApp(); }
  }catch(e){
    if(e.message !== 'unauthorized') toast('Erro ao conectar ao AdBlock-ESP32');
  }
}

function showSetup(step){
  $('view-setup').classList.remove('hidden'); $('view-login').classList.add('hidden'); $('view-app').classList.add('hidden');
  setSetupStep(step);
}
function setSetupStep(step){
  [1,2,3].forEach(i=>{
    $('setup-step-'+i).classList.toggle('hidden', i!==step);
    const p=$('stp-'+i); p.classList.remove('active','done');
    if(i<step) p.classList.add('done'); else if(i===step) p.classList.add('active');
  });
  if(step===2) scanWifi('setup-wifi-list','sw-ssid');
}
function showLogin(){
  if(gState.dashTimer){ clearInterval(gState.dashTimer); gState.dashTimer=null; }
  if(gState.syncTimer){ clearTimeout(gState.syncTimer); gState.syncTimer=null; }
  $('view-setup').classList.add('hidden'); $('view-login').classList.remove('hidden'); $('view-app').classList.add('hidden');
  $('lg-user').focus();
}
function showApp(){
  $('view-setup').classList.add('hidden'); $('view-login').classList.add('hidden'); $('view-app').classList.remove('hidden');
  switchTab('dashboard');
  pollSyncStatus();
  if(!gState.dashTimer) gState.dashTimer = setInterval(()=>{
    if(gState.wasSyncing) return;
    if(gState.currentTab==='dashboard' || gState.currentTab==='devices') loadDashboard();
    else if(gState.currentTab==='querylog') loadQueryLog();
  }, 10000);
}

// ==================== SETUP WIZARD & AUTH ====================
async function submitSetupAccount(){
  const u=$('su-user').value.trim(), p=$('su-pass').value, p2=$('su-pass2').value;
  const err=$('su-err'); err.classList.add('hidden');
  if(u.length<3){ err.textContent='Usuário precisa ter pelo menos 3 caracteres.'; err.classList.remove('hidden'); return; }
  if(p.length<4){ err.textContent='Senha precisa ter pelo menos 4 caracteres.'; err.classList.remove('hidden'); return; }
  if(p!==p2){ err.textContent='As senhas não coincidem.'; err.classList.remove('hidden'); return; }
  const r = await api('/api/setup/account',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:`user=${encodeURIComponent(u)}&pass=${encodeURIComponent(p)}`});
  if(r.ok) setSetupStep(2);
  else { err.textContent=r.error||'Erro ao criar conta'; err.classList.remove('hidden'); }
}

async function scanWifi(listId, inputId){
  const box=$(listId); box.classList.remove('hidden');
  box.innerHTML='<div style="padding:18px;text-align:center;color:var(--muted);font-size:13px">Escaneando redes Wi-Fi 2.4 GHz...</div>';
  try{
    const r = await api('/api/wifi/scan');
    if(!r.networks || !r.networks.length){ box.innerHTML='<div style="padding:18px;text-align:center;color:var(--muted);font-size:13px">Nenhuma rede encontrada.</div>'; return; }
    box.innerHTML = '';
    r.networks.forEach(n=>{
      const q = n.rssi>-55?4:n.rssi>-68?3:n.rssi>-78?2:1;
      const bars = [1,2,3,4].map(i=>`<span class="${i<=q?'on':''}" style="height:${i*3+2}px"></span>`).join('');
      const div = document.createElement('div');
      div.className = 'wifi-item';
      div.innerHTML = `<span>${esc(n.ssid)}</span><span class="wifi-meta">${n.open?'Aberta':'Protegida'} <span class="sig-bars">${bars}</span></span>`;
      div.onclick = ()=>{
        box.querySelectorAll('.wifi-item').forEach(x=>x.classList.remove('selected'));
        div.classList.add('selected');
        $(inputId).value = n.ssid;
      };
      box.appendChild(div);
    });
  }catch(e){ box.innerHTML='<div style="padding:18px;text-align:center;color:var(--danger);font-size:13px">Erro ao escanear</div>'; }
}

async function submitSetupWifi(){
  const ssid=$('sw-ssid').value.trim(), pass=$('sw-pass').value;
  const err=$('sw-err'); err.classList.add('hidden');
  if(!ssid){ err.textContent='Informe o nome da rede Wi-Fi (SSID).'; err.classList.remove('hidden'); return; }
  const btn=$('btn-connect-wifi'); btn.disabled=true; btn.textContent='Conectando ao roteador...';
  const params = new URLSearchParams({
    ssid, pass, useStatic:$('sw-static').checked?'1':'0',
    ip:$('sw-ip').value.trim(), gw:$('sw-gw').value.trim(), sn:$('sw-sn').value.trim()
  });
  try{
    const r = await api('/api/setup/wifi',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:params.toString()});
    if(r.ok && r.ip){
      $('done-ip').textContent = r.ip;
      $('done-mdns').textContent = 'http://'+(r.hostname||'adblock-esp32')+'.local';
      setSetupStep(3);
    } else {
      err.textContent = r.error || 'Não foi possível conectar. Verifique a senha e se a rede é 2.4 GHz.';
      err.classList.remove('hidden');
    }
  }catch(e){ err.textContent='Falha na comunicação com o ESP32.'; err.classList.remove('hidden'); }
  btn.disabled=false; btn.textContent='Conectar ao Wi-Fi';
}

async function finishSetup(){
  await api('/api/setup/finish',{method:'POST'});
  const ip = $('done-ip').textContent;
  toast('AdBlock-ESP32 ativado! Redirecionando...');
  setTimeout(()=>{ window.location.href = 'http://'+ip+'/'; }, 2500);
}

async function submitLogin(){
  const u=$('lg-user').value.trim(), p=$('lg-pass').value;
  const err=$('lg-err'); err.classList.add('hidden');
  const r = await api('/api/login',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:`user=${encodeURIComponent(u)}&pass=${encodeURIComponent(p)}`});
  if(r.ok) boot();
  else { err.textContent=r.error||'Usuário ou senha incorretos'; err.classList.remove('hidden'); }
}
async function logout(){ await api('/api/logout',{method:'POST'}); showLogin(); }

function openAboutModal(){
  const modal=$('modal-about');
  if(!modal) return;
  modal.classList.remove('hidden');
  const close=modal.querySelector('button');
  if(close) close.focus();
}
function closeAboutModal(){
  const modal=$('modal-about');
  if(modal) modal.classList.add('hidden');
  const account=$('topbar-account');
  if(account) account.focus();
}
function toggleAccountMenu(){
  const menu=$('account-menu'), button=$('topbar-account');
  if(!menu||!button) return;
  const open=menu.classList.contains('hidden');
  menu.classList.toggle('hidden',!open);
  button.setAttribute('aria-expanded',String(open));
}
function closeAccountMenu(restoreFocus=false){
  const menu=$('account-menu'), button=$('topbar-account');
  if(!menu||!button) return;
  menu.classList.add('hidden');
  button.setAttribute('aria-expanded','false');
  if(restoreFocus) button.focus();
}
document.addEventListener('click',event=>{
  const wrap=$('account-menu-wrap');
  if(wrap&&!wrap.contains(event.target)) closeAccountMenu();
});
document.addEventListener('keydown',event=>{
  const menu=$('account-menu');
  if(event.key==='Escape'&&menu&&!menu.classList.contains('hidden')) closeAccountMenu(true);
  const about=$('modal-about');
  if(event.key==='Escape'&&about&&!about.classList.contains('hidden')) closeAboutModal();
});

// ==================== NAVIGATION ====================
function switchTab(tab){
  gState.currentTab = tab;
  document.querySelectorAll('[data-tab]').forEach(el=>el.classList.toggle('active', el.dataset.tab===tab));
  ['dashboard','parental','privacy','querylog','devices','settings'].forEach(id=>{
    $('tab-'+id).classList.toggle('hidden', id!==tab);
  });
  if(tab==='dashboard' || tab==='devices') loadDashboard();
  if(tab==='parental') loadRules();
  if(tab==='privacy'){ loadLists(); loadRules(); }
  if(tab==='querylog') loadQueryLog();
  if(tab==='settings'){ loadSettings(); updateGuideIps(); }
  window.scrollTo({top:0,behavior:'smooth'});
}

function setCfgSub(sub){
  gState.cfgSub = sub;
  $('ota-card').classList.toggle('hidden', !gState.otaSupported || sub !== 'sys');
  ['dns','net','data','sys','guide'].forEach(s=>{
    $('cs-'+s).classList.toggle('active', s===sub);
    $('cfg-'+s).classList.toggle('hidden', s!==sub);
  });
  if(sub==='guide') updateGuideIps();
}

// ==================== DASHBOARD & DEVICES ====================
function renderIpv6Diagnostics(d, uptimeSec){
  if(!d){
    $('ipv6-diag-socket').textContent = 'Diagnóstico indisponível';
    $('ipv6-diag-wifi').textContent = '—';
    $('ipv6-diag-prefix').textContent = '—';
    $('ipv6-diag-previous').textContent = '—';
    $('ipv6-diag-change').textContent = '—';
    $('ipv6-diag-queries').textContent = '—';
    $('ipv6-diag-last-query').textContent = '—';
    $('ipv6-diag-post-change-query').textContent = '—';
    $('ipv6-diag-rejects').textContent = '—';
    $('ipv6-diag-addresses').textContent = 'Endereços globais: —';
    $('ipv6-diag-events').textContent = 'Eventos recentes: —';
    $('ipv6-diag-recent-queries').textContent = 'Consultas recentes: —';
    $('ipv6-diag-recent-rejects').textContent = 'Rejeições recentes: —';
    return;
  }
  const diag = d;
  const socketText = diag.socketState === 'bind_ok' ? 'Serviço ativo; bind UDP aceito'
    : diag.socketState === 'bind_failed' ? 'Serviço ativo; bind UDP falhou'
    : 'Não iniciado';
  $('ipv6-diag-socket').textContent = socketText;
  $('ipv6-diag-wifi').textContent = diag.wifiConnected ? 'Conectado' : 'Desconectado';
  $('ipv6-diag-prefix').textContent = diag.currentPrefix || 'Sem prefixo global observado';
  $('ipv6-diag-previous').textContent = diag.previousPrefix || '—';
  if(Number(diag.lastChangeEpoch) > 0){
    $('ipv6-diag-change').textContent = new Date(Number(diag.lastChangeEpoch)*1000).toLocaleString();
  } else if(Number(diag.lastChangeUptimeMs) > 0){
    $('ipv6-diag-change').textContent = `Há ${fmtUptime(Math.floor(Math.max(0, uptimeSec*1000-Number(diag.lastChangeUptimeMs))/1000))} (horário ainda não sincronizado)`;
  } else {
    $('ipv6-diag-change').textContent = 'Nenhuma mudança registrada';
  }
  $('ipv6-diag-queries').textContent = `${fmtNum(diag.dnsIPv6Queries||0)} recebidas · ${fmtNum(diag.dnsIPv6Accepted||0)} aceitas · ${fmtNum(diag.dnsIPv6Bypassed||0)} ignoraram validação no portal cativo`;
  $('ipv6-diag-post-change-query').textContent = diag.queryAfterPrefixChange === 'received' ? 'Consulta recebida'
    : diag.queryAfterPrefixChange === 'none_observed' ? 'Nenhuma observada após a mudança'
    : 'Nenhuma mudança de prefixo observada';
  if(diag.queryState === 'none_observed'){
    $('ipv6-diag-last-query').textContent = 'Nenhuma consulta observada';
  } else {
    const age = Math.max(0, Math.floor((uptimeSec*1000-Number(diag.lastDnsQueryUptimeMs||0))/1000));
    $('ipv6-diag-last-query').textContent = `${diag.lastDnsSourceMasked||'Origem mascarada'} · há ${fmtUptime(age)} · ${diag.lastDnsValidation||'sem resultado'}`;
  }
  $('ipv6-diag-rejects').textContent = fmtNum(diag.dnsIPv6Rejected||0);
  const addresses = diag.addresses || [];
  $('ipv6-diag-addresses').textContent = addresses.length
    ? 'Endereços globais: ' + addresses.map(a => `${a.address} (${a.state==='preferred'?'preferido':'presente, não preferido'})`).join(' · ')
    : 'Endereços globais: nenhum observado';
  const eventNames = {
    prefix_changed:'prefixo IPv6 mudou', address_appeared:'endereço IPv6 apareceu',
    address_disappeared:'endereço IPv6 desapareceu', address_state_changed:'estado do endereço mudou',
    wifi_connected:'Wi-Fi conectou', wifi_disconnected:'Wi-Fi desconectou',
    got_ip6_notification:'notificação de endereço IPv6 recebida'
  };
  const events = diag.recentChanges || [];
  $('ipv6-diag-events').textContent = events.length
    ? 'Eventos recentes: ' + events.map(e => {
        const when = Number(e.epoch)>0 ? new Date(Number(e.epoch)*1000).toLocaleTimeString() : `uptime ${fmtUptime(Math.floor(Number(e.uptimeMs||0)/1000))}`;
        return `${when}: ${eventNames[e.type]||e.type}${e.address?' ('+e.address+')':''}`;
      }).join(' · ')
    : 'Eventos recentes: nenhum';
  const rejects = diag.recentRejects || [];
  $('ipv6-diag-recent-rejects').textContent = rejects.length
    ? 'Rejeições recentes: ' + rejects.map(r => `${r.sourceMasked} (${r.result})`).join(' · ')
    : 'Rejeições recentes: nenhuma';
  const queries = diag.recentQueries || [];
  $('ipv6-diag-recent-queries').textContent = queries.length
    ? 'Consultas recentes (origens mascaradas): ' + queries.map(q => `${q.sourceMasked} (${q.result})`).join(' · ')
    : 'Consultas recentes: nenhuma observada';
}

async function loadDashboard(){
  try{
    const d = await api('/api/dashboard');
    gState.dashData = d;
    gState.ip = d.ip; gState.hostname = d.hostname;
    $('sb-ip').textContent = d.ip;
    $('mb-ip').textContent = d.ip;
    $('prot-select').value = d.protectionMode || 'on';
    $('top-ssid').textContent = d.ssid || 'Wi-Fi conectado';
    $('top-uptime').textContent = fmtUptime(d.uptimeSec||0);
    $('mb-ssid').textContent = `Wi-Fi: ${d.ssid || 'conectado'}`;
    $('mb-uptime').textContent = `Uptime: ${fmtUptime(d.uptimeSec||0)}`;
    $('top-network-dot').classList.remove('offline');
    $('system-online').classList.remove('offline');
    $('system-online-label').textContent = 'Sistema Online';

    const isDoh = (d.upstreamMode === 0);
    $('sb-doh-badge').textContent = isDoh ? 'DoH Privado' : 'DNS UDP';
    $('sb-doh-badge').className = 'badge ' + (isDoh ? 'b-ok' : 'b-warn');

    const hc = $('hero-card');
    hc.classList.remove('paused','off');
    if(!d.protectionActive){
      if(d.protectionMode === 'off'){
        hc.classList.add('off');
        $('hero-title').textContent = 'AdBlock-ESP32';
        $('hero-sub').textContent = 'Filtro desativado. O DNS continua funcionando sem bloquear anúncios.';
      } else {
        hc.classList.add('paused');
        const mins = Math.max(1, Math.ceil((d.pauseRemainingSec||0)/60));
        $('hero-title').textContent = 'AdBlock-ESP32';
        $('hero-sub').textContent = `Filtro pausado por ${mins} min. A proteção volta automaticamente.`;
      }
    } else {
      $('hero-title').textContent = 'AdBlock-ESP32';
      $('hero-sub').textContent = 'Proteção ativa contra anúncios e ameaças na sua rede.';
    }

    let pills = `<span class="badge ${isDoh?'b-ok':'b-warn'}">${isDoh?'DoH Criptografado':'Modo DNS UDP'}</span>`;
    if(d.youtubeRestrict===2) pills += `<span class="badge b-green">YouTube Restrito: Estrito</span>`;
    else if(d.youtubeRestrict===1) pills += `<span class="badge b-green">YouTube Restrito: Moderado</span>`;
    if(d.safeSearch) pills += `<span class="badge b-green">SafeSearch Ativo</span>`;
    if(d.bedtimeActive) pills += `<span class="badge b-purple">Horário de Pausa Ativo</span>`;
    $('hero-pills').innerHTML = pills;

    $('k-total').textContent = fmtNum(d.totalQueries);
    $('k-ret').textContent = `Retenção: ${d.retentionDays||30} dias`;
    $('k-blocked').textContent = fmtNum(d.blockedQueries);
    $('k-pct').textContent = Number(d.blockedPct||0).toFixed(1)+'%';
    const blockedPct = Math.max(0,Math.min(100,Number(d.blockedPct)||0));
    $('rate-ring').style.setProperty('--rate', blockedPct+'%');
    setGaugeProgress('rate-ring', blockedPct);
    $('k-lat').textContent = Number(d.avgLatencyMs||0).toFixed(1)+' ms';
    $('k-cache').textContent = Number(d.cacheHitPct||0).toFixed(1)+'%';
    $('k-cache-usage').textContent = `RAM: ${fmtNum(d.cacheUsed||0)} / ${fmtNum(d.cacheMax||0)} entradas`;
    $('k-hashes').textContent = fmtNum(d.totalHashes);

    const latencyPaths = d.latencyPaths || {};
    [['filter','lat-filter'],['cache','lat-cache'],['doh','lat-doh'],['udp','lat-udp']].forEach(([key,id])=>{
      const m = latencyPaths[key] || {count:0,avgMs:0};
      $(id).textContent = m.count ? Number(m.avgMs||0).toFixed(1)+' ms' : '—';
      $(id+'-count').textContent = `${fmtNum(m.count||0)} ${m.count===1?'consulta':'consultas'}`;
    });
    const dp = d.dohProviders || {};
    const dohErrorText = code => ({'-1':'conexão TLS','-2':'envio','-3':'timeout da resposta','-4':'status HTTP','-5':'timeout dos cabeçalhos','-6':'leitura do corpo','-7':'corpo incompleto','-8':'resposta sem tamanho','-9':'resposta maior que o buffer'}[String(code)] || `código ${code}`);
    const fmtProvider = (name, p) => {
      const recentAttempts = Number(p?.recentAttempts||0), recentFailures = Number(p?.recentFailures||0);
      const recentSuccesses = Math.max(0, recentAttempts-recentFailures);
      return `${name}: últimas ${recentAttempts} tentativas, ${recentSuccesses} ok, ${recentFailures} falhas${recentFailures?`, último erro: ${dohErrorText(p.lastError)}`:''}`;
    };
    $('doh-provider-diagnostics').textContent = `${fmtProvider('Primário',dp.primary)} · ${fmtProvider('Backup',dp.backup)} · fallback UDP: ${d.dohUdpFallbacks||0}`;
    const primaryRate = dp.primary?.recentAttempts ? (dp.primary.recentFailures / dp.primary.recentAttempts) : 0;
    const backupRate = dp.backup?.recentAttempts ? (dp.backup.recentFailures / dp.backup.recentAttempts) : 0;
    const primaryIssue = (dp.primary?.recentAttempts||0) >= 20 && primaryRate >= 0.05;
    const backupIssue = (dp.backup?.recentAttempts||0) >= 3 && backupRate >= 0.5;
    const dohHealth = $('doh-health-card');
    const dohHealthTitle = $('doh-health-title');
    const dohCard = $('doh-health-card');
    const dohStatusLabel = $('doh-status-label');
    const dohStatusDescription = $('doh-status-description');
    const rawDohHost = String(d.dohUrl1||'').replace(/^https?:\/\//i,'').split('/')[0].toLowerCase();
    let providerName = rawDohHost || 'DoH personalizado';
    if(rawDohHost.includes('google')) providerName = 'Google DNS';
    else if(rawDohHost.includes('cloudflare')) providerName = 'Cloudflare DNS';
    else if(rawDohHost.includes('adguard')) providerName = 'AdGuard DNS';
    else if(rawDohHost.includes('quad9')) providerName = 'Quad9 DNS';
    $('doh-provider-name').textContent = d.upstreamMode === 0 ? providerName : 'DNS UDP';
    dohCard.classList.remove('is-ok','is-warn','is-error');
    if (d.upstreamMode !== 0) {
      dohHealthTitle.textContent = 'DNS em modo UDP';
      dohCard.classList.add('is-warn');
      dohStatusLabel.textContent = 'Modo UDP ativo';
      dohStatusDescription.textContent = 'As consultas usam o upstream DNS sem DoH.';
    } else if (primaryIssue || backupIssue) {
      const affected = [primaryIssue && 'primário', backupIssue && 'backup'].filter(Boolean).join(' e ');
      dohHealthTitle.textContent = `Atenção: falhas no DoH ${affected}`;
      dohCard.classList.add('is-error');
      dohStatusLabel.textContent = 'Falhas detectadas';
      dohStatusDescription.textContent = `O provedor ${affected} registrou falhas recentes.`;
    } else if ((dp.primary?.recentAttempts||0) < 20) {
      dohHealthTitle.textContent = 'Coletando amostras do DoH';
      if((dp.primary?.successes||0)>0){
        dohCard.classList.add('is-ok');
        dohStatusLabel.textContent = 'Conectado';
        dohStatusDescription.textContent = 'DoH respondeu; coletando amostras para avaliar a estabilidade.';
      }else{
        dohCard.classList.add('is-warn');
        dohStatusLabel.textContent = 'Aguardando consultas';
        dohStatusDescription.textContent = 'O estado do upstream aparece após as primeiras consultas DNS.';
      }
    } else {
      dohHealthTitle.textContent = 'DoH funcionando sem falhas frequentes';
      dohCard.classList.add('is-ok');
      dohStatusLabel.textContent = 'Conectado';
      dohStatusDescription.textContent = 'DNS sobre HTTPS funcionando normalmente.';
    }

    const hashBytes = (d.totalHashes||0)*8;
    if(d.estRawBytes > hashBytes && d.totalHashes > 0){
      const savedPct = (100 - (hashBytes*100/d.estRawBytes)).toFixed(0);
      $('k-ratio').textContent = `${fmtBytes(hashBytes)} (-${savedPct}% espaço)`;
    } else {
      $('k-ratio').textContent = fmtBytes(hashBytes) + ' na Flash';
    }

    if(d.chipModel && $('sys-chip-title')) $('sys-chip-title').textContent = 'Recursos do Sistema';
    $('sys-uptime').textContent = 'Ligado há ' + fmtUptime(d.uptimeSec||0);
    $('sys-ram').textContent = `${fmtBytes(d.freeHeap)} livres`;
    $('sys-psram').textContent = d.totalPsram
      ? `PSRAM: ${fmtBytes(d.freePsram)} livres de ${fmtBytes(d.totalPsram)}`
      : 'PSRAM não detectada';
    const totalHeap = Number(d.totalHeap)||0;
    const ramPct = totalHeap ? Math.max(0, Math.min(100, Math.round((1 - (d.freeHeap/totalHeap))*100))) : 0;
    setGaugeProgress('bar-ram', ramPct);
    $('ram-percent').textContent = totalHeap ? ramPct+'%' : 'N/D';
    const psramPct = d.totalPsram ? Math.max(0,Math.min(100,Math.round((1-(d.freePsram/d.totalPsram))*100))) : 0;
    setGaugeProgress('bar-psram', psramPct);
    $('psram-percent').textContent = d.totalPsram ? psramPct+'%' : 'N/D';
    $('sys-flash').textContent = `${fmtBytes(d.fsUsed)} / ${fmtBytes(d.fsTotal)}`;
    const fsPct = d.fsTotal ? Math.max(0, Math.min(100, Math.round((d.fsUsed*100)/d.fsTotal))) : 0;
    setGaugeProgress('bar-flash', fsPct);
    $('flash-percent').textContent = d.fsTotal ? fsPct+'%' : 'N/D';
    $('sys-wifi').textContent = `${d.ssid} (${d.rssi} dBm)`;
    $('sys-mdns').textContent = `http://${d.hostname}.local`;
    $('sys-ip').textContent = d.ip || '—';
    const hasGlobalIpv6 = !!d.ipv6;
    $('sys-ipv6').classList.toggle('network-ipv6', hasGlobalIpv6);
    $('sys-ipv6').textContent = hasGlobalIpv6 ? d.ipv6 : 'Aguardando IPv6 da rede';
    $('sys-gateway').textContent = d.gateway || '—';
    api('/api/ipv6/diagnostics')
      .then(ipv6Diag => renderIpv6Diagnostics(ipv6Diag.ipv6Diagnostics, Number(d.uptimeSec||0)))
      .catch(() => renderIpv6Diagnostics(null, Number(d.uptimeSec||0)));
    $('sys-doh').textContent = isDoh ? `${fmtNum(d.dohServed)} consultas HTTPS` : 'Modo UDP 53';
    $('sys-cache-sub').textContent = `Cache RAM: ${d.cacheUsed} / ${d.cacheMax} entradas`;

    const hourlyAllowed = d.hourlyAllowed||[], hourlyBlocked = d.hourlyBlocked||[];
    renderMiniSparkline('spark-queries',hourlyAllowed.map((v,i)=>(Number(v)||0)+(Number(hourlyBlocked[i])||0)));
    renderMiniSparkline('spark-blocked',hourlyBlocked);
    // Firmware exposes current latency/cache/hash totals, but no per-period history for these metrics.
    renderMiniSparkline('spark-latency',[]);
    renderMiniSparkline('spark-cache',[]);
    renderMiniSparkline('spark-hashes',[]);
    renderChart();
    renderTopList('top-blocked', d.topBlocked||[], true);
    renderTopList('top-queried', d.topQueried||[], false);
    renderDevices(d.topClients||[]);
    updateGuideIps();
  }catch(e){
    $('system-online').classList.add('offline');
    $('system-online-label').textContent = 'Sem comunicação';
    $('top-network-dot').classList.add('offline');
  }
}

async function downloadDohDiagnostics(){
  try{
    const response = await fetch('/api/dns/diagnostics.csv',{credentials:'same-origin'});
    if(!response.ok){ toast('Não foi possível baixar o diagnóstico DoH'); return; }
    const blob = await response.blob();
    const url = URL.createObjectURL(blob);
    const link = document.createElement('a');
    link.href = url; link.download = 'adblock-doh-diagnostics.csv';
    document.body.appendChild(link); link.click(); link.remove();
    setTimeout(()=>URL.revokeObjectURL(url),1000);
  }catch(e){ toast('Falha ao baixar o diagnóstico DoH'); }
}

function setChartMode(m){
  if(m==='days') m='30d';
  if(!['1h','6h','24h','7d','30d'].includes(m)) return;
  gState.chartMode = m;
  document.querySelectorAll('.chart-period').forEach(el=>el.classList.toggle('active',el.dataset.chartMode===m));
  renderChart();
}

function setGaugeProgress(id, percent){
  const el=$(id); if(!el) return;
  const value=Math.max(0,Math.min(100,Number(percent)||0));
  el.style.setProperty('--usage',value+'%');
  const arc=el.querySelector('.gauge-value');
  if(arc){arc.style.strokeDashoffset=String(100-value);arc.style.opacity=value>0?'1':'0';}
}

function renderMiniSparkline(id, values){
  const el=$(id), points=(values||[]).map(Number).filter(Number.isFinite);
  if(!el) return;
  if(points.length<2){el.classList.add('unavailable');el.innerHTML='';return;}
  el.classList.remove('unavailable');
  const w=120,h=32,pad=2,min=Math.min(0,...points),max=Math.max(1,...points);
  const xAt=i=>pad+i*(w-2*pad)/(points.length-1);
  const yAt=v=>h-pad-(Math.max(min,v)-min)/(max-min||1)*(h-2*pad);
  const coords=points.map((v,i)=>[xAt(i),yAt(v)]);
  let path=`M ${coords[0][0]} ${coords[0][1]}`;
  for(let i=0;i<coords.length-1;i++){
    const p0=coords[Math.max(0,i-1)],p1=coords[i],p2=coords[i+1],p3=coords[Math.min(coords.length-1,i+2)];
    path+=` C ${p1[0]+(p2[0]-p0[0])/6} ${p1[1]+(p2[1]-p0[1])/6} ${p2[0]-(p3[0]-p1[0])/6} ${p2[1]-(p3[1]-p1[1])/6} ${p2[0]} ${p2[1]}`;
  }
  el.innerHTML=`<svg viewBox="0 0 ${w} ${h}" preserveAspectRatio="none" aria-hidden="true"><path d="${path}"/></svg>`;
}

function renderChart(){
  const d = gState.dashData; if(!d) return;
  const box = $('chart-main'), axis = $('chart-axis');
  const mode=gState.chartMode||'24h';
  let rows=[];
  if(['1h','6h','24h'].includes(mode)){
    const al=(d.hourlyAllowed||[]),bl=(d.hourlyBlocked||[]),count=mode==='1h'?1:(mode==='6h'?6:24);
    const values=al.slice(-count),blocks=bl.slice(-count);
    rows=values.map((v,i)=>({q:(Number(v)||0)+(Number(blocks[i])||0),b:Number(blocks[i])||0,label:''}));
    rows.forEach((r,i)=>{const age=rows.length-1-i;r.label=age===0?'Agora':`-${age}h`;});
  }else{
    const days=(d.dailyHistory||[]).slice(mode==='7d'?-7:-30);
    rows=days.map(x=>({q:(Number(x.a)||0)+(Number(x.b)||0),b:Number(x.b)||0,label:x.d>15000?new Date(x.d*86400*1000).toLocaleDateString('pt-BR',{day:'2-digit',month:'2-digit'}):`Dia ${x.d}`}));
  }
  if(!rows.length){
    const width=860,height=232,padX=48,padY=14,plotH=height-padY*2;
    let grid='';
    for(let i=0;i<4;i++){const y=padY+i*(plotH/3);grid+=`<line class="activity-gridline" x1="${padX}" y1="${y}" x2="${width-padX}" y2="${y}"/>`;}
    box.innerHTML=`<svg class="activity-svg" viewBox="0 0 ${width} ${height}" preserveAspectRatio="none" role="img" aria-label="Histórico de consultas DNS indisponível">${grid}<text class="activity-empty-label" x="${width/2}" y="${height/2}">N/D</text></svg>`;
    axis.innerHTML='<span>N/D</span>';
    return;
  }
  const width=860,height=232,padX=48,padY=14,plotH=height-padY*2,maxV=Math.max(1,...rows.map(r=>r.q));
  const xAt=i=>rows.length===1?width/2:padX+i*(width-padX*2)/(rows.length-1);
  const yAt=v=>height-padY-(Math.max(0,v)/maxV)*plotH;
  const queryPts=rows.map((r,i)=>`${xAt(i).toFixed(1)},${yAt(r.q).toFixed(1)}`).join(' ');
  const blockPts=rows.map((r,i)=>`${xAt(i).toFixed(1)},${yAt(r.b).toFixed(1)}`).join(' ');
  const smoothPath=points=>{
    if(points.length<3)return `M ${points.map(p=>p.join(' ')).join(' L ')}`;
    let path=`M ${points[0][0]} ${points[0][1]}`;
    for(let i=0;i<points.length-1;i++){
      const p0=points[Math.max(0,i-1)],p1=points[i],p2=points[i+1],p3=points[Math.min(points.length-1,i+2)];
      const c1x=p1[0]+(p2[0]-p0[0])/6,c1y=p1[1]+(p2[1]-p0[1])/6;
      const c2x=p2[0]-(p3[0]-p1[0])/6,c2y=p2[1]-(p3[1]-p1[1])/6;
      path+=` C ${c1x} ${c1y} ${c2x} ${c2y} ${p2[0]} ${p2[1]}`;
    }
    return path;
  };
  const queryPath=smoothPath(rows.map((r,i)=>[xAt(i),yAt(r.q)]));
  const blockPath=smoothPath(rows.map((r,i)=>[xAt(i),yAt(r.b)]));
  const baseY=height-padY;
  const queryArea=`M ${xAt(0)} ${baseY} L ${queryPath.slice(2)} L ${xAt(rows.length-1)} ${baseY} Z`;
  const blockArea=`M ${xAt(0)} ${baseY} L ${blockPath.slice(2)} L ${xAt(rows.length-1)} ${baseY} Z`;
  let grid='';
  for(let i=0;i<4;i++){const y=padY+i*(plotH/3),value=Math.round(maxV*(1-i/3));grid+=`<line class="activity-gridline" x1="${padX}" y1="${y}" x2="${width-padX}" y2="${y}"/><text class="activity-y-label" x="${padX-9}" y="${y}">${fmtNum(value)}</text>`;}
  const markers=rows.map((r,i)=>`<circle class="activity-point-queries" cx="${xAt(i)}" cy="${yAt(r.q)}" r="${rows.length===1?5:2.2}"><title>${rows[i].label}: ${fmtNum(r.q)} consultas</title></circle><circle class="activity-point-blocks" cx="${xAt(i)}" cy="${yAt(r.b)}" r="${rows.length===1?4:1.8}"><title>${rows[i].label}: ${fmtNum(r.b)} bloqueios</title></circle>`).join('');
  box.innerHTML=`<svg class="activity-svg" viewBox="0 0 ${width} ${height}" preserveAspectRatio="none" role="img" aria-label="Consultas DNS e bloqueios no período selecionado"><defs><linearGradient id="activity-query-fill" x1="0" x2="0" y1="0" y2="1"><stop offset="0" stop-color="#24d887" stop-opacity=".25"/><stop offset="1" stop-color="#24d887" stop-opacity="0"/></linearGradient><linearGradient id="activity-block-fill" x1="0" x2="0" y1="0" y2="1"><stop offset="0" stop-color="#459bff" stop-opacity=".18"/><stop offset="1" stop-color="#459bff" stop-opacity="0"/></linearGradient></defs>${grid}<path class="activity-area-queries" d="${queryArea}"/><path class="activity-area-blocks" d="${blockArea}"/><path class="activity-line-queries" d="${queryPath}"/><path class="activity-line-blocks" d="${blockPath}"/>${markers}</svg>`;
  const labelIndexes=[0,Math.round((rows.length-1)*.25),Math.round((rows.length-1)*.5),Math.round((rows.length-1)*.75),rows.length-1];
  axis.innerHTML=[...new Set(labelIndexes)].map(i=>`<span>${rows[i].label}</span>`).join('');
}

function renderTopList(elId, arr, isRed){
  const el=$(elId);
  if(!arr.length){ el.innerHTML='<div class="card-sub">Nenhuma atividade registrada ainda...</div>'; return; }
  const maxC = Math.max(1, arr[0].count);
  el.innerHTML = arr.map(x=>`<div class="rank-row">
    <div class="rank-head"><span class="rank-name mono" title="${esc(x.name)}">${esc(x.name)}</span><span>${fmtNum(x.count)}</span></div>
    <div class="rank-track"><div class="rank-fill ${isRed?'red':''}" style="width:${Math.round(x.count*100/maxC)}%"></div></div>
  </div>`).join('');
}

function renderDevices(arr){
  const grid = $('devices-grid');
  grid.innerHTML = '';
  if(!arr.length){
    grid.innerHTML = '<div class="card" style="grid-column:1/-1;text-align:center;color:var(--muted)">Nenhum aparelho enviou consultas DNS ainda. Aponte o DNS do roteador ou do seu celular/PC para <strong>'+esc(gState.ip)+'</strong>.</div>';
    return;
  }
  arr.forEach(c=>{
    const ico = (DEV_ICONS[c.icon] || DEV_ICONS[0]).svg;
    const pct = c.count ? ((c.blocked*100)/c.count).toFixed(1) : '0.0';
    const card = document.createElement('div');
    card.className = 'dev-card';
    card.innerHTML = `<div class="dev-top">
      <div style="display:flex;align-items:center;gap:11px;min-width:0">
        <div class="dev-ico">${ico}</div>
        <div style="min-width:0">
          <div style="font-weight:800;font-size:15px;overflow:hidden;text-overflow:ellipsis;white-space:nowrap">${esc(c.name || 'Dispositivo sem nome')}</div>
          <div class="mono" style="color:var(--muted);font-size:12px">${esc(c.ip)}</div>
        </div>
      </div>
      <button class="btn btn-outline btn-sm">Editar</button>
    </div>
    <div style="display:flex;justify-content:space-between;font-size:12.5px">
      <span><strong>${fmtNum(c.count)}</strong> consultas</span>
      <span style="color:var(--danger)"><strong>${fmtNum(c.blocked)}</strong> bloqueados (${pct}%)</span>
    </div>
    <div class="rank-track"><div class="rank-fill red" style="width:${Math.min(100,Math.round(Number(pct)))}%"></div></div>`;
    card.querySelector('button').onclick = ()=>openDeviceModal(c.ip, c.name||'', c.icon||0);
    grid.appendChild(card);
  });
}

async function changeProtectionMode(val){
  const r = await api('/api/protection',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'mode='+val});
  if(r.ok){
    toast(val==='on' ? 'Proteção reativada!' : 'Filtro pausado (internet continua ativa)');
    loadDashboard();
  }
}

// ==================== ADGUARD HOME OFFICIAL FILTER CATALOG ====================
async function openAdguardCatalog(){
  $('modal-catalog').classList.remove('hidden');
  if(!gState.catalogCache){
    $('cat-list').innerHTML = '<div style="padding:24px;text-align:center;color:var(--muted)">Carregando catálogo oficial do AdGuard Home (66+ listas)...</div>';
    try{
      const res = await fetch('https://adguardteam.github.io/HostlistsRegistry/assets/filters.json');
      const data = await res.json();
      const tagMap = {};
      (data.tags||[]).forEach(t=>{ tagMap[t.tagId] = t.keyword || ''; });
      gState.catalogCache = (data.filters||[]).map(f=>{
        let cat = 'other';
        const kws = (f.tags||[]).map(id=>tagMap[id]||'');
        if(kws.includes('purpose:general')) cat = 'general';
        else if(kws.includes('purpose:security')) cat = 'security';
        else if(kws.includes('purpose:regional') || kws.some(k=>k.startsWith('lang:'))) cat = 'regional';
        return { name:f.name, description:f.description||'', downloadUrl:f.downloadUrl, cat };
      });
    }catch(e){
      gState.catalogCache = FALLBACK_CATALOG;
    }
  }
  renderCatalogItems();
}
function closeCatalogModal(){ $('modal-catalog').classList.add('hidden'); }
function renderCatalogItems(){
  const list = gState.catalogCache || FALLBACK_CATALOG;
  const q = ($('cat-search').value||'').toLowerCase();
  const c = $('cat-tag').value;
  const filtered = list.filter(x=>{
    if(c !== 'all' && x.cat !== c) return false;
    if(q && !x.name.toLowerCase().includes(q) && !x.description.toLowerCase().includes(q)) return false;
    return true;
  });
  const box = $('cat-list');
  box.innerHTML = '';
  if(!filtered.length){
    box.innerHTML = '<div style="padding:24px;text-align:center;color:var(--muted)">Nenhuma lista encontrada com esse filtro.</div>';
    return;
  }
  filtered.slice(0, 60).forEach(item=>{
    const added = gState.listUrls && gState.listUrls.has(item.downloadUrl);
    const row = document.createElement('div');
    row.className = 'cat-item';
    row.innerHTML = `<div style="min-width:0;flex:1">
      <div style="font-weight:700;font-size:14px">${esc(item.name)}</div>
      <div class="card-sub" style="font-size:12px">${esc(item.description)}</div>
    </div>
    <button class="btn ${added?'btn-outline':'btn-primary'} btn-sm" ${added?'disabled':''}>${added?'Já adicionada':'+ Adicionar'}</button>`;
    if(!added){
      row.querySelector('button').onclick = async (ev)=>{
        const btn = ev.currentTarget;
        btn.disabled = true; btn.textContent = 'Adicionando...';
        const r = await api('/api/lists/add',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:`name=${encodeURIComponent(item.name.slice(0,38))}&url=${encodeURIComponent(item.downloadUrl)}`});
        if(r.ok){
          gState.listUrls.add(item.downloadUrl);
          btn.className='btn btn-outline btn-sm';
          btn.textContent='Já adicionada';
          toast('Lista adicionada!');
          pollSyncStatus();
          loadLists();
        }
        else { btn.disabled=false; btn.textContent='+ Adicionar'; toast(r.error||'Limite de listas atingido'); }
      };
    }
    box.appendChild(row);
  });
}

// ==================== CUSTOM MODALS ====================
function openDeviceModal(ip, name, icon){
  gState.modalDevIp = ip; gState.modalDevIcon = icon||0;
  $('md-ip-sub').textContent = 'Endereço IP: ' + ip;
  $('md-name').value = name || '';
  renderIconPicker();
  $('modal-device').classList.remove('hidden');
  setTimeout(()=>$('md-name').focus(), 50);
}
function closeDeviceModal(){ $('modal-device').classList.add('hidden'); }
function renderIconPicker(){
  $('md-icons').innerHTML = DEV_ICONS.map(ic=>`<button type="button" class="ipick ${ic.id===gState.modalDevIcon?'active':''}" onclick="pickDevIcon(${ic.id})">${ic.svg}<span>${ic.label}</span></button>`).join('');
}
function pickDevIcon(id){ gState.modalDevIcon = id; renderIconPicker(); }
async function saveDeviceModal(){
  const nm = $('md-name').value.trim();
  const r = await api('/api/clients/rename',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:`ip=${encodeURIComponent(gState.modalDevIp)}&name=${encodeURIComponent(nm)}&icon=${gState.modalDevIcon}`});
  if(r.ok){ closeDeviceModal(); toast('Dispositivo atualizado!'); loadDashboard(); if(gState.currentTab==='querylog') loadQueryLog(); }
}

function confirmAction(title, desc, cb){
  $('mc-title').textContent = title;
  $('mc-desc').textContent = desc;
  gState.confirmCb = cb;
  $('mc-ok').onclick = ()=>{ closeConfirmModal(); if(gState.confirmCb) gState.confirmCb(); };
  $('modal-confirm').classList.remove('hidden');
}
function closeConfirmModal(){ $('modal-confirm').classList.add('hidden'); }
function openDohDiagnostics(){
  const modal=$('modal-doh-diagnostics');
  if(!modal) return;
  gState.dohDiagnosticsReturnFocus=$('doh-diagnostics-open');
  gState.dohDiagnosticsReturnFocus?.setAttribute('aria-expanded','true');
  modal.classList.remove('hidden');
  $('doh-diagnostics-close')?.focus();
  document.addEventListener('keydown',handleDohDiagnosticsKeydown);
}
function closeDohDiagnostics(){
  const modal=$('modal-doh-diagnostics');
  if(!modal||modal.classList.contains('hidden')) return;
  modal.classList.add('hidden');
  document.removeEventListener('keydown',handleDohDiagnosticsKeydown);
  $('doh-diagnostics-open')?.setAttribute('aria-expanded','false');
  const returnFocus=gState.dohDiagnosticsReturnFocus;
  gState.dohDiagnosticsReturnFocus=null;
  if(returnFocus&&typeof returnFocus.focus==='function') setTimeout(()=>returnFocus.focus(),0);
}
function handleDohDiagnosticsKeydown(event){
  if(event.key==='Escape'){
    event.preventDefault();
    closeDohDiagnostics();
    return;
  }
  if(event.key!=='Tab') return;
  const modal=$('modal-doh-diagnostics');
  const focusable=Array.from(modal.querySelectorAll('button:not([disabled]),a[href],input:not([disabled]),select:not([disabled]),[tabindex]:not([tabindex="-1"])'));
  if(!focusable.length) return;
  const first=focusable[0], last=focusable[focusable.length-1];
  if(event.shiftKey&&document.activeElement===first){event.preventDefault();last.focus();}
  else if(!event.shiftKey&&document.activeElement===last){event.preventDefault();first.focus();}
}

// ==================== CONTROLE PARENTAL & REGRAS ====================
async function loadRules(){
  const d = await api('/api/rules');
  gState.rulesData = d;

  [0,1,2].forEach(i=>{ const el=$('yt-opt-'+i); if(el) el.classList.toggle('active', (d.youtubeRestrict||0)===i); });
  if($('par-safesearch')) $('par-safesearch').checked = !!d.safeSearch;
  if($('par-bed-en')) $('par-bed-en').checked = !!d.bedtimeEnabled;
  if($('par-bed-start')) $('par-bed-start').value = String(d.bedtimeStart ?? 22);
  if($('par-bed-end')) $('par-bed-end').value = String(d.bedtimeEnd ?? 7);
  if($('par-tz')) $('par-tz').value = String(d.tzOffsetHours ?? -3);
  if($('par-ntp-status')) $('par-ntp-status').textContent = d.ntpSynced ? 'Horário sincronizado via NTP.' : 'Aguardando sincronização NTP...';

  const nMask = d.nativeMask || 0;
  $('native-grid').innerHTML = NATIVE_TRACKERS.map(t=>{
    const on = (nMask & (1<<t.bit)) !== 0;
    return `<div class="svc-card ${on?'privacy':''}">
      <div><div style="font-weight:700;font-size:13.5px">${t.name}</div><div class="card-sub" style="font-size:11.5px">${t.desc}</div></div>
      <label class="switch"><input type="checkbox" ${on?'checked':''} onchange="toggleMask('native',${t.bit},this.checked,true)"><span class="slider"></span></label>
    </div>`;
  }).join('');

  const cMask = d.categoriesMask || 0;
  $('cat-grid').innerHTML = CATEGORIES.map(c=>{
    const on = (cMask & (1<<c.bit)) !== 0;
    return `<div class="svc-card ${on?'blocked':''}">
      <div><div style="font-weight:700;font-size:14px">${c.name}</div><div class="card-sub" style="font-size:11.5px">${c.desc}</div></div>
      <label class="switch"><input type="checkbox" ${on?'checked':''} onchange="toggleMask('category',${c.bit},this.checked,${c.bit<3})"><span class="slider"></span></label>
    </div>`;
  }).join('');

  renderAppsGrid();
  renderRuleList('deny-list','deny-count', d.deny||[], 'deny');
  renderRuleList('allow-list','allow-count', d.allow||[], 'allow');
}

function setAppFilter(f){
  gState.appFilter = f;
  ['all','social','game'].forEach(k=>$('af-'+k).classList.toggle('active', k===f));
  renderAppsGrid();
}

function renderAppsGrid(){
  if(!gState.rulesData) return;
  const aMask = gState.rulesData.appsMask || 0;
  const q = ($('app-search').value||'').toLowerCase();
  const list = APPS_GAMES.filter(a=>{
    if(gState.appFilter !== 'all' && a.cat !== gState.appFilter) return false;
    if(q && !a.name.toLowerCase().includes(q)) return false;
    return true;
  });
  $('apps-grid').innerHTML = list.map(a=>{
    const on = ((aMask >>> a.bit) & 1) !== 0;
    return `<div class="svc-card ${on?'blocked':''}">
      <div><div style="font-weight:700;font-size:14px">${a.name}</div><span class="badge b-green">${a.tag}</span></div>
      <label class="switch"><input type="checkbox" ${on?'checked':''} onchange="toggleMask('app',${a.bit},this.checked,false)"><span class="slider"></span></label>
    </div>`;
  }).join('');
}

async function setYoutubeMode(m){
  const r = await api('/api/parental',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'ytMode='+m});
  if(r.ok){ toast('Modo Restrito do YouTube atualizado!'); loadRules(); }
}

async function saveParentalExtras(){
  const p = new URLSearchParams({
    safeSearch: $('par-safesearch').checked ? '1' : '0',
    bedEnabled: $('par-bed-en').checked ? '1' : '0',
    bedStart: $('par-bed-start').value,
    bedEnd: $('par-bed-end').value,
    tzOffset: $('par-tz').value
  });
  const r = await api('/api/parental',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:p.toString()});
  if(r.ok) toast('Controle Parental salvo!');
}

async function toggleMask(group, bit, en, hasGithubList){
  await api('/api/filters/toggle',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:`group=${group}&bit=${bit}&enabled=${en?1:0}`});
  toast(en ? 'Bloqueio ativado imediatamente!' : 'Bloqueio desativado');
  if(hasGithubList) pollSyncStatus();
  loadRules();
}

async function testFilterDomain(){
  const input = $('filter-test-domain');
  const result = $('filter-test-result');
  const allowButton = $('filter-test-allow');
  allowButton.classList.add('hidden');
  const domain = input.value.trim();
  if(!domain){ result.textContent = 'Digite um domínio para testar.'; return; }
  const r = await api('/api/filters/check?domain='+encodeURIComponent(domain));
  if(!r.domain){ result.textContent = r.error || 'Não foi possível testar o domínio.'; return; }
  if(!r.protectionActive){ result.textContent = `${r.domain}: proteção pausada ou desligada.`; return; }
  allowButton.classList.toggle('hidden', !r.blocked);
  result.textContent = r.blocked
    ? `${r.domain}: será bloqueado (${r.reason}).`
    : `${r.domain}: será permitido (${r.reason}).`;
}

async function allowTestDomain(){
  const domain = $('filter-test-domain').value.trim();
  if(!domain) return;
  const r = await api('/api/rules/add',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:`type=allow&domain=${encodeURIComponent(domain)}`});
  if(r.ok){
    toast('Domínio liberado pela allowlist');
    await testFilterDomain();
    loadRules();
  } else toast(r.error||'Não foi possível liberar o domínio');
}

function renderRuleList(elId, cntId, arr, type){
  $(cntId).textContent = arr.length;
  const el=$(elId); el.innerHTML = '';
  if(!arr.length){ el.innerHTML='<div class="card-sub">Nenhum domínio cadastrado.</div>'; return; }
  arr.forEach(dom=>{
    const row = document.createElement('div');
    row.style.cssText = 'display:flex;justify-content:space-between;align-items:center;padding:8px 10px;border-bottom:1px solid var(--border)';
    row.innerHTML = `<span class="mono">${esc(dom)}</span><button class="btn btn-ghost btn-sm">Remover</button>`;
    row.querySelector('button').onclick = ()=>removeCustomRule(type, dom);
    el.appendChild(row);
  });
}
async function addCustomRule(type){
  const inp = $(type==='deny'?'add-deny-input':'add-allow-input');
  const dom = inp.value.trim(); if(!dom) return;
  const r = await api('/api/rules/add',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:`type=${type}&domain=${encodeURIComponent(dom)}`});
  if(r.ok){ inp.value=''; toast('Regra aplicada!'); loadRules(); }
  else toast(r.error||'Domínio inválido');
}
async function removeCustomRule(type, dom){
  await api('/api/rules/remove',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:`type=${type}&domain=${encodeURIComponent(dom)}`});
  toast('Regra removida'); loadRules();
}

// ==================== BLOCKLISTS & HASH SYNC ====================
async function loadLists(){
  const d = await api('/api/lists');
  gState.listUrls = new Set((d.lists||[]).map(l=>l.url));
  $('hl-total').textContent = fmtNum(d.totalHashes);
  const hb = (d.totalHashes||0)*8;
  $('hl-size').textContent = `${fmtBytes(hb)} (original ~${fmtBytes(d.estRawBytes||0)})`;
  $('hl-flash').textContent = `${fmtBytes(d.fsFree)} livres de ${fmtBytes(d.fsTotal)}`;
  $('sync-schedule').value = String(d.autoUpdateMode||0);
  $('sync-status').textContent = d.totalHashes > 0
    ? `Bloqueio por listas ativo: ${fmtNum(d.totalHashes)} hashes carregados.`
    : 'Nenhum hash carregado. Inicie uma sincronização para ativar o bloqueio por listas.';

  const tb = $('lists-body'); tb.innerHTML = '';
  (d.lists||[]).forEach((l,i)=>{
    let st = '<span class="badge b-green">Aguardando</span>';
    if(!l.enabled) st = '<span class="badge" style="background:#f1f5f1;color:#647468">Inativa</span>';
    else if(l.httpCode === 200 || l.count > 0) st = '<span class="badge b-ok">OK</span>';
    else if(l.httpCode !== 0) st = `<span class="badge b-red">Erro ${l.httpCode}</span>`;
    const tr = document.createElement('tr');
    tr.innerHTML = `<td><label class="switch"><input type="checkbox" ${l.enabled?'checked':''}><span class="slider"></span></label></td>
      <td style="font-weight:700">${esc(l.name)}</td>
      <td class="mono" style="max-width:280px;overflow:hidden;text-overflow:ellipsis;white-space:nowrap" title="${esc(l.url)}">${esc(l.url)}</td>
      <td><span class="badge b-green">${fmtNum(l.count)}</span></td>
      <td>${st}</td>
      <td><button class="btn btn-danger btn-sm">Excluir</button></td>`;
    tr.querySelector('input').onchange = (ev)=>toggleList(i, ev.target.checked);
    tr.querySelector('button').onclick = ()=>confirmAction('Excluir lista?', `Remover "${l.name}"?`, ()=>deleteList(i));
    tb.appendChild(tr);
  });
  pollSyncStatus();
}
async function toggleList(idx, en){
  await api('/api/lists/toggle',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:`idx=${idx}&enabled=${en?1:0}`});
  toast(en ? 'Lista ativada!' : 'Lista desativada');
  pollSyncStatus();
  loadLists();
}
async function addBlocklist(){
  const name=$('nl-name').value.trim(), url=$('nl-url').value.trim();
  if(!name||!url){ toast('Preencha nome e URL da lista'); return; }
  const r = await api('/api/lists/add',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:`name=${encodeURIComponent(name)}&url=${encodeURIComponent(url)}`});
  if(r.ok){ $('nl-name').value=''; $('nl-url').value=''; toast('Lista adicionada!'); pollSyncStatus(); loadLists(); }
  else toast(r.error||'Erro ao adicionar');
}
async function deleteList(idx){
  await api('/api/lists/delete',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:`idx=${idx}`});
  toast('Lista removida'); pollSyncStatus(); loadLists();
}
async function saveSyncSchedule(){
  await api('/api/lists/schedule',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'mode='+$('sync-schedule').value});
  toast('Agendamento salvo');
}
async function triggerSyncNow(){
  const button = $('sync-now-btn');
  button.disabled = true;
  $('sync-status').textContent = 'Solicitando sincronização...';
  const result = await api('/api/sync/start',{method:'POST'});
  if(!result.ok){
    button.disabled = false;
    $('sync-status').textContent = result.error || 'Não foi possível iniciar a sincronização.';
    return;
  }
  gState.wasSyncing = true;
  pollSyncStatus();
}
async function pollSyncStatus(){
  try{
    const s = await api('/api/sync/status');
    if(s.running){
      gState.wasSyncing = true;
      $('sync-now-btn').disabled = true;
      const currentList = s.currentListName ? `Lista: ${s.currentListName}. ` : '';
      const memoryTarget = s.usedPsram ? 'Buffers temporários na PSRAM. ' : '';
      $('sync-status').textContent = `${memoryTarget}${currentList}${fmtNum(s.linesParsed)} linhas lidas; ${fmtNum(s.uniqueHashes)} hashes encontrados. ${s.message||''}`;
      clearTimeout(gState.syncTimer);
      gState.syncTimer = setTimeout(pollSyncStatus, 3000);
    } else {
      $('sync-now-btn').disabled = false;
      if(gState.wasSyncing){
        gState.wasSyncing = false;
        $('sync-status').textContent = s.hadError
          ? `Sincronização terminou com erro: ${s.message||'verifique a conexão e o status das listas.'}`
          : `Sincronização concluída: ${fmtNum(s.uniqueHashes)} hashes encontrados.${s.usedPsram?' Buffers temporários na PSRAM.':''}`;
        loadDashboard();
        if(gState.currentTab==='privacy') loadLists();
      } else if(s.hadError){
        $('sync-status').textContent = `Última sincronização com erro: ${s.message||'verifique a conexão e o status das listas.'}`;
      }
    }
  }catch(e){}
}

// ==================== REGISTROS ====================
function setLogView(v){
  gState.logView = v;
  $('st-all').classList.toggle('active', v==='all');
  $('st-blk').classList.toggle('active', v==='blocked');
  loadQueryLog();
}
async function loadQueryLog(){
  try{
    const d = await api('/api/querylog?view='+encodeURIComponent(gState.logView||'all'));
    if(d.entries) gState.queryLog = d.entries;
    if(d.blockedEntries) gState.blockedLog = d.blockedEntries;
    $('blk-cnt-badge').textContent = (d.blockedCount != null) ? d.blockedCount : gState.blockedLog.length;
    renderQueryLog();
  }catch(e){}
}
function qTypeName(t){
  return ({1:'A',28:'AAAA',5:'CNAME',15:'MX',16:'TXT',65:'HTTPS',64:'SVCB',12:'PTR',33:'SRV'})[t] || ('T'+t);
}
function statusBadge(s){
  if(s===1) return '<span class="badge b-red">Bloqueado (Hash)</span>';
  if(s===2) return '<span class="badge b-red">Bloqueado (Manual)</span>';
  if(s===3) return '<span class="badge b-red">App / Jogo</span>';
  if(s===6) return '<span class="badge b-warn">Rastreamento Nativo</span>';
  if(s===7) return '<span class="badge b-red">Categoria</span>';
  if(s===8) return '<span class="badge b-purple">YouTube Restrito / Safe</span>';
  if(s===9) return '<span class="badge b-purple">Horário de Pausa</span>';
  if(s===4) return '<span class="badge b-purple">Whitelist</span>';
  if(s===5) return '<span class="badge b-ok">Cache RAM</span>';
  return '<span class="badge b-green">Permitido</span>';
}
function fmtTime(ts){
  if(ts > 1700000000) return new Date(ts*1000).toLocaleTimeString('pt-BR',{hour:'2-digit',minute:'2-digit',second:'2-digit'});
  return fmtUptime(ts);
}
function renderQueryLog(){
  const q = ($('ql-search').value||'').toLowerCase();
  const reason = $('ql-reason').value;
  const src = (gState.logView === 'blocked') ? gState.blockedLog : gState.queryLog;
  const rows = src.filter(e=>{
    if(reason !== 'all' && String(e.status) !== reason) return false;
    if(q && !e.domain.toLowerCase().includes(q) && !e.client.includes(q) && !(e.clientName||'').toLowerCase().includes(q)) return false;
    return true;
  });

  const body = $('ql-body'), mob = $('ql-mobile');
  body.innerHTML = ''; mob.innerHTML = '';
  if(!rows.length){
    body.innerHTML='<tr><td colspan="7" style="text-align:center;color:var(--muted);padding:26px">Nenhum registro encontrado</td></tr>';
    mob.innerHTML='<div style="text-align:center;color:var(--muted);padding:24px;font-size:13px">Nenhum registro encontrado</div>';
    return;
  }

  rows.forEach(e=>{
    const isB = (e.status===1||e.status===2||e.status===3||e.status===6||e.status===7||e.status===9);
    const actType = isB ? 'allow' : 'deny';
    const cliHtml = e.clientName
      ? `<strong>${esc(e.clientName)}</strong><div class="mono" style="font-size:11px;color:var(--muted)">${esc(e.client)}</div>`
      : `<span class="mono">${esc(e.client)}</span>`;

    const tr = document.createElement('tr');
    tr.innerHTML = `<td class="mono">${fmtTime(e.ts)}</td>
      <td>${statusBadge(e.status)}</td>
      <td class="mono" style="font-weight:600">${esc(e.domain)}</td>
      <td><span class="badge b-green">${qTypeName(e.qtype)}</span></td>
      <td>${cliHtml}</td>
      <td class="mono">${e.lat} ms</td>
      <td><button class="btn ${isB?'btn-success':'btn-danger'} btn-sm">${isB?'Liberar':'Bloquear'}</button></td>`;
    tr.querySelector('button').onclick = ()=>quickRule(actType, e.domain);
    body.appendChild(tr);

    const mc = document.createElement('div');
    mc.className = 'log-mcard';
    mc.innerHTML = `<div class="log-mtop">${statusBadge(e.status)}<span class="mono" style="color:var(--muted);font-size:11.5px">${fmtTime(e.ts)} &bull; ${e.lat} ms</span></div>
      <div class="log-mdom mono">${esc(e.domain)}</div>
      <div class="log-mbot"><span style="font-size:12px;color:var(--muted)">${esc(e.clientName||e.client)} (${qTypeName(e.qtype)})</span><button class="btn ${isB?'btn-success':'btn-danger'} btn-sm">${isB?'Liberar':'Bloquear'}</button></div>`;
    mc.querySelector('button').onclick = ()=>quickRule(actType, e.domain);
    mob.appendChild(mc);
  });
}
async function quickRule(type, domain){
  const r = await api('/api/rules/add',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:`type=${type}&domain=${encodeURIComponent(domain)}`});
  if(r.ok){ toast((type==='deny'?'Bloqueado: ':'Liberado: ')+domain); loadQueryLog(); }
  else toast(r.error||'Erro ao aplicar regra');
}

// ==================== SETTINGS ====================
async function loadSettings(){
  const s = await api('/api/settings');
  $('set-upmode').value = String(s.upstreamMode||0);
  $('set-doh1').value = s.dohUrl1||'https://dns.google/dns-query';
  $('set-doh2').value = s.dohUrl2||'https://unfiltered.adguard-dns.com/dns-query';
  $('set-up1').value = s.upstream1||'1.1.1.1';
  $('set-up2').value = s.upstream2||'9.9.9.9';
  $('set-bmode').value = String(s.blockMode||0);
  $('set-cache').checked = !!s.cacheEnabled;
  $('set-ipv6').checked = !!s.blockIPv6Ads;
  toggleUpstreamModeUi();

  $('set-retention').value = String(s.retentionDays||30);
  $('set-apssid').value = s.apSsid||'AdBlock-ESP32-Setup';
  $('set-appass').value = '';
  $('set-aphidden').checked = !!s.apHidden;
  $('set-aprec').checked = !!s.recoveryApEnabled;

  $('set-ssid').value = s.wifiSsid||'';
  $('set-wpass').value = '';
  $('set-host').value = s.hostname||'adblock-esp32';
  $('set-static').checked = !!s.useStaticIp;
  $('set-ip').value = s.staticIp||'192.168.1.53';
  $('set-gw').value = s.gateway||'192.168.1.1';
  $('set-sn').value = s.subnet||'255.255.255.0';
  toggleStaticFields('set-static','set-static-box');
  $('set-auser').value = s.adminUser||'admin';
}
function applyDohPreset(val){
  if(!val) return;
  const [a,b] = val.split('|');
  $('set-doh1').value = a; $('set-doh2').value = b;
}
async function saveDnsSettings(){
  const p = new URLSearchParams({
    upmode:$('set-upmode').value, doh1:$('set-doh1').value.trim(), doh2:$('set-doh2').value.trim(),
    up1:$('set-up1').value.trim(), up2:$('set-up2').value.trim(),
    bmode:$('set-bmode').value, cache:$('set-cache').checked?'1':'0', ipv6:$('set-ipv6').checked?'1':'0'
  });
  const r = await api('/api/settings/dns',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:p.toString()});
  if(r.ok){ toast('Configurações DNS/DoH salvas!'); loadDashboard(); }
  else toast(r.error||'URL DoH deve começar com https://');
}
async function clearDnsCache(){ await api('/api/cache/clear',{method:'POST'}); toast('Cache DNS limpo!'); }
async function saveRetention(){
  const r = await api('/api/settings/retention',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'days='+$('set-retention').value});
  if(r.ok) toast('Retenção de dados atualizada!');
}
async function saveApSecurity(){
  const pass = $('set-appass').value;
  if(pass.length > 0 && pass.length < 8){ toast('Senha WPA2 do AP deve ter no mínimo 8 caracteres!'); return; }
  const p = new URLSearchParams({
    apSsid:$('set-apssid').value.trim(), apPass:pass,
    apHidden:$('set-aphidden').checked?'1':'0', recAp:$('set-aprec').checked?'1':'0'
  });
  const r = await api('/api/settings/ap',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:p.toString()});
  if(r.ok){ $('set-appass').value=''; toast('Segurança do AP salva!'); }
  else toast(r.error||'Erro ao salvar');
}
async function saveNetworkSettings(){
  const p = new URLSearchParams({
    ssid:$('set-ssid').value.trim(), pass:$('set-wpass').value,
    host:$('set-host').value.trim(), useStatic:$('set-static').checked?'1':'0',
    ip:$('set-ip').value.trim(), gw:$('set-gw').value.trim(), sn:$('set-sn').value.trim()
  });
  const r = await api('/api/settings/network',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:p.toString()});
  if(r.ok) toast('Rede salva! Reiniciando AdBlock-ESP32...');
  else toast(r.error||'Erro ao salvar configurações de rede');
}
async function saveAccountSettings(){
  const u=$('set-auser').value.trim(), p=$('set-apass').value;
  if(u.length<3 || p.length<4){ toast('Usuário >= 3 e senha >= 4 caracteres'); return; }
  const r = await api('/api/settings/account',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:`user=${encodeURIComponent(u)}&pass=${encodeURIComponent(p)}`});
  if(r.ok){ $('set-apass').value=''; toast('Credenciais atualizadas!'); }
  else toast(r.error||'Erro ao atualizar credenciais');
}
async function resetStats(){ await api('/api/system/reset-stats',{method:'POST'}); toast('Estatísticas zeradas'); loadDashboard(); }
async function rebootDevice(){ await api('/api/system/reboot',{method:'POST'}); toast('Reiniciando AdBlock-ESP32...'); }
async function factoryReset(){ await api('/api/system/factory-reset',{method:'POST'}); toast('Reset de fábrica concluído!'); }

function updateGuideIps(){
  const ip = gState.ip || '192.168.1.53';
  const url = 'http://'+ip+'/';
  const mdns = 'http://'+(gState.hostname||'adblock-esp32')+'.local';
  if($('gd-ip-badge')) $('gd-ip-badge').textContent = ip;
  document.querySelectorAll('.gd-ip').forEach(el=>el.textContent = ip);
  document.querySelectorAll('.gd-url').forEach(el=>el.textContent = url);
  document.querySelectorAll('.gd-mdns').forEach(el=>el.textContent = mdns);
}

boot();
)ui_js";
