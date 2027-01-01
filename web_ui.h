#pragma once
#include <Arduino.h>

// AdBlock-ESP32 — Dark security dashboard with green accents and AdGuard Filter Catalog
static const char WEB_UI_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="pt-BR">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1.0,viewport-fit=cover">
<title>AdBlock-ESP32 — Proteção DNS &amp; Controle Parental</title>
<link rel="icon" type="image/png" href="/logo-icon.png?v=3">
<link rel="stylesheet" href="/app.css?v=1">
<link rel="stylesheet" href="/theme.css?v=1">
</head>
<body>

<!-- ==================== SETUP WIZARD VIEW ==================== -->
<div id="view-setup" class="auth-wrap hidden">
  <div class="auth-card">
    <div class="brand-logo-wrap">
      <img src="/logo-full.png?v=2" alt="AdBlock-ESP32" class="brand-logo-img">
      <div class="brand-sub">Configuração Inicial &bull; Bloqueio de Anúncios &amp; Privacidade</div>
    </div>

    <div class="stepper">
      <div id="stp-1" class="step-pill active">1. Conta Admin</div>
      <div id="stp-2" class="step-pill">2. Rede Wi-Fi</div>
      <div id="stp-3" class="step-pill">3. Concluído</div>
    </div>

    <div id="setup-step-1">
      <p style="font-size:13.5px;color:var(--muted);margin-bottom:16px">Crie um usuário e senha de administrador para proteger o painel do AdBlock-ESP32.</p>
      <div class="field"><label>Nome de usuário</label><input id="su-user" type="text" placeholder="Ex: admin" autocomplete="username"></div>
      <div class="field"><label>Senha (mínimo 4 caracteres)</label><input id="su-pass" type="password" placeholder="Digite sua senha" autocomplete="new-password"></div>
      <div class="field"><label>Confirmar senha</label><input id="su-pass2" type="password" placeholder="Repita sua senha" autocomplete="new-password"></div>
      <div id="su-err" class="banner err hidden"></div>
      <button class="btn btn-primary" style="width:100%" onclick="submitSetupAccount()">Criar Conta e Avançar &rarr;</button>
    </div>

    <div id="setup-step-2" class="hidden">
      <div style="display:flex;justify-content:space-between;align-items:center;margin-bottom:9px">
        <span style="font-size:13px;font-weight:700">Redes Wi-Fi 2.4 GHz disponíveis</span>
        <button class="btn btn-outline btn-sm" onclick="scanWifi('setup-wifi-list','sw-ssid')">Atualizar</button>
      </div>
      <div id="setup-wifi-list" class="wifi-list">
        <div style="padding:18px;text-align:center;color:var(--muted);font-size:13px">Buscando redes Wi-Fi...</div>
      </div>
      <div class="field"><label>Nome da rede (SSID)</label><input id="sw-ssid" type="text" placeholder="Selecione acima ou digite o nome"></div>
      <div class="field"><label>Senha do Wi-Fi</label><input id="sw-pass" type="password" placeholder="Senha da sua rede Wi-Fi"></div>
      <div style="display:flex;align-items:center;justify-content:space-between;padding:11px 13px;border:1px solid var(--border);border-radius:11px;margin-bottom:10px;background:var(--surface-2)">
        <div>
          <div style="font-size:13px;font-weight:700">IP Fixo (Recomendado para DNS)</div>
          <div style="font-size:11.5px;color:var(--muted)">Evita que o IP mude ao reiniciar o roteador</div>
        </div>
        <label class="switch"><input type="checkbox" id="sw-static" onchange="toggleStaticFields('sw-static','sw-static-box')"><span class="slider"></span></label>
      </div>
      <div id="sw-static-box" class="hidden" style="margin-bottom:12px">
        <div class="grid-2" style="gap:10px;margin-bottom:8px">
          <div class="field" style="margin:0"><label>IP do AdBlock-ESP32</label><input id="sw-ip" type="text" value="192.168.1.53"></div>
          <div class="field" style="margin:0"><label>Gateway (Roteador)</label><input id="sw-gw" type="text" value="192.168.1.1"></div>
        </div>
        <div class="field" style="margin:0"><label>Máscara de Sub-rede</label><input id="sw-sn" type="text" value="255.255.255.0"></div>
      </div>
      <div id="sw-err" class="banner err hidden"></div>
      <button id="btn-connect-wifi" class="btn btn-primary" style="width:100%" onclick="submitSetupWifi()">Conectar ao Wi-Fi</button>
    </div>

    <div id="setup-step-3" class="hidden">
      <div class="banner ok" style="display:block">
        <strong>AdBlock-ESP32 conectado na sua rede!</strong><br>
        Acessível pelo IP em qualquer aparelho na mesma rede. Para filtrar o PC cabeado, configure o DNS do DHCP no roteador ou no Windows.
      </div>
      <div class="guide-step">
        <h4>Endereço do Painel &amp; Servidor DNS (Porta 53)</h4>
        <p style="font-size:13px;margin-bottom:8px">Anote o IP abaixo para abrir o painel e configurar o DNS na casa:</p>
        <div style="display:flex;gap:10px;flex-wrap:wrap;align-items:center">
          <span class="code-pill" id="done-ip">192.168.x.x</span>
          <span class="code-pill" id="done-mdns">http://adblock-esp32.local</span>
        </div>
      </div>
      <p style="font-size:12.5px;color:var(--muted);margin-bottom:15px">Ao clicar abaixo, o Wi-Fi temporário de configuração será <strong>desligado automaticamente</strong> para que ninguém na vizinhança veja o ESP32.</p>
      <button class="btn btn-primary" style="width:100%" onclick="finishSetup()">Finalizar e Ativar AdBlock-ESP32</button>
    </div>
  </div>
</div>

<!-- ==================== LOGIN VIEW ==================== -->
<div id="view-login" class="auth-wrap hidden">
  <div class="auth-card" style="max-width:400px">
    <div class="brand-logo-wrap">
      <img src="/logo-login.png?v=1" alt="AdBlock-ESP32" class="brand-logo-img">
      <div class="brand-sub">DNS Privado (DoH) &amp; Proteção Residencial</div>
    </div>
    <div class="field"><label>Usuário</label><input id="lg-user" type="text" autocomplete="username" placeholder="Digite seu usuário"></div>
    <div class="field"><label>Senha</label><input id="lg-pass" type="password" autocomplete="current-password" placeholder="Digite sua senha" onkeydown="if(event.key==='Enter')submitLogin()"></div>
    <div id="lg-err" class="banner err hidden"></div>
    <button class="btn btn-primary" style="width:100%" onclick="submitLogin()">Entrar no AdBlock-ESP32</button>
  </div>
</div>

<!-- ==================== MAIN APP SHELL ==================== -->
<div id="view-app" class="app-shell hidden">
  <!-- Desktop Sidebar -->
  <aside class="sidebar">
    <div class="sb-brand">
      <img class="sb-brand-mark" src="/logo-icon.png?v=3" alt="" aria-hidden="true">
      <div class="sb-brand-copy">
        <div class="sb-brand-name">AdBlock</div>
        <div class="sb-brand-caption">Sua rede mais segura</div>
      </div>
    </div>
    <nav class="sb-nav" id="sb-nav"></nav>
    <div class="sb-foot">
      <div class="sb-ip-box" onclick="copyDnsIp()" title="Clique para copiar o IP DNS">
        <div>
          <div style="font-size:10.5px;font-weight:700;color:var(--muted);text-transform:uppercase">Servidor DNS (Porta 53)</div>
          <div class="mono" style="font-weight:800;color:var(--primary)" id="sb-ip">...</div>
        </div>
        <span class="badge b-green">Copiar</span>
      </div>
      <div style="display:flex;align-items:center;justify-content:space-between;padding:0 4px">
        <span id="sb-doh-badge" class="badge b-ok">DoH Privado</span>
      </div>
    </div>
    <div class="sidebar-chip-art" aria-hidden="true">
      <svg viewBox="0 0 220 140" preserveAspectRatio="xMidYMid meet" fill="none">
        <g stroke="currentColor" stroke-width="1.2" opacity=".9">
          <path d="M0 4h63l18 15M0 30h39l23 20M0 70h55l17-18M0 102h48l25-20M0 132h55l18-17"/>
          <path d="M220 4h-63l-18 15m81 11h-39l-23 20m62 20h-55l-17-18m72 50h-48l-25-20m73 53h-55l-18-17"/>
          <path d="M82 0v18m17-18v18m22-18v18m17-18v18M82 106v34m17-34v34m22-34v34m17-34v34"/>
          <path d="M56 19h16m80 0h16M57 105h15m80 0h15"/>
        </g>
        <rect x="73" y="19" width="86" height="86" rx="10" fill="#0b1711" stroke="#078e5c" stroke-width="1.7"/>
        <text x="116" y="43" text-anchor="middle" fill="#24d887" font-size="11" font-family="Arial,sans-serif" font-weight="600">ESP32</text>
        <path d="M104 61q12-11 24 0m-20 5q8-7 16 0m-11 5q3-3 6 0" stroke="#24d887" stroke-width="2.4" stroke-linecap="round"/>
      </svg>
    </div>
  </aside>

  <!-- Main Column -->
  <div class="main-area">
    <div class="mobile-bar">
      <img src="/logo-full.png?v=2" alt="AdBlock-ESP32">
      <div class="mobile-status"><span id="mb-ssid">Wi-Fi: —</span><span id="mb-uptime">Uptime: —</span></div>
      <div style="display:flex;align-items:center;gap:7px">
        <span class="badge b-green mono" onclick="copyDnsIp()" id="mb-ip">...</span>
        <button class="btn btn-ghost btn-sm" onclick="logout()">Sair</button>
      </div>
    </div>

    <header class="topbar" aria-label="Estado do dispositivo">
      <div class="topbar-network">
        <span class="topbar-item"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M2 8.8a15 15 0 0 1 20 0M5 12a10.5 10.5 0 0 1 14 0m-11 3.2a5.5 5.5 0 0 1 8 0M12 19h.01"/></svg> Wi-Fi: <strong id="top-ssid">—</strong><i id="top-network-dot" class="online-dot" aria-label="Conectado"></i></span>
        <span class="topbar-divider" aria-hidden="true"></span>
        <span class="topbar-item"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><circle cx="12" cy="12" r="10"/><path d="M12 6v6l4 2"/></svg> Uptime: <strong id="top-uptime">—</strong></span>
      </div>
      <div class="account-menu-wrap" id="account-menu-wrap">
        <button id="topbar-account" class="topbar-account" type="button" onclick="toggleAccountMenu()" title="Conta e sistema" aria-haspopup="true" aria-expanded="false" aria-controls="account-menu">
          <i class="online-dot" aria-hidden="true"></i><span>admin</span><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" aria-hidden="true"><path d="m6 9 6 6 6-6"/></svg>
        </button>
        <div id="account-menu" class="account-menu hidden" aria-label="Conta e sistema">
          <button class="account-menu-item" type="button" onclick="closeAccountMenu();openAboutModal()">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" aria-hidden="true"><circle cx="12" cy="12" r="9"/><path d="M12 11v5m0-8h.01"/></svg><span>Sobre</span>
          </button>
          <div class="account-menu-divider" aria-hidden="true"></div>
          <button id="sb-ota-link" class="account-menu-item hidden" type="button" onclick="closeAccountMenu();switchTab('settings');setCfgSub('sys')">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" aria-hidden="true"><path d="M12 16V4m-5 5 5-5 5 5"/><path d="M5 14v5h14v-5"/></svg><span>Atualização OTA</span>
          </button>
          <div class="account-menu-divider" aria-hidden="true"></div>
          <button class="account-menu-item logout" type="button" onclick="closeAccountMenu();logout()">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" aria-hidden="true"><path d="M10 17 15 12 10 7M15 12H3"/><path d="M12 3h6a3 3 0 0 1 3 3v12a3 3 0 0 1-3 3h-6"/></svg><span>Sair</span>
          </button>
        </div>
      </div>
    </header>

    <main class="container">
      <!-- ==================== TAB: INÍCIO ==================== -->
      <section id="tab-dashboard">
        <div id="hero-card" class="hero-card">
          <div class="hero-left">
            <div class="hero-shield"><svg viewBox="0 0 64 64" fill="none" aria-hidden="true"><path d="M32 5 53 13v16c0 14-8.6 23.2-21 30C19.6 52.2 11 43 11 29V13L32 5Z" stroke="currentColor" stroke-width="4" stroke-linejoin="round"/><path d="m21 31 7 7 16-17" stroke="currentColor" stroke-width="5" stroke-linecap="round" stroke-linejoin="round"/></svg></div>
            <div>
              <div class="hero-title" id="hero-title">AdBlock-ESP32</div>
              <div class="hero-sub" id="hero-sub">Proteção ativa contra anúncios e ameaças na sua rede.</div>
              <div style="display:flex;gap:6px;flex-wrap:wrap;margin-top:8px" id="hero-pills"></div>
            </div>
          </div>
          <div class="hero-actions">
            <span id="system-online" class="system-online"><i class="online-dot"></i><span id="system-online-label">Sistema Online</span></span>
            <button class="btn btn-outline btn-sm" onclick="copyDnsIp()">Copiar IP DNS</button>
            <select id="prot-select" style="width:auto;padding:7px 11px;font-size:13px;font-weight:700" onchange="changeProtectionMode(this.value)">
              <option value="on">Proteção Ativa</option>
              <option value="pause5">Pausar filtro (5 min)</option>
              <option value="pause30">Pausar filtro (30 min)</option>
              <option value="off">Filtro Desativado</option>
            </select>
          </div>
        </div>

        <div class="dashboard-kpis">
          <div class="card kpi">
            <div class="kpi-top"><span class="kpi-icon blue"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><circle cx="12" cy="12" r="10"/><path d="M2 12h20M12 2a15.3 15.3 0 0 1 4 10 15.3 15.3 0 0 1-4 10 15.3 15.3 0 0 1-4-10 15.3 15.3 0 0 1 4-10z"/><text x="12" y="15" text-anchor="middle" fill="currentColor" stroke="none" font-size="7" font-weight="700">DNS</text></svg></span></div>
            <div class="kpi-val" id="k-total">0</div>
            <span class="kpi-label">Consultas DNS</span>
            <div class="kpi-sub" id="k-ret">Consultas registradas</div>
            <div id="spark-queries" class="mini-spark spark-green" aria-hidden="true"></div>
          </div>
          <div class="card kpi">
            <div class="kpi-top"><span class="kpi-icon red"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M12 22s8-4 8-11V5l-8-3-8 3v6c0 7 8 11 8 11Z"/><path d="m9 9 6 6m0-6-6 6"/></svg></span></div>
            <div class="kpi-val" id="k-blocked">0</div>
            <span class="kpi-label">Bloqueios</span>
            <div class="kpi-sub">Anúncios e ameaças filtrados</div>
            <div id="spark-blocked" class="mini-spark spark-red" aria-hidden="true"></div>
          </div>
          <div class="card kpi kpi-rate-card">
            <div class="kpi-top"><span class="kpi-label">Taxa de Bloqueio</span></div>
            <div class="rate-ring" id="rate-ring"><svg viewBox="0 0 100 100" aria-hidden="true"><circle class="gauge-track" cx="50" cy="50" r="42"/><circle class="gauge-value" cx="50" cy="50" r="42" pathLength="100"/></svg><span id="k-pct">0%</span></div>
            <div class="kpi-sub">das consultas bloqueadas</div>
          </div>
          <div class="card kpi">
            <div class="kpi-top"><span class="kpi-icon blue"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><polygon points="13 2 3 14 12 14 11 22 21 10 12 10 13 2"/></svg></span></div>
            <div class="kpi-val" id="k-lat">0 ms</div>
            <span class="kpi-label">Latência DNS</span>
            <div class="kpi-sub">Média por consulta DNS</div>
            <div id="spark-latency" class="mini-spark spark-blue unavailable" aria-hidden="true"></div>
          </div>
          <div class="card kpi">
            <div class="kpi-top"><span class="kpi-icon blue"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><ellipse cx="12" cy="5" rx="9" ry="3"/><path d="M3 5v14c0 1.66 4 3 9 3s9-1.34 9-3V5M3 12c0 1.66 4 3 9 3s9-1.34 9-3"/></svg></span></div>
            <div class="kpi-val" id="k-cache">0%</div>
            <span class="kpi-label">Cache DNS</span>
            <div class="kpi-sub" id="k-cache-usage">Cache RAM: aguardando dados</div>
            <div id="spark-cache" class="mini-spark spark-blue unavailable" aria-hidden="true"></div>
          </div>
        </div>

        <div class="dashboard-activity-grid">
        <div class="card activity-card">
          <div class="card-head">
            <div class="activity-heading">
              <svg viewBox="0 0 32 36" fill="currentColor" aria-hidden="true"><rect x="2" y="20" width="6" height="14" rx="1"/><rect x="12" y="11" width="6" height="23" rx="1"/><rect x="22" y="2" width="6" height="32" rx="1"/></svg>
              <div><div class="card-title">Atividade DNS</div><div class="card-sub">Histórico real de consultas e bloqueios.</div></div>
            </div>
            <div class="chart-controls">
              <div class="subtabs chart-periods" role="group" aria-label="Período do histórico DNS">
                <button id="ch-1h" class="subtab chart-period" data-chart-mode="1h" onclick="setChartMode('1h')">1h</button>
                <button id="ch-6h" class="subtab chart-period" data-chart-mode="6h" onclick="setChartMode('6h')">6h</button>
                <button id="ch-24h" class="subtab chart-period active" data-chart-mode="24h" onclick="setChartMode('24h')">24h</button>
                <button id="ch-7d" class="subtab chart-period" data-chart-mode="7d" onclick="setChartMode('7d')">7d</button>
                <button id="ch-days" class="subtab chart-period" data-chart-mode="30d" onclick="setChartMode('days')">30d</button>
              </div>
              <button class="btn btn-outline btn-sm" onclick="loadDashboard()">Atualizar</button>
            </div>
          </div>
          <div class="chart-legend"><span><i class="legend-dot legend-queries"></i>Consultas</span><span><i class="legend-dot legend-blocks"></i>Bloqueios</span></div>
          <div id="chart-main" class="chart-box chart-line"></div>
          <div id="chart-axis" class="chart-axis"><span>—</span></div>
        </div>

        <div class="card doh-overview-card">
          <div class="card-head"><div class="card-title"><span class="kpi-icon green doh-title-icon"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M12 22s8-4 8-11V5l-8-3-8 3v6c0 7 8 11 8 11Z"/><path d="m9 12 2 2 4-4"/></svg></span>Saúde do DoH</div></div>
          <div id="doh-health-card" class="doh-health-card" role="status" aria-live="polite">
            <div class="doh-status-mark" id="doh-status-mark"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="3"><path d="m5 12 4 4L19 6"/></svg></div>
            <div class="doh-summary-copy"><strong id="doh-status-label">Aguardando estado</strong><span id="doh-status-description" class="card-sub">Consultando o estado real do upstream.</span></div>
          </div>
          <div class="doh-provider-row"><span>Provedor configurado</span><strong id="doh-provider-name">—</strong></div>
          <button id="doh-diagnostics-open" class="doh-diagnostics-trigger" type="button" aria-haspopup="dialog" aria-expanded="false" aria-controls="modal-doh-diagnostics" onclick="openDohDiagnostics()">
            <span>Diagnóstico DoH e latência</span><span class="doh-open-label">Ver detalhes&nbsp;↗</span>
          </button>
        </div>
        </div>

        <div class="dashboard-bottom-grid">
        <div class="card resource-card">
          <div class="card-head">
            <div>
              <div class="card-title"><span class="resource-title-icon"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><rect x="5" y="5" width="14" height="14" rx="2"/><path d="M9 2v3m6-3v3M9 19v3m6-3v3M2 9h3m-3 6h3m14-6h3m-3 6h3"/></svg></span><span id="sys-chip-title">Recursos do Sistema</span></div>
              <div class="card-sub">Uso atual de RAM, PSRAM e armazenamento.</div>
            </div>
          </div>
          <div class="resource-gauges">
            <div class="resource-gauge">
              <div class="resource-dial dial-ram" id="bar-ram" style="--usage:0%"><svg viewBox="0 0 100 100" aria-hidden="true"><circle class="gauge-track" cx="50" cy="50" r="40"/><circle class="gauge-value" cx="50" cy="50" r="40" pathLength="100"/></svg><span id="ram-percent">—</span></div>
              <strong>RAM</strong><small id="sys-ram">—</small>
            </div>
            <div class="resource-gauge">
              <div class="resource-dial dial-psram" id="bar-psram" style="--usage:0%"><svg viewBox="0 0 100 100" aria-hidden="true"><circle class="gauge-track" cx="50" cy="50" r="40"/><circle class="gauge-value" cx="50" cy="50" r="40" pathLength="100"/></svg><span id="psram-percent">—</span></div>
              <strong>PSRAM</strong><small id="sys-psram">PSRAM: —</small>
            </div>
            <div class="resource-gauge">
              <div class="resource-dial dial-flash" id="bar-flash" style="--usage:0%"><svg viewBox="0 0 100 100" aria-hidden="true"><circle class="gauge-track" cx="50" cy="50" r="40"/><circle class="gauge-value" cx="50" cy="50" r="40" pathLength="100"/></svg><span id="flash-percent">—</span></div>
              <strong>Flash</strong><small id="sys-flash">—</small>
            </div>
          </div>
        </div>

        <div class="card network-card">
          <div class="card-head"><div class="card-title"><span class="kpi-icon green"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M2 8.8a15 15 0 0 1 20 0M5 12a10.5 10.5 0 0 1 14 0m-11 3.2a5.5 5.5 0 0 1 8 0M12 19h.01"/></svg></span>Status da Rede</div></div>
          <div class="network-list">
            <div><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M2 8.8a15 15 0 0 1 20 0M5 12a10.5 10.5 0 0 1 14 0m-11 3.2a5.5 5.5 0 0 1 8 0M12 19h.01"/></svg><span>Rede Wi-Fi</span><strong id="sys-wifi">—</strong></div>
            <div><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><circle cx="12" cy="12" r="9"/><path d="M3 12h18M12 3a15 15 0 0 1 0 18m0-18a15 15 0 0 0 0 18"/></svg><span>IP local</span><strong id="sys-ip">—</strong></div>
            <div><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><circle cx="12" cy="12" r="9"/><path d="M3 12h18M12 3a15 15 0 0 1 0 18m0-18a15 15 0 0 0 0 18"/></svg><span>DNS IPv6 do AdBlock</span><strong id="sys-ipv6" class="network-ipv6">—</strong></div>
            <div><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M3 7h18M7 3v8m10-8v8M5 13h14v8H5z"/></svg><span>Gateway</span><strong id="sys-gateway">—</strong></div>
            <div><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><circle cx="12" cy="12" r="10"/><path d="M12 6v6l4 2"/></svg><span>Uptime</span><strong id="sys-uptime">Ligado há 0m</strong></div>
          </div>
          <div class="network-host" id="sys-mdns">adblock-esp32.local</div>
        </div>

        <div class="card ipv6-diagnostics-card">
          <div class="card-head"><div class="card-title">Diagnóstico IPv6</div></div>
          <div class="network-list">
            <div><span>Socket DNS</span><strong id="ipv6-diag-socket">—</strong></div>
            <div><span>Conexão Wi-Fi</span><strong id="ipv6-diag-wifi">—</strong></div>
            <div><span>Prefixo atual /64</span><strong id="ipv6-diag-prefix">—</strong></div>
            <div><span>Prefixo anterior</span><strong id="ipv6-diag-previous">—</strong></div>
            <div><span>Última mudança</span><strong id="ipv6-diag-change">—</strong></div>
            <div><span>Consultas DNS IPv6</span><strong id="ipv6-diag-queries">—</strong></div>
            <div><span>Última consulta</span><strong id="ipv6-diag-last-query">—</strong></div>
            <div><span>Consulta após renumeração</span><strong id="ipv6-diag-post-change-query">—</strong></div>
            <div><span>Rejeições de clientes</span><strong id="ipv6-diag-rejects">—</strong></div>
          </div>
          <div class="card-sub" id="ipv6-diag-addresses">Endereços globais: —</div>
          <div class="card-sub" id="ipv6-diag-events">Eventos recentes: —</div>
          <div class="card-sub" id="ipv6-diag-recent-queries">Consultas recentes: —</div>
          <div class="card-sub" id="ipv6-diag-recent-rejects">Rejeições recentes: —</div>
        </div>

        <div class="card hash-card">
          <div class="card-head"><div class="card-title"><span class="kpi-icon blue"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M12 22s8-4 8-11V5l-8-3-8 3v6c0 7 8 11 8 11Z"/><path d="M9 9 7.5 15m7-6-1.5 6M8 11h8m-9 3h8"/></svg></span>Domínios em Hash</div></div>
          <div class="hash-total" id="k-hashes">0</div>
          <div class="card-sub">Domínios únicos nas listas ativas</div>
          <div id="spark-hashes" class="mini-spark spark-green unavailable" aria-hidden="true"></div>
          <div class="hash-storage"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><ellipse cx="12" cy="5" rx="9" ry="3"/><path d="M3 5v14c0 1.66 4 3 9 3s9-1.34 9-3V5M3 12c0 1.66 4 3 9 3s9-1.34 9-3"/></svg><span id="k-ratio">Compactado na Flash</span></div>
        </div>
        </div>

        <div class="grid-2 dashboard-domain-lists">
          <div class="card"><div class="card-head"><div class="card-title">Top Domínios Bloqueados</div></div><div id="top-blocked"></div></div>
          <div class="card"><div class="card-head"><div class="card-title">Top Domínios Consultados</div></div><div id="top-queried"></div></div>
        </div>
      </section>

      <!-- ==================== TAB: CONTROLE PARENTAL ==================== -->
      <section id="tab-parental" class="hidden">
        <div class="page-head">
          <div>
            <div class="page-title">Controle Parental</div>
            <div class="page-sub">Proteja crianças e adolescentes em todos os celulares, tablets, PCs e Smart TVs da casa</div>
          </div>
        </div>

        <div class="card">
          <div class="card-head">
            <div>
              <div class="card-title">YouTube Modo Restrito &amp; Busca Segura</div>
              <div class="card-sub">Força o Modo Restrito do YouTube pela rede — as crianças não conseguem desativar no aplicativo</div>
            </div>
          </div>
          <div class="seg-3">
            <button id="yt-opt-0" class="seg-opt" onclick="setYoutubeMode(0)">
              <div class="seg-opt-t">Desligado</div>
              <div class="seg-opt-d">YouTube normal sem filtro da rede</div>
            </button>
            <button id="yt-opt-1" class="seg-opt" onclick="setYoutubeMode(1)">
              <div class="seg-opt-t">Moderado</div>
              <div class="seg-opt-d">Filtra vídeos adultos e impróprios mantendo maior catálogo</div>
            </button>
            <button id="yt-opt-2" class="seg-opt" onclick="setYoutubeMode(2)">
              <div class="seg-opt-t">Estrito (Infantil)</div>
              <div class="seg-opt-d">Filtro máximo do YouTube + oculta comentários e vídeos sensíveis</div>
            </button>
          </div>

          <div style="display:flex;align-items:center;justify-content:space-between;padding:12px 14px;border:1px solid var(--border);border-radius:12px;background:var(--surface-2);margin-top:12px">
            <div>
              <div style="font-weight:700;font-size:14px">Forçar SafeSearch (Google e Bing)</div>
              <div class="card-sub">Remove automaticamente imagens e resultados adultos das buscas em toda a casa</div>
            </div>
            <label class="switch"><input type="checkbox" id="par-safesearch" onchange="saveParentalExtras()"><span class="slider"></span></label>
          </div>

          <div class="banner" style="margin-top:12px;margin-bottom:0;font-size:12.5px">
            <div><strong>Sobre canais específicos do YouTube:</strong> via DNS é possível forçar o Modo Restrito ou bloquear o YouTube inteiro, mas o nome de cada canal trafega criptografado dentro do HTTPS. Para liberar apenas canais escolhidos, combine este filtro com o app <strong>YouTube Kids</strong> no modo <em>"Somente conteúdo aprovado"</em>.</div>
          </div>
        </div>

        <div class="card">
          <div class="card-head">
            <div>
              <div class="card-title">Horário de Pausa (Hora de Dormir / Estudar)</div>
              <div class="card-sub">Bloqueia automaticamente YouTube, Redes Sociais e Jogos durante a faixa de horário definida</div>
            </div>
            <label class="switch"><input type="checkbox" id="par-bed-en" onchange="saveParentalExtras()"><span class="slider"></span></label>
          </div>
          <div class="grid-2" style="margin-bottom:0;align-items:end">
            <div class="field" style="margin:0"><label>Bloquear a partir das</label><select id="par-bed-start" onchange="saveParentalExtras()"></select></div>
            <div class="field" style="margin:0"><label>Liberar novamente às</label><select id="par-bed-end" onchange="saveParentalExtras()"></select></div>
          </div>
        </div>

        <div class="card">
          <div class="card-head">
            <div>
              <div class="card-title">Categorias de Conteúdo</div>
              <div class="card-sub">Bloqueio imediato na RAM + lista completa do GitHub no motor de Hash</div>
            </div>
          </div>
          <div class="field" style="margin:14px 0 0;max-width:420px">
            <label>Fuso horário usado pelo NTP</label>
            <select id="par-tz" onchange="saveParentalExtras()">
              <option value="-5">UTC-05:00 - Acre</option>
              <option value="-4">UTC-04:00 - Amazonas / Oeste</option>
              <option value="-3">UTC-03:00 - Brasília / Sudeste (padrão)</option>
              <option value="-2">UTC-02:00 - Fernando de Noronha</option>
              <option value="0">UTC+00:00 - UTC</option>
              <option value="1">UTC+01:00 - Europa Central</option>
              <option value="2">UTC+02:00 - Europa Oriental</option>
              <option value="3">UTC+03:00 - Moscou</option>
            </select>
            <small id="par-ntp-status">Aguardando sincronização NTP...</small>
          </div>
          <div id="cat-grid" class="svc-grid"></div>
        </div>

        <div class="card">
          <div class="card-head">
            <div>
              <div class="card-title">Testar se um domínio será bloqueado</div>
              <div class="card-sub">Use apenas o domínio, sem https:// ou páginas específicas.</div>
            </div>
          </div>
          <div style="display:flex;gap:8px;flex-wrap:wrap">
            <input id="filter-test-domain" type="text" placeholder="Ex: facebook.com" style="max-width:360px">
            <button class="btn btn-outline" onclick="testFilterDomain()">Testar bloqueio</button>
          </div>
          <div style="display:flex;align-items:center;gap:10px;flex-wrap:wrap;margin-top:10px">
            <div id="filter-test-result" class="card-sub" role="status" aria-live="polite"></div>
            <button id="filter-test-allow" class="btn btn-success btn-sm hidden" onclick="allowTestDomain()">Liberar este domínio</button>
          </div>
        </div>

        <div class="card">
          <div class="card-head">
            <div>
              <div class="card-title">Sites, Aplicativos e Jogos</div>
              <div class="card-sub">Restrinja o acesso a aplicativos, redes e jogos específicos com efeito imediato em toda a casa</div>
            </div>
            <div style="display:flex;gap:8px;flex-wrap:wrap;align-items:center">
              <div class="subtabs">
                <button id="af-all" class="subtab active" onclick="setAppFilter('all')">Todos</button>
                <button id="af-social" class="subtab" onclick="setAppFilter('social')">Redes &amp; Vídeos</button>
                <button id="af-game" class="subtab" onclick="setAppFilter('game')">Jogos</button>
              </div>
              <input id="app-search" type="text" placeholder="Buscar app ou jogo..." style="width:175px;padding:7px 11px" oninput="renderAppsGrid()">
            </div>
          </div>
          <div id="apps-grid" class="svc-grid"></div>
        </div>
      </section>

      <!-- ==================== TAB: PRIVACIDADE & LISTAS ==================== -->
      <section id="tab-privacy" class="hidden">
        <div class="page-head">
          <div>
            <div class="page-title">Privacidade, Listas &amp; Filtros</div>
            <div class="page-sub">Motor de Hash 64-bit, listas de bloqueio, rastreamento nativo e regras manuais</div>
          </div>
        </div>

        <div class="card">
          <div class="card-head">
            <div>
              <div class="card-title">Motor de Bloqueio em Hash 64-bit</div>
              <div class="card-sub">Transforma listas enormes do GitHub / AdGuard em hashes de 8 bytes — cabem mais de 200 mil domínios na Flash do ESP32</div>
            </div>
            <select id="sync-schedule" style="width:auto;padding:7px 11px" onchange="saveSyncSchedule()">
              <option value="0">Atualização Manual</option>
              <option value="1">Auto-atualizar a cada 24h</option>
              <option value="2">Auto-atualizar a cada 7 dias</option>
            </select>
          </div>
          <div class="grid-3" style="margin-bottom:0">
            <div class="guide-step" style="margin:0"><div class="card-sub">Hashes Únicos Ativos</div><div style="font-size:22px;font-weight:800;color:var(--primary)" id="hl-total">0</div></div>
            <div class="guide-step" style="margin:0"><div class="card-sub">Tamanho Compactado vs Original</div><div style="font-size:16px;font-weight:800;color:var(--success)" id="hl-size">0 KB</div></div>
            <div class="guide-step" style="margin:0"><div class="card-sub">Espaço Livre na Flash</div><div style="font-size:16px;font-weight:800" id="hl-flash">-</div></div>
          </div>
          <div style="display:flex;align-items:center;justify-content:space-between;gap:12px;margin-top:14px;flex-wrap:wrap">
            <div id="sync-status" class="card-sub" role="status" aria-live="polite">Nenhuma lista sincronizada ainda.</div>
            <button id="sync-now-btn" class="btn btn-outline btn-sm" onclick="triggerSyncNow()">Sincronizar listas agora</button>
          </div>
        </div>

        <div class="card">
          <div class="card-head">
            <div>
              <div class="card-title">Listas de Bloqueio</div>
              <div class="card-sub">AdGuard DNS Filter + Malware ativados por padrão. As atualizações acontecem automaticamente em segundo plano.</div>
            </div>
            <button class="btn btn-primary btn-sm" onclick="openAdguardCatalog()">+ Buscar Mais Listas</button>
          </div>
          <div class="table-wrap">
            <table>
              <thead><tr><th>Ativa</th><th>Lista</th><th>Origem</th><th>Domínios</th><th>Status</th><th>Ação</th></tr></thead>
              <tbody id="lists-body"></tbody>
            </table>
          </div>
          <div style="margin-top:16px;padding-top:14px;border-top:1px solid var(--border)">
            <div style="font-weight:700;font-size:14px;margin-bottom:10px">Adicionar Lista Personalizada por URL</div>
            <div class="grid-2" style="margin-bottom:10px">
              <div class="field" style="margin:0"><label>Nome da Lista</label><input id="nl-name" type="text" placeholder="Ex: Minha Lista GitHub"></div>
              <div class="field" style="margin:0"><label>URL Raw (HTTPS)</label><input id="nl-url" type="url" placeholder="https://raw.githubusercontent.com/..."></div>
            </div>
            <button class="btn btn-outline btn-sm" onclick="addBlocklist()">+ Adicionar URL</button>
          </div>
        </div>

        <div class="card">
          <div class="card-head">
            <div>
              <div class="card-title">Rastreamento Nativo (Nível do Sistema Operacional)</div>
              <div class="card-sub">Bloqueie rastreadores embutidos no sistema que monitoram sites visitados, digitação e localização. Ao ativar, o bloqueio principal é imediato e a lista completa HaGeZi é baixada no sync em Hash.</div>
            </div>
          </div>
          <div id="native-grid" class="svc-grid"></div>
        </div>

        <div class="grid-2">
          <div class="card">
            <div class="card-head">
              <div><div class="card-title">Sites Bloqueados Manualmente</div><div class="card-sub">Bloqueia o site e todos os seus subdomínios</div></div>
              <span class="badge b-red" id="deny-count">0</span>
            </div>
            <div style="display:flex;gap:8px;margin-bottom:12px">
              <input id="add-deny-input" type="text" placeholder="Ex: siteindesejado.com" onkeydown="if(event.key==='Enter')addCustomRule('deny')">
              <button class="btn btn-danger" onclick="addCustomRule('deny')">Bloquear</button>
            </div>
            <div id="deny-list" style="max-height:260px;overflow-y:auto"></div>
          </div>
          <div class="card">
            <div class="card-head">
              <div><div class="card-title">Lista de Permissão (Whitelist)</div><div class="card-sub">Sempre libera o site, acima de qualquer lista ou filtro</div></div>
              <span class="badge b-ok" id="allow-count">0</span>
            </div>
            <div style="display:flex;gap:8px;margin-bottom:12px">
              <input id="add-allow-input" type="text" placeholder="Ex: siteconfiavel.com" onkeydown="if(event.key==='Enter')addCustomRule('allow')">
              <button class="btn btn-success" onclick="addCustomRule('allow')">Liberar</button>
            </div>
            <div id="allow-list" style="max-height:260px;overflow-y:auto"></div>
          </div>
        </div>
      </section>

      <!-- ==================== TAB: REGISTROS ==================== -->
      <section id="tab-querylog" class="hidden">
        <div class="page-head">
          <div>
            <div class="page-title">Registros de Consultas &amp; Bloqueados</div>
            <div class="page-sub">Acompanhe em tempo real cada acesso da casa e libere ou bloqueie com 1 clique</div>
          </div>
          <button class="btn btn-outline btn-sm" onclick="loadQueryLog()">Atualizar</button>
        </div>

        <div class="card">
          <div class="card-head">
            <div class="subtabs">
              <button id="st-all" class="subtab active" onclick="setLogView('all')">Todas Consultas</button>
              <button id="st-blk" class="subtab" onclick="setLogView('blocked')">Todos os Bloqueados (<span id="blk-cnt-badge">0</span>)</button>
            </div>
            <div style="display:flex;gap:8px;flex-wrap:wrap;align-items:center">
              <select id="ql-reason" style="width:auto;padding:7px 10px" onchange="renderQueryLog()">
                <option value="all">Todos os motivos</option>
                <option value="1">Lista Hash</option>
                <option value="6">Rastreamento Nativo</option>
                <option value="7">Categoria</option>
                <option value="3">App / Jogo</option>
                <option value="9">Horário de Pausa</option>
                <option value="8">YouTube Restrito / SafeSearch</option>
                <option value="2">Manual</option>
              </select>
              <input id="ql-search" type="text" placeholder="Buscar domínio, aparelho ou IP..." style="width:220px;padding:7px 11px" oninput="renderQueryLog()">
            </div>
          </div>

          <div class="table-wrap desktop-log-table">
            <table>
              <thead><tr><th>Horário</th><th>Status / Motivo</th><th>Domínio</th><th>Tipo</th><th>Aparelho / IP</th><th>Tempo</th><th>Ação</th></tr></thead>
              <tbody id="ql-body"></tbody>
            </table>
          </div>
          <div id="ql-mobile" class="log-cards-mobile"></div>
        </div>
      </section>

      <!-- ==================== TAB: DISPOSITIVOS ==================== -->
      <section id="tab-devices" class="hidden">
        <div class="page-head">
          <div>
            <div class="page-title">Dispositivos da Casa</div>
            <div class="page-sub">Aparelhos protegidos pelo AdBlock-ESP32 — nomes detectados automaticamente na rede ou editados por você</div>
          </div>
          <button class="btn btn-outline btn-sm" onclick="loadDashboard()">Atualizar</button>
        </div>
        <div id="devices-grid" class="dev-grid"></div>
      </section>

      <!-- ==================== TAB: CONFIGURAÇÕES ==================== -->
      <section id="tab-settings" class="hidden">
        <div class="page-head">
          <div>
            <div class="page-title">Configurações</div>
            <div class="page-sub">DNS privado (DoH), rede Wi-Fi, segurança contra vizinhos, retenção e guia de instalação</div>
          </div>
        </div>

        <div style="margin-bottom:18px">
          <div class="subtabs">
            <button id="cs-dns" class="subtab active" onclick="setCfgSub('dns')">DNS &amp; Privacidade (DoH)</button>
            <button id="cs-net" class="subtab" onclick="setCfgSub('net')">Rede &amp; Anti-Vizinhos</button>
            <button id="cs-data" class="subtab" onclick="setCfgSub('data')">Dados &amp; Retenção</button>
            <button id="cs-sys" class="subtab" onclick="setCfgSub('sys')">Conta &amp; Sistema</button>
            <button id="cs-guide" class="subtab" onclick="setCfgSub('guide')">Como Configurar</button>
          </div>
        </div>

        <!-- Sub: DNS & DoH -->
        <div id="cfg-dns" class="card">
          <div class="card-head">
            <div>
              <div class="card-title">DNS Privado sobre HTTPS (DoH)</div>
              <div class="card-sub">Envia suas consultas DNS criptografadas para que sua operadora de internet não veja os sites acessados</div>
            </div>
          </div>
          <div class="field">
            <label>Modo de Privacidade DNS</label>
            <select id="set-upmode" onchange="toggleUpstreamModeUi()">
              <option value="0">DNS sobre HTTPS (DoH) — Privado / Criptografado (Recomendado)</option>
              <option value="1">DNS UDP Tradicional (Porta 53) — Sem criptografia</option>
            </select>
          </div>
          <div id="doh-box">
            <div class="field">
              <label>Provedor DoH Pré-configurado</label>
              <select onchange="applyDohPreset(this.value)">
                <option value="">-- Escolher provedor --</option>
                <option value="https://cloudflare-dns.com/dns-query|https://unfiltered.adguard-dns.com/dns-query">Cloudflare DoH + AdGuard sem filtragem</option>
                <option value="https://cloudflare-dns.com/dns-query|https://dns.google/dns-query">Cloudflare DoH + Google Backup</option>
                <option value="https://dns.google/dns-query|https://cloudflare-dns.com/dns-query">Google DoH + Cloudflare</option>
                <option value="https://dns.google/dns-query|https://unfiltered.adguard-dns.com/dns-query">Google DoH + AdGuard sem filtragem</option>
              </select>
            </div>
            <div class="grid-2" style="margin-bottom:0">
              <div class="field"><label>URL DoH Primária (Personalizável)</label><input id="set-doh1" type="url" placeholder="https://dns.google/dns-query"></div>
              <div class="field"><label>URL DoH Secundária (Backup)</label><input id="set-doh2" type="url" placeholder="https://unfiltered.adguard-dns.com/dns-query"></div>
            </div>
          </div>

          <div style="display:flex;justify-content:space-between;align-items:center;margin:10px 0">
            <div><strong>Cache DNS rápido na RAM</strong><div class="card-sub">Responde sites frequentes em menos de 1 ms</div></div>
            <label class="switch"><input type="checkbox" id="set-cache"><span class="slider"></span></label>
          </div>
          <div style="display:flex;justify-content:space-between;align-items:center;margin:10px 0">
            <div><strong>Usar resposta IPv6 vazia para domínios bloqueados</strong><div class="card-sub">Controla respostas AAAA; o filtro de consultas DNS por IPv6 é independente desta opção.</div></div>
            <label class="switch"><input type="checkbox" id="set-ipv6"><span class="slider"></span></label>
          </div>

          <details class="adv">
            <summary>Opções Avançadas (Bootstrap DNS &amp; Modo de Resposta) &#9662;</summary>
            <div class="grid-2" style="margin-bottom:10px">
              <div class="field" style="margin:0"><label>DNS UDP / Bootstrap 1</label><input id="set-up1" type="text"><small>Usado pelo ESP32 para localizar o servidor DoH e GitHub</small></div>
              <div class="field" style="margin:0"><label>DNS UDP / Bootstrap 2</label><input id="set-up2" type="text"></div>
            </div>
            <div class="field" style="margin:0">
              <label>Resposta para domínios bloqueados</label>
              <select id="set-bmode">
                <option value="0">IP Nulo (0.0.0.0 / ::) — Padrão AdGuard (Mais rápido)</option>
                <option value="1">NXDOMAIN (Domínio inexistente)</option>
              </select>
            </div>
          </details>

          <div style="display:flex;gap:10px;flex-wrap:wrap;margin-top:14px">
            <button class="btn btn-primary" onclick="saveDnsSettings()">Salvar Configurações DNS</button>
            <button class="btn btn-outline" onclick="clearDnsCache()">Limpar Cache DNS</button>
          </div>
        </div>

        <!-- Sub: Rede & Anti-Vizinhos -->
        <div id="cfg-net" class="hidden">
          <div class="grid-2">
            <div class="card">
              <div class="card-head">
                <div><div class="card-title">Wi-Fi da Casa &amp; IP Fixo</div><div class="card-sub">Conexão do AdBlock-ESP32 ao seu roteador</div></div>
                <button class="btn btn-outline btn-sm" onclick="scanWifi('set-wifi-list','set-ssid')">Escanear</button>
              </div>
              <div id="set-wifi-list" class="wifi-list hidden"></div>
              <div class="grid-2" style="gap:10px;margin-bottom:10px">
                <div class="field" style="margin:0"><label>SSID Wi-Fi</label><input id="set-ssid" type="text"></div>
                <div class="field" style="margin:0"><label>Nova Senha Wi-Fi</label><input id="set-wpass" type="password" placeholder="Vazio = manter atual"></div>
              </div>
              <div class="field">
                <label>Nome local (mDNS)</label>
                <input id="set-host" type="text" placeholder="adblock-esp32">
                <small>Na mesma rede, abra pelo IP do painel; se o endereço .local não funcionar no Windows, use o IP.</small>
              </div>
              <div style="display:flex;justify-content:space-between;align-items:center;margin-bottom:10px">
                <div><strong>IP Fixo (Recomendado)</strong><div class="card-sub">Mantém o mesmo endereço DNS 24/7</div></div>
                <label class="switch"><input type="checkbox" id="set-static" onchange="toggleStaticFields('set-static','set-static-box')"><span class="slider"></span></label>
              </div>
              <div id="set-static-box" class="hidden">
                <div class="grid-3" style="gap:8px;margin-bottom:12px">
                  <div class="field" style="margin:0"><label>IP Fixo</label><input id="set-ip" type="text"></div>
                  <div class="field" style="margin:0"><label>Gateway</label><input id="set-gw" type="text"></div>
                  <div class="field" style="margin:0"><label>Máscara</label><input id="set-sn" type="text"></div>
                </div>
              </div>
              <button class="btn btn-primary" onclick="confirmAction('Salvar rede e reiniciar?','O AdBlock-ESP32 será reiniciado para aplicar as novas configurações de rede.',saveNetworkSettings)">Salvar Rede e Reiniciar</button>
            </div>

            <div class="card">
              <div class="card-head">
                <div>
                  <div class="card-title">Segurança do Wi-Fi do ESP32 (Anti-Vizinhos)</div>
                  <div class="card-sub">Enquanto conectado ao seu roteador, o Wi-Fi próprio do ESP32 fica <strong>100% desligado</strong>. Configure abaixo para proteger o modo de recuperação.</div>
                </div>
              </div>
              <div class="field"><label>Nome da rede AP do ESP32</label><input id="set-apssid" type="text" placeholder="Ex: AdBlock-ESP32-Privado"></div>
              <div class="field"><label>Senha WPA2 do AP (mín. 8 caracteres)</label><input id="set-appass" type="password" placeholder="Vazio = manter atual"></div>
              <div style="display:flex;justify-content:space-between;align-items:center;margin-bottom:12px">
                <div><strong>Ocultar SSID (Rede Oculta)</strong><div class="card-sub">Vizinhos não enxergam a rede ao buscar Wi-Fi</div></div>
                <label class="switch"><input type="checkbox" id="set-aphidden"><span class="slider"></span></label>
              </div>
              <div style="display:flex;justify-content:space-between;align-items:center;margin-bottom:14px">
                <div><strong>AP de Recuperação se roteador cair</strong><div class="card-sub">Também ajuda se um reset do roteador deixar o IP fixo incompatível. Desative para exigir reset pelo botão BOOT.</div></div>
                <label class="switch"><input type="checkbox" id="set-aprec"><span class="slider"></span></label>
              </div>
              <button class="btn btn-primary" onclick="saveApSecurity()">Salvar Segurança do AP</button>
            </div>
          </div>
        </div>

        <!-- Sub: Dados & Retenção -->
        <div id="cfg-data" class="card hidden">
          <div class="card-head">
            <div>
              <div class="card-title">Retenção de Dados &amp; Estatísticas</div>
              <div class="card-sub">O histórico ocupa tamanho fixo na Flash (~1,3 KB) e nunca lota o ESP32. Escolha quantos dias deseja manter:</div>
            </div>
          </div>
          <div class="field" style="max-width:340px">
            <label>Período de Retenção</label>
            <select id="set-retention">
              <option value="1">24 horas (1 dia)</option>
              <option value="7">7 dias (1 semana)</option>
              <option value="14">14 dias (2 semanas)</option>
              <option value="30">30 dias (1 mês)</option>
              <option value="60">60 dias (2 meses)</option>
              <option value="90">90 dias (3 meses)</option>
            </select>
          </div>
          <div style="display:flex;gap:10px;flex-wrap:wrap">
            <button class="btn btn-primary" onclick="saveRetention()">Salvar Retenção</button>
            <button class="btn btn-danger" onclick="confirmAction('Zerar estatísticas?','Isso apagará contadores, gráficos e histórico de consultas.',resetStats)">Zerar Estatísticas</button>
          </div>
        </div>

        <!-- Sub: Conta & Sistema -->
        <div id="cfg-sys" class="card hidden">
          <div class="card-head"><div class="card-title">Conta Administrador &amp; Sistema</div></div>
          <div class="grid-2" style="max-width:580px;margin-bottom:14px">
            <div class="field" style="margin:0"><label>Usuário Admin</label><input id="set-auser" type="text"></div>
            <div class="field" style="margin:0"><label>Nova Senha (mín. 4 caracteres)</label><input id="set-apass" type="password" placeholder="Digite a nova senha"></div>
          </div>
          <button class="btn btn-primary" onclick="saveAccountSettings()">Atualizar Login</button>
          <hr style="border:none;border-top:1px solid var(--border);margin:20px 0">
          <p class="card-sub" style="margin-bottom:14px">Dica física: segurar o botão <strong>BOOT</strong> na placa ESP32 por 5 segundos restaura o padrão de fábrica.</p>
          <div style="display:flex;gap:10px;flex-wrap:wrap">
            <button class="btn btn-outline" onclick="confirmAction('Reiniciar AdBlock-ESP32?','O DNS ficará fora por ~4 segundos enquanto o ESP32 reinicia.',rebootDevice)">Reiniciar ESP32</button>
            <button class="btn btn-danger" onclick="confirmAction('Reset de Fábrica?','ATENÇÃO: Apagará conta, Wi-Fi, listas e todas as configurações!',factoryReset)">Reset de Fábrica</button>
          </div>
        </div>

        <div id="ota-card" class="card hidden">
          <div class="card-head">
            <div>
              <div class="card-title">Atualização do Sistema (OTA)</div>
              <div class="card-sub">Envie o arquivo .bin compilado para ESP32-S3 N16R8. A versão atual fica preservada até a nova iniciar corretamente.</div>
            </div>
          </div>
          <div class="field">
            <label for="ota-file">Firmware AdBlock-ESP32 (.bin)</label>
            <input id="ota-file" type="file" accept=".bin,application/octet-stream">
          </div>
          <progress id="ota-progress" class="hidden" max="100" value="0" style="width:100%;height:12px;margin-bottom:10px"></progress>
          <div id="ota-reboot-panel" class="hidden" role="status" aria-live="polite" style="display:flex;align-items:center;justify-content:space-between;gap:12px;flex-wrap:wrap;padding:12px;border:1px solid var(--border);border-left:4px solid var(--primary);border-radius:6px;margin-bottom:10px">
            <div style="min-width:0">
              <div id="ota-reboot-title" style="font-weight:700">Reiniciando ESP32</div>
              <div id="ota-reboot-detail" class="card-sub">Firmware validado. Aguarde a placa iniciar; não desligue a alimentação.</div>
            </div>
            <span id="ota-reboot-countdown" class="badge b-ok" style="flex-shrink:0">60 s</span>
          </div>
          <div style="display:flex;gap:10px;align-items:center;flex-wrap:wrap">
            <button id="ota-upload-btn" class="btn btn-primary" onclick="confirmAction('Atualizar firmware?','Não desligue a placa durante o envio. Ela reiniciará ao concluir.',uploadFirmware)">Enviar e Atualizar</button>
            <span id="ota-status" class="card-sub" role="status" aria-live="polite">Escolha o .bin N16R8 gerado pelo build do projeto.</span>
          </div>
        </div>

        <!-- Sub: Como Configurar -->
        <div id="cfg-guide" class="card hidden">
          <div class="card-head">
            <div>
              <div class="card-title">Como Ativar o AdBlock-ESP32 na Sua Casa (Porta 53)</div>
              <div class="card-sub">Basta apontar o DNS do roteador ou dos seus dispositivos para o IP abaixo</div>
            </div>
            <button class="btn btn-primary btn-sm" onclick="copyDnsIp()">Copiar IP: <span id="gd-ip-badge">...</span></button>
          </div>
          <div class="guide-step">
            <h4>1. No Roteador (Recomendado — Protege toda a casa + PC no cabo de rede)</h4>
            <p style="font-size:13.5px">Abra o painel do roteador &rarr; vá em <strong>DHCP / LAN / DNS</strong> &rarr; coloque <span class="code-pill gd-ip"></span> como <strong>DNS Primário</strong> e deixe o Secundário vazio (ou igual). Isso configura os aparelhos que recebem DNS pelo DHCP do roteador, inclusive PCs no cabo. O ESP32 não consegue alterar o DNS do roteador ou do PC sozinho.</p>
          </div>
          <div class="guide-step">
            <h4>2. Windows 10 / 11 (PC com Cabo de Rede ou Wi-Fi)</h4>
            <p style="font-size:13.5px"><strong>Configurações &rarr; Rede e Internet &rarr; Ethernet &rarr; Atribuição de servidor DNS &rarr; Editar &rarr; Manual &rarr; IPv4</strong>. Informe <span class="code-pill gd-ip"></span> como DNS preferencial e deixe o alternativo vazio. No Chrome/Edge, desative <strong>Usar DNS seguro</strong> ou selecione o provedor do sistema. Depois, no Prompt de Comando, execute <code>ipconfig /flushdns</code>. Painel: <span class="code-pill gd-url"></span>.</p>
          </div>
          <div class="guide-step">
            <h4>3. Android (Celular / Tablet / TV Box)</h4>
            <p style="font-size:13.5px"><strong>Configurações &rarr; Wi-Fi</strong> &rarr; engrenagem da rede &rarr; <strong>IP: Estático</strong> &rarr; altere apenas <strong>DNS 1</strong> para <span class="code-pill gd-ip"></span>.</p>
          </div>
          <div class="guide-step">
            <h4>4. iPhone / iPad (iOS)</h4>
            <p style="font-size:13.5px"><strong>Ajustes &rarr; Wi-Fi</strong> &rarr; ícone <strong>(i)</strong> &rarr; <strong>Configurar DNS &rarr; Manual</strong> &rarr; adicione <span class="code-pill gd-ip"></span>.</p>
          </div>
          <div class="guide-step">
            <h4>5. Smart TVs (Samsung, LG, Roku, Android TV)</h4>
            <p style="font-size:13.5px">Em <strong>Rede &rarr; Configurações de IP &rarr; DNS Manual</strong>, informe <span class="code-pill gd-ip"></span>.</p>
          </div>
        </div>
      </section>
    </main>
  </div>

  <!-- Mobile Bottom Navigation -->
  <nav class="bottom-nav" id="bn-nav"></nav>
</div>

<!-- Modal: About AdBlock-ESP32 -->
<div id="modal-about" class="modal-bg hidden" role="dialog" aria-modal="true" aria-labelledby="about-title" onclick="if(event.target===this)closeAboutModal()">
  <div class="modal-box about-modal-box">
    <div class="doh-modal-head">
      <div><div class="modal-title" id="about-title">Sobre o AdBlock-ESP32</div><div class="modal-sub">Proteção DNS local para a rede da sua casa.</div></div>
      <button class="btn btn-outline btn-sm doh-modal-close" type="button" onclick="closeAboutModal()">Fechar</button>
    </div>
    <p class="about-modal-description">O AdBlock-ESP32 funciona como servidor DNS da rede. Ele consulta listas de bloqueio para filtrar domínios conhecidos de anúncios, rastreadores e ameaças antes de responder aos dispositivos.</p>
    <div class="about-modal-grid">
      <div><strong>Privacidade</strong><span>Suporte a DNS sobre HTTPS (DoH) para consultas criptografadas.</span></div>
      <div><strong>Controle</strong><span>Listas configuráveis, exceções e recursos de controle parental.</span></div>
      <div><strong>Desempenho</strong><span>Cache DNS em RAM para acelerar respostas repetidas.</span></div>
      <div><strong>Monitoramento</strong><span>Estatísticas, registros e diagnóstico do DNS e do dispositivo.</span></div>
    </div>
    <p class="about-modal-note">A filtragem acontece nas consultas DNS; o tráfego dos sites continua seguindo o roteamento normal do seu roteador.</p>
  </div>
</div>

<!-- Modal: DoH diagnostics (top-layer overlay stays above desktop and mobile navigation) -->
<div id="modal-doh-diagnostics" class="modal-bg hidden" role="dialog" aria-modal="true" aria-labelledby="doh-diagnostics-title" onclick="if(event.target===this)closeDohDiagnostics()">
  <div class="modal-box wide doh-modal-box">
    <div class="doh-modal-head">
      <div><div class="modal-title" id="doh-diagnostics-title">Diagnóstico DoH e latência</div><div class="modal-sub">Estatísticas reais coletadas pelo ESP32 desde a inicialização.</div></div>
      <button id="doh-diagnostics-close" class="btn btn-outline btn-sm doh-modal-close" type="button" onclick="closeDohDiagnostics()">Fechar</button>
    </div>
    <div class="doh-modal-body">
      <section class="doh-modal-panel" aria-label="Saúde e provedores DoH">
        <div class="doh-diagnostics">
          <div id="doh-health-title" class="doh-health-title">Saúde do DNS criptografado</div>
          <div id="doh-provider-diagnostics" class="card-sub doh-provider-diagnostics">Primário/backup: aguardando consultas.</div>
          <div class="doh-usage-row"><span id="sys-doh">DoH: aguardando</span><span id="sys-cache-sub">Cache RAM: aguardando</span></div>
          <button class="btn btn-outline btn-sm" onclick="downloadDohDiagnostics()">Baixar log DoH</button>
        </div>
      </section>
      <section class="doh-modal-panel" aria-label="Latência média por tipo de resposta">
        <div class="doh-latencies">
          <div class="card-title">Latência por resposta</div>
          <div class="latency-mini-grid">
            <div><span>Filtro</span><strong id="lat-filter">—</strong><small id="lat-filter-count">0 consultas</small></div>
            <div><span>Cache</span><strong id="lat-cache">—</strong><small id="lat-cache-count">0 consultas</small></div>
            <div><span>DoH</span><strong id="lat-doh">—</strong><small id="lat-doh-count">0 consultas</small></div>
            <div><span>DNS UDP</span><strong id="lat-udp">—</strong><small id="lat-udp-count">0 consultas</small></div>
          </div>
        </div>
      </section>
    </div>
  </div>
</div>

<!-- Modal: AdGuard Home Official Filter Catalog -->
<div id="modal-catalog" class="modal-bg hidden" onclick="if(event.target===this)closeCatalogModal()">
  <div class="modal-box wide">
    <div class="modal-title">Catálogo Oficial de Listas (AdGuard Home)</div>
    <div class="modal-sub">Escolha entre mais de 60 listas oficiais mantidas pelo AdGuard HostlistsRegistry e adicione ao motor de Hash em 1 clique</div>
    <div style="display:flex;gap:8px;margin-bottom:12px;flex-wrap:wrap">
      <input id="cat-search" type="text" placeholder="Buscar lista (ex: OISD, HaGeZi, StevenBlack, Malware, Brasil)..." style="flex:1;min-width:200px" oninput="renderCatalogItems()">
      <select id="cat-tag" style="width:auto" onchange="renderCatalogItems()">
        <option value="all">Todas categorias</option>
        <option value="general">Geral (Anúncios)</option>
        <option value="security">Segurança / Malware</option>
        <option value="regional">Regional / Idiomas</option>
        <option value="other">Outros</option>
      </select>
    </div>
    <div id="cat-list" class="cat-list">
      <div style="padding:24px;text-align:center;color:var(--muted)">Carregando catálogo oficial do AdGuard Home...</div>
    </div>
    <div class="modal-actions">
      <button class="btn btn-outline" onclick="closeCatalogModal()">Fechar</button>
    </div>
  </div>
</div>

<!-- Modal: Rename Device & Pick Icon -->
<div id="modal-device" class="modal-bg hidden" onclick="if(event.target===this)closeDeviceModal()">
  <div class="modal-box">
    <div class="modal-title">Editar Dispositivo</div>
    <div class="modal-sub" id="md-ip-sub">IP: 192.168.1.x</div>
    <div class="field">
      <label>Nome do Aparelho</label>
      <input id="md-name" type="text" placeholder="Ex: Galaxy A16, PC Escritório, TV Sala">
    </div>
    <div class="field">
      <label>Tipo de Dispositivo (Ícone)</label>
      <div class="icon-picker" id="md-icons"></div>
    </div>
    <div class="modal-actions">
      <button class="btn btn-outline" onclick="closeDeviceModal()">Cancelar</button>
      <button class="btn btn-primary" onclick="saveDeviceModal()">Salvar Dispositivo</button>
    </div>
  </div>
</div>

<!-- Modal: Confirm Action -->
<div id="modal-confirm" class="modal-bg hidden" onclick="if(event.target===this)closeConfirmModal()">
  <div class="modal-box">
    <div class="modal-title" id="mc-title">Confirmar ação</div>
    <div class="modal-sub" id="mc-desc"></div>
    <div class="modal-actions">
      <button class="btn btn-outline" onclick="closeConfirmModal()">Cancelar</button>
      <button id="mc-ok" class="btn btn-primary">Confirmar</button>
    </div>
  </div>
</div>

<div id="toast"></div>

<script src="/app.js?v=1" defer></script>
<footer style="text-align:center;color:var(--muted);font-size:12px;padding:12px 16px 20px;border-top:1px solid var(--border);margin-top:24px">AdBlock-ESP32 <span id="footer-version">versão</span></footer>
</body>
</html>)rawliteral";
