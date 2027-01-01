#pragma once
#include <Arduino.h>

static const char WEB_UI_THEME_CSS[] PROGMEM = R"ui_theme(
:root{
  color-scheme:dark;
  --bg:#101a20;
  --surface:#17242b;
  --surface-2:#0d151a;
  --border:#293a43;
  --border-strong:#354a54;
  --primary:#51d3ad;
  --primary-light:#72e2c3;
  --primary-soft:#173d37;
  --primary-hover:#75e2c2;
  --text:#edf4f5;
  --muted:#92a4ab;
  --danger:#f18480;
  --danger-soft:#3d292c;
  --success:#51d3ad;
  --success-soft:#173b35;
  --warn:#e8bd6c;
  --warn-soft:#382f20;
  --purple:#b6a7f5;
  --purple-soft:#302c43;
  --sidebar-w:248px;
  --radius:14px;
  --shadow:0 12px 34px rgba(0,0,0,.16);
}
body{background:var(--bg);color:var(--text)}
.sidebar{width:var(--sidebar-w);padding:18px 13px 14px;background:#0d151a;border-color:#1f3038;box-shadow:6px 0 22px rgba(0,0,0,.12)}
.sb-brand{height:66px;min-height:66px;flex-direction:row;justify-content:flex-start;gap:10px;padding:4px 10px 12px;margin:0 1px 12px;border-color:#1f3038}
.sb-brand img.sb-brand-mark,.sb-brand-mark{width:38px;height:38px;max-width:38px;object-fit:contain;background:transparent;border:0;border-radius:10px;padding:0;filter:none}
.sb-brand-copy{min-width:0;display:flex;flex-direction:column;align-items:flex-start;gap:2px}
.sb-brand-name{font-size:16px;line-height:1.15;font-weight:760;letter-spacing:-.2px;color:var(--text)}
.sb-brand-caption{font-size:10px;color:var(--muted);font-weight:500}
.sb-nav{flex:1 1 auto;margin:0 -4px;gap:4px;overflow-y:auto}
.sb-item{min-height:43px;padding:10px 12px;gap:11px;border:0;border-radius:9px;color:#a6b7bd;font-size:12px;font-weight:520;transition:background .15s,color .15s}
.sb-item:hover{background:#17272d;color:var(--text)}
.sb-item.active{background:#173b36;color:#71e2c1;font-weight:670}
.sb-item.active:before{left:0;width:3px;background:var(--primary);border-radius:0 3px 3px 0}
.sb-item svg{width:19px;height:19px}
.sb-divider{margin:14px 11px 5px;border-color:#263840}
.sb-foot{position:relative;z-index:1;padding:10px 4px 0;border-color:#1f3038}
.sb-ip-box{padding:9px 10px;border:1px solid #263841;border-radius:10px;background:#121e24;cursor:pointer}
.sidebar-chip-art{height:130px;flex-basis:130px;opacity:.28}
.sidebar-chip-art svg{max-width:205px;height:130px}
.main-area{margin-left:var(--sidebar-w)}
.topbar{min-height:59px;padding:9px 30px;border-color:#23343c;background:#111c22ee;backdrop-filter:blur(12px)}
.topbar-network{font-size:11px}
.topbar-item svg{color:#79b9f8}
.container{max-width:1450px;padding:24px 32px 64px}
.page-head{margin-bottom:21px}
.page-title{font-size:25px;line-height:1.2;letter-spacing:-.45px;font-weight:740}
.page-sub{font-size:11px;color:var(--muted);margin-top:6px}
.hero-card{min-height:116px;margin-bottom:14px;padding:19px 21px;border:1px solid #2f4849;border-radius:14px;background:linear-gradient(105deg,#16332e,#17272b 72%);box-shadow:none}
.hero-card.paused{background:linear-gradient(105deg,#392e20,#25272a 72%);border-color:#5d4b2d}
.hero-card.off{background:linear-gradient(105deg,#3d292c,#24272a 72%);border-color:#624044}
.hero-card:after{opacity:.17}
.hero-shield{width:48px;height:48px;flex-basis:48px;border-radius:13px;background:#25473f;color:#67d7b7}
.hero-left{gap:13px}
.hero-title{font-size:18px;letter-spacing:-.25px}
.hero-sub{font-size:11px;color:#a2b5b9}
.hero-actions{gap:7px}
.hero-actions .btn{height:34px;padding:7px 11px;font-size:10px}
.hero-actions select{max-width:190px;padding:7px 10px!important;font-size:10px!important}
.system-online{font-size:10px}
.dashboard-kpis{gap:11px;margin-bottom:14px}
.dashboard-kpis .card{min-height:130px;padding:14px;border-radius:13px;background:var(--surface);border-color:var(--border);box-shadow:none}
.dashboard-kpis .kpi-top{margin-bottom:7px}
.dashboard-kpis .kpi-icon{width:31px;height:31px;border-radius:9px}
.dashboard-kpis .kpi-icon svg{width:18px;height:18px}
.dashboard-kpis .kpi-label{font-size:10px;color:#a9bbc0}
.dashboard-kpis .kpi-val{font-size:24px;letter-spacing:-.45px;margin-top:7px}
.dashboard-kpis .kpi-sub{font-size:9px;color:#82969d}
.kpi-rate-card{grid-template-columns:1fr auto;column-gap:7px;align-content:center}
.kpi-rate-card .kpi-top{grid-column:1/-1;grid-row:1;margin:0 0 6px}
.kpi-rate-card .rate-ring{grid-column:1;grid-row:2;width:62px;height:62px}
.kpi-rate-card .rate-ring:before{inset:6px}
.kpi-rate-card .rate-ring span{font-size:13px}
.kpi-rate-card .kpi-sub{grid-column:2;grid-row:2;align-self:center;font-size:9px}
.mini-spark{opacity:.8}
.dashboard-activity-grid{gap:13px;margin-top:0;margin-bottom:13px}
.dashboard-activity-grid>.card,.dashboard-bottom-grid>.card,.card{border:1px solid var(--border);border-radius:var(--radius);background:var(--surface);box-shadow:none}
.dashboard-activity-grid>.card{min-width:0}
.dashboard-activity-grid>.activity-card{padding:16px 18px 8px}
.card-head{margin-bottom:12px}
.card-title{font-size:12px;letter-spacing:-.1px}
.card-sub{font-size:10px;color:var(--muted)}
.chart-controls{gap:7px}
.chart-period{padding:5px 8px;font-size:9px}
.chart-legend{font-size:9px}
.chart-box.chart-line{height:165px}
.chart-axis{font-size:9px}
.doh-overview-card{padding:16px;gap:10px}
.doh-health-card{padding:10px;border-radius:10px}
.doh-summary-copy strong{font-size:10px}
.doh-summary-copy .card-sub{font-size:9px}
.doh-provider-row{font-size:9px}
.doh-diagnostics-trigger{padding:9px 10px;font-size:9px}
.dashboard-bottom-grid{gap:13px}
.dashboard-bottom-grid>.card{padding:15px}
.resource-gauges{gap:8px}
.resource-gauge strong{font-size:10px}
.resource-gauge small{font-size:9px}
.network-list>div{padding:8px 0;font-size:9px}
.network-list>div svg{width:15px;height:15px}
.network-list strong{font-size:9px}
.hash-total{font-size:22px}
.card:hover{border-color:#354d56}
.btn{border-radius:8px;font-size:11px}
.btn-primary{background:#51d3ad;color:#09221c;box-shadow:none}
.btn-primary:hover{background:#72e2c3;filter:none}
.btn-outline{background:transparent;color:#87ddc3;border-color:#354a54}
.btn-outline:hover{background:#1a302f}
.btn-danger{border-color:#604044}
.subtabs{background:#111c22;border-color:var(--border);border-radius:9px}
.subtab{font-size:10px;border-radius:7px}
.subtab.active{background:#1b3d37;color:#7be1c2}
.field input,.field select,.field textarea,input[type=text],input[type=password],input[type=number],input[type=url],select,textarea{background:#111c22;border-color:#34464e;color:var(--text);border-radius:8px}
input:focus,select:focus,textarea:focus{border-color:var(--primary);box-shadow:0 0 0 3px rgba(81,211,173,.12)}
.adv{border-color:var(--border);background:#131f25;border-radius:10px}
.svc-card{border-width:1px;border-radius:11px;background:#131f25}
.svc-card.privacy{background:#172b29;border-color:#31524b}
.dev-card{border-width:1px;border-radius:12px;background:var(--surface);box-shadow:none}
.table-wrap{border-color:var(--border);border-radius:10px}
table th{background:#121e24;color:#9aadb3}
table td{border-color:#293a43}
.badge{border-radius:20px}
.account-menu{border-color:var(--border);background:#17242b;box-shadow:0 16px 40px rgba(0,0,0,.35)}
.account-menu-item:hover{background:#20323a}
#tab-settings{display:grid;grid-template-columns:196px minmax(0,1fr);align-items:start;column-gap:14px;row-gap:0}
#tab-settings>.page-head{grid-column:1/-1}
#tab-settings>div:nth-child(2){grid-column:1;grid-row:2;position:sticky;top:75px;margin:0!important}
#tab-settings>div:nth-child(2)>.subtabs{width:100%;display:grid;gap:3px;padding:6px}
#tab-settings>div:nth-child(2) .subtab{min-height:38px;padding:8px 10px;text-align:left;white-space:normal}
#tab-settings>#cfg-dns,#tab-settings>#cfg-net,#tab-settings>#cfg-data,#tab-settings>#cfg-sys,#tab-settings>#cfg-guide,#tab-settings>#ota-card{grid-column:2;grid-row:2;min-width:0}
#tab-settings>#cfg-net>.grid-2{gap:12px}
#tab-settings .card{padding:17px}
.activity-svg,.chart-box svg{max-width:100%}
@media(max-width:1240px){.container{padding-left:24px;padding-right:24px}.dashboard-kpis{grid-template-columns:repeat(3,minmax(0,1fr))}}
@media(max-width:1050px){#tab-settings{grid-template-columns:1fr;row-gap:12px}#tab-settings>.page-head{grid-column:1}#tab-settings>div:nth-child(2){grid-column:1;grid-row:auto;position:static}#tab-settings>div:nth-child(2)>.subtabs{display:flex;width:100%;overflow-x:auto;flex-wrap:nowrap}#tab-settings>div:nth-child(2) .subtab{white-space:nowrap;text-align:center}#tab-settings>#cfg-dns,#tab-settings>#cfg-net,#tab-settings>#cfg-data,#tab-settings>#cfg-sys,#tab-settings>#cfg-guide,#tab-settings>#ota-card{grid-column:1;grid-row:auto}}
@media(max-width:900px){.sidebar{display:none}.main-area{margin-left:0}.container{padding:17px 18px 82px}.mobile-bar{background:#0d151a;border-color:#23343c}.bottom-nav{background:#0d151a;border-color:#293a43}.bn-item{color:#91a4ab}.bn-item.active{color:#68dbbb}.dashboard-kpis{grid-template-columns:repeat(3,minmax(0,1fr))}.dashboard-bottom-grid{grid-template-columns:repeat(2,minmax(0,1fr))}}
@media(max-width:680px){.container{padding:15px 13px 82px}.page-title{font-size:22px}.hero-card{min-height:0;padding:15px;gap:12px}.hero-card:after{display:none}.hero-shield{width:39px;height:39px;flex-basis:39px}.hero-title{font-size:16px}.hero-actions{width:100%;justify-content:flex-start}.hero-actions select{flex:1;max-width:none}.dashboard-kpis{grid-template-columns:repeat(2,minmax(0,1fr));gap:8px}.dashboard-kpis .card{min-height:120px;padding:12px}.dashboard-kpis .kpi-val{font-size:22px}.dashboard-kpis .kpi-icon{width:28px;height:28px}.dashboard-activity-grid{grid-template-columns:1fr}.dashboard-activity-grid>.card{height:auto}.chart-box.chart-line{height:160px}.dashboard-bottom-grid{grid-template-columns:1fr}.subtabs{max-width:100%}.grid-2,.grid-3{grid-template-columns:1fr!important}.dev-grid{grid-template-columns:1fr}.table-wrap{overflow-x:auto}}
@media(max-width:420px){.dashboard-kpis{grid-template-columns:1fr}.dashboard-kpis .card{min-height:102px}.dashboard-kpis .kpi-top{display:flex;align-items:center;gap:8px}.dashboard-kpis .kpi-val{margin-top:4px}.dashboard-kpis .kpi-icon{width:27px;height:27px}.chart-controls{justify-content:flex-start}.chart-periods{max-width:100%;overflow-x:auto}}
@media(prefers-reduced-motion:reduce){.card,.btn,.sb-item{transition:none}}
)ui_theme";
