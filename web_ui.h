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
<style>
:root{
  color-scheme:dark;
  --bg:#0b1711;
  --surface:#14271d;
  --surface-2:#102019;
  --border:#233b2e;
  --border-strong:#2b4938;
  --primary:#24d887;
  --primary-light:#24d887;
  --primary-soft:#153b2b;
  --primary-hover:#4de5a5;
  --text:#f1f5f2;
  --muted:#91a49a;
  --danger:#f06464;
  --danger-soft:#321d20;
  --success:#24d887;
  --success-soft:#173526;
  --warn:#f0b84b;
  --warn-soft:#352b19;
  --purple:#b6a8ff;
  --purple-soft:#2d2945;
  --radius:16px;
  --shadow:0 10px 30px rgba(0,0,0,.18);
  --sidebar-w:272px;
}
*{box-sizing:border-box;margin:0;padding:0}
body{font-family:-apple-system,BlinkMacSystemFont,"Segoe UI",Roboto,Helvetica,Arial,sans-serif;background:var(--bg);color:var(--text);line-height:1.48;min-height:100vh;-webkit-font-smoothing:antialiased}
button,input,select,textarea{font-family:inherit;font-size:14px}
.hidden{display:none!important}
.mono{font-family:ui-monospace,SFMono-Regular,Menlo,Consolas,monospace;font-size:12.5px}

/* Buttons */
.btn{display:inline-flex;align-items:center;justify-content:center;gap:7px;padding:9px 16px;border-radius:11px;border:1px solid transparent;font-weight:600;cursor:pointer;transition:.16s all;white-space:nowrap}
.btn svg{width:16px;height:16px;flex-shrink:0}
.btn-primary{background:linear-gradient(135deg,#7cb982,#5c9a62);color:#fff;box-shadow:0 3px 12px rgba(90,150,96,.28)}
.btn-primary:hover{filter:brightness(1.05);transform:translateY(-1px)}
.btn-outline{background:#fff;color:var(--primary);border-color:var(--border-strong)}
.btn-outline:hover{background:var(--primary-soft)}
.btn-danger{background:var(--danger-soft);color:var(--danger);border-color:#f8c7c7}
.btn-danger:hover{background:#fad4d4}
.btn-success{background:var(--success-soft);color:var(--success);border-color:#b2e2c6}
.btn-ghost{background:transparent;color:var(--muted);padding:7px 10px}
.btn-ghost:hover{background:var(--primary-soft);color:var(--primary)}
.btn-sm{padding:6px 11px;font-size:12.5px;border-radius:9px}
.btn:disabled{opacity:.55;cursor:not-allowed;transform:none}

/* Inputs */
.field{margin-bottom:14px}
.field label{display:block;font-size:13px;font-weight:600;color:var(--text);margin-bottom:5px}
.field small{display:block;font-size:12px;color:var(--muted);margin-top:4px;line-height:1.4}
input[type=text],input[type=password],input[type=number],input[type=url],select,textarea{
  width:100%;padding:10px 13px;border:1.5px solid var(--border);border-radius:11px;background:#fff;color:var(--text);outline:none;transition:.15s border-color
}
input:focus,select:focus,textarea:focus{border-color:var(--primary-light);box-shadow:0 0 0 3px rgba(112,172,118,.2)}

/* Auth & Setup Wizard */
.auth-wrap{min-height:100vh;display:flex;align-items:center;justify-content:center;padding:20px;background:radial-gradient(circle at top right,#d5ecd7 0%,#f4faf4 55%,#ffffff 100%)}
.auth-card{width:100%;max-width:500px;background:#fff;border:1px solid var(--border);border-radius:22px;box-shadow:0 18px 45px rgba(90,150,96,.13);padding:32px}
.brand-logo-wrap{display:flex;flex-direction:column;align-items:center;text-align:center;margin-bottom:20px;gap:6px}
.brand-logo-img{height:58px;width:auto;max-width:220px;object-fit:contain}
.brand-sub{font-size:12.5px;color:var(--muted)}

.stepper{display:flex;gap:8px;margin-bottom:20px}
.step-pill{flex:1;text-align:center;padding:8px 6px;border-radius:10px;background:var(--surface-2);border:1px solid var(--border);font-size:12px;font-weight:700;color:var(--muted)}
.step-pill.active{background:var(--primary-soft);border-color:var(--primary-light);color:var(--primary)}
.step-pill.done{background:var(--success-soft);border-color:#8ed4aa;color:var(--success)}

.wifi-list{max-height:210px;overflow-y:auto;border:1.5px solid var(--border);border-radius:12px;margin-bottom:13px;background:var(--surface-2)}
.wifi-item{display:flex;align-items:center;justify-content:space-between;padding:11px 14px;border-bottom:1px solid var(--border);cursor:pointer;transition:.12s background}
.wifi-item:last-child{border-bottom:none}
.wifi-item:hover{background:var(--primary-soft)}
.wifi-item.selected{background:#cde7cf;font-weight:700}
.wifi-meta{display:flex;align-items:center;gap:8px;font-size:12px;color:var(--muted)}
.sig-bars{display:inline-flex;align-items:flex-end;gap:2px;height:14px}
.sig-bars span{width:3px;border-radius:2px;background:#cbd5e1}
.sig-bars span.on{background:var(--primary-light)}

/* App Shell: Desktop Sidebar + Mobile Bottom Nav */
.app-shell{display:flex;min-height:100vh}
.sidebar{width:var(--sidebar-w);background:var(--surface-2);border-right:1px solid var(--border);display:flex;flex-direction:column;position:fixed;top:0;bottom:0;left:0;z-index:30;padding:18px 14px}
.sb-brand{display:flex;align-items:center;justify-content:center;padding:4px 6px 16px;border-bottom:1px solid var(--border);margin-bottom:14px}
.sb-brand img{height:44px;width:auto;max-width:190px;object-fit:contain}
.sb-nav{flex:1;display:flex;flex-direction:column;gap:4px;overflow-y:auto}
.sb-item{display:flex;align-items:center;gap:11px;padding:11px 13px;border-radius:12px;font-size:14px;font-weight:600;color:var(--muted);cursor:pointer;transition:.15s all;border:none;background:transparent;width:100%;text-align:left}
.sb-item svg{width:19px;height:19px;flex-shrink:0}
.sb-item:hover{background:var(--surface-2);color:var(--primary)}
.sb-item.active{background:var(--primary-soft);color:var(--primary);font-weight:700}
.sb-foot{border-top:1px solid var(--border);padding-top:14px;margin-top:10px;display:flex;flex-direction:column;gap:8px}
.sb-ip-box{background:var(--surface-2);border:1px solid var(--border);border-radius:11px;padding:9px 11px;display:flex;align-items:center;justify-content:space-between;gap:6px;cursor:pointer;transition:.15s background}
.sb-ip-box:hover{background:var(--primary-soft)}

.main-area{flex:1;margin-left:var(--sidebar-w);min-width:0;display:flex;flex-direction:column}
.mobile-bar{display:none;background:var(--surface-2);border-bottom:1px solid var(--border);padding:10px 15px;align-items:center;justify-content:space-between;position:sticky;top:0;z-index:25}
.mobile-bar img{height:30px;width:auto;object-fit:contain}
.bottom-nav{display:none;position:sticky;bottom:0;left:0;right:0;flex-shrink:0;height:64px;height:calc(64px + env(safe-area-inset-bottom));background:var(--surface-2);border-top:1px solid var(--border);z-index:35;padding:6px 4px calc(6px + env(safe-area-inset-bottom));box-shadow:0 -4px 16px rgba(0,0,0,.18)}
.bn-item{flex:1 1 0;min-width:0;max-width:calc(100% / 6);display:flex;flex-direction:column;align-items:center;justify-content:center;gap:3px;border:none;background:transparent;color:var(--muted);font-size:10.5px;font-weight:700;padding:4px 2px;cursor:pointer;border-radius:10px}
.bn-item span{max-width:100%;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.bn-item svg{width:20px;height:20px}
.bn-item.active{color:var(--primary);background:var(--primary-soft)}

.container{max-width:1120px;width:100%;margin:0 auto;padding:24px 24px 90px}
@media(max-width:900px){
  .sidebar{display:none}
  .app-shell{flex-direction:column}
  .main-area{margin-left:0;flex:1;min-height:0;padding-bottom:0}
  .mobile-bar{display:flex}
  .bottom-nav{display:flex;order:2}
  .container{padding:16px 14px 18px}
}

/* Hero Protection Card */
.hero-card{background:linear-gradient(135deg,#e4f4e5 0%,#ffffff 62%);border:1.5px solid var(--border-strong);border-radius:20px;padding:22px 24px;box-shadow:var(--shadow);margin-bottom:20px;display:flex;align-items:center;justify-content:space-between;gap:18px;flex-wrap:wrap}
.hero-card.paused{background:linear-gradient(135deg,#fef4e0 0%,#ffffff 65%);border-color:#f3d28c}
.hero-card.off{background:linear-gradient(135deg,#fdecec 0%,#ffffff 65%);border-color:#f5bdbd}
.hero-left{display:flex;align-items:center;gap:16px;min-width:240px;flex:1}
.hero-shield{width:60px;height:60px;border-radius:16px;background:#fff;border:1.5px solid var(--border-strong);display:flex;align-items:center;justify-content:center;flex-shrink:0;box-shadow:0 6px 18px rgba(90,150,96,.16);padding:8px}
.hero-shield img{width:100%;height:100%;object-fit:contain}
.hero-title{font-size:20px;font-weight:800;color:var(--text);letter-spacing:-.3px}
.hero-sub{font-size:13.5px;color:var(--muted);margin-top:3px}
.hero-actions{display:flex;align-items:center;gap:10px;flex-wrap:wrap}

/* Grids & Cards */
.grid-4{display:grid;grid-template-columns:repeat(4,1fr);gap:15px;margin-bottom:18px}
.grid-3{display:grid;grid-template-columns:repeat(3,1fr);gap:16px;margin-bottom:18px}
.grid-2{display:grid;grid-template-columns:repeat(2,1fr);gap:16px;margin-bottom:18px}
@media(max-width:1080px){.grid-4{grid-template-columns:repeat(2,1fr)}.grid-3{grid-template-columns:1fr}}
@media(max-width:680px){.grid-4,.grid-2{grid-template-columns:1fr}}

.card{background:var(--surface);border:1px solid var(--border);border-radius:var(--radius);padding:20px;box-shadow:var(--shadow);margin-bottom:18px}
.grid-4 .card,.grid-3 .card,.grid-2 .card{margin-bottom:0}
.card-head{display:flex;align-items:flex-start;justify-content:space-between;gap:12px;margin-bottom:14px;flex-wrap:wrap}
.card-title{font-size:16px;font-weight:700;color:var(--text);display:flex;align-items:center;gap:8px}
.card-sub{font-size:12.5px;color:var(--muted);margin-top:2px;line-height:1.45}

.page-head{display:flex;align-items:center;justify-content:space-between;gap:12px;margin-bottom:18px;flex-wrap:wrap}
.page-title{font-size:22px;font-weight:800;color:var(--text);letter-spacing:-.4px}
.page-sub{font-size:13px;color:var(--muted);margin-top:2px}

/* KPI */
.kpi{position:relative;overflow:hidden;padding:18px}
.kpi-top{display:flex;align-items:center;justify-content:space-between;margin-bottom:8px}
.kpi-icon{width:34px;height:34px;border-radius:10px;background:var(--primary-soft);color:var(--primary);display:flex;align-items:center;justify-content:center}
.kpi-icon.red{background:var(--danger-soft);color:var(--danger)}
.kpi-icon.green{background:var(--success-soft);color:var(--success)}
.kpi-icon.purple{background:var(--purple-soft);color:var(--purple)}
.kpi-icon svg{width:18px;height:18px}
.kpi-label{font-size:12px;font-weight:700;color:var(--muted)}
.kpi-val{font-size:26px;font-weight:800;color:var(--text);line-height:1.15;margin-bottom:5px}
.kpi-sub{font-size:12px;color:var(--muted);display:flex;align-items:center;gap:6px;flex-wrap:wrap}

/* Badges */
.badge{display:inline-flex;align-items:center;gap:4px;padding:3px 9px;border-radius:999px;font-size:11.5px;font-weight:700;white-space:nowrap}
.b-green{background:var(--primary-soft);color:var(--primary)}
.b-ok{background:var(--success-soft);color:var(--success)}
.b-red{background:var(--danger-soft);color:var(--danger)}
.b-purple{background:var(--purple-soft);color:var(--purple)}
.b-warn{background:var(--warn-soft);color:var(--warn)}

/* Subtabs & Segmented Selector */
.subtabs{display:inline-flex;background:var(--surface-2);border:1px solid var(--border);border-radius:11px;padding:3px;gap:3px;flex-wrap:wrap}
.subtab{padding:7px 13px;border-radius:8px;font-size:13px;font-weight:700;color:var(--muted);cursor:pointer;border:none;background:transparent;transition:.15s all}
.subtab:hover{color:var(--primary)}
.subtab.active{background:var(--primary-light);color:#fff;box-shadow:0 2px 6px rgba(90,150,96,.25)}

.seg-3{display:grid;grid-template-columns:repeat(3,1fr);gap:10px;margin:12px 0}
@media(max-width:600px){.seg-3{grid-template-columns:1fr}}
.seg-opt{border:1.5px solid var(--border);border-radius:13px;padding:13px 14px;background:var(--surface-2);cursor:pointer;text-align:left;transition:.16s all}
.seg-opt:hover{border-color:var(--primary-light);background:#fff}
.seg-opt.active{border-color:var(--primary);background:var(--primary-soft);box-shadow:0 0 0 3px rgba(112,172,118,.18)}
.seg-opt-t{font-size:14px;font-weight:800;color:var(--text)}
.seg-opt-d{font-size:12px;color:var(--muted);margin-top:3px}

/* Chart */
.chart-box{width:100%;height:190px;display:flex;align-items:flex-end;gap:4px;padding:14px 4px 4px;border-bottom:1px solid var(--border)}
.bar-col{flex:1;height:100%;display:flex;flex-direction:column;justify-content:flex-end;align-items:center;gap:1px;position:relative}
.bar-col:hover .bar-tip{opacity:1}
.bar-seg{width:100%;max-width:26px;border-radius:4px 4px 0 0;transition:.3s height}
.bar-allow{background:#70ac76}
.bar-block{background:#e05252}
.bar-tip{position:absolute;bottom:100%;left:50%;transform:translateX(-50%);background:#1f2933;color:#fff;font-size:11px;padding:4px 8px;border-radius:7px;white-space:nowrap;opacity:0;pointer-events:none;z-index:10;margin-bottom:5px}
.chart-axis{display:flex;justify-content:space-between;font-size:11.5px;color:var(--muted);margin-top:7px}

/* Rank Bars */
.rank-row{margin-bottom:12px}
.rank-head{display:flex;justify-content:space-between;align-items:center;font-size:13px;margin-bottom:4px;gap:8px}
.rank-name{font-weight:600;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.rank-track{height:7px;background:var(--primary-soft);border-radius:999px;overflow:hidden}
.rank-fill{height:100%;background:linear-gradient(90deg,#8bc591,#5a9660);border-radius:999px}
.rank-fill.red{background:linear-gradient(90deg,#f07878,#d64545)}

/* Tables + Mobile Cards */
.table-wrap{overflow-x:auto}
table{width:100%;border-collapse:collapse;font-size:13px}
th{text-align:left;padding:10px 12px;background:var(--surface-2);color:var(--muted);font-weight:700;font-size:12px;border-bottom:1px solid var(--border);white-space:nowrap}
td{padding:11px 12px;border-bottom:1px solid var(--border);vertical-align:middle}
tr:hover td{background:#f7fcf7}
.log-cards-mobile{display:none;flex-direction:column;gap:10px}
.log-mcard{border:1px solid var(--border);border-radius:13px;padding:12px 14px;background:var(--surface-2)}
.log-mtop{display:flex;justify-content:space-between;align-items:center;gap:8px;margin-bottom:6px}
.log-mdom{font-weight:700;word-break:break-all;margin-bottom:8px;font-size:13.5px}
.log-mbot{display:flex;justify-content:space-between;align-items:center;gap:8px;flex-wrap:wrap}
@media(max-width:720px){
  .desktop-log-table{display:none}
  .log-cards-mobile{display:flex}
}

/* Switch */
.switch{position:relative;display:inline-block;width:44px;height:24px;flex-shrink:0}
.switch input{opacity:0;width:0;height:0}
.slider{position:absolute;cursor:pointer;inset:0;background:#cbd5cc;transition:.2s;border-radius:999px}
.slider:before{position:absolute;content:"";height:18px;width:18px;left:3px;bottom:3px;background:#fff;transition:.2s;border-radius:50%;box-shadow:0 1px 3px rgba(0,0,0,.22)}
input:checked+.slider{background:var(--primary-light)}
input:checked+.slider:before{transform:translateX(20px)}

/* Cards Grid */
.svc-grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(240px,1fr));gap:12px}
.svc-card{display:flex;align-items:center;justify-content:space-between;gap:12px;padding:14px 15px;border:1.5px solid var(--border);border-radius:14px;background:var(--surface-2);transition:.15s all}
.svc-card.blocked{border-color:#f3b5b5;background:#fff6f6}
.svc-card.privacy{border-color:var(--border-strong);background:#eef8ef}

.dev-grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(290px,1fr));gap:14px}
.dev-card{background:#fff;border:1.5px solid var(--border);border-radius:15px;padding:16px;box-shadow:var(--shadow);display:flex;flex-direction:column;gap:12px}
.dev-top{display:flex;align-items:center;justify-content:space-between;gap:10px}
.dev-ico{width:42px;height:42px;border-radius:12px;background:var(--primary-soft);color:var(--primary);display:flex;align-items:center;justify-content:center;flex-shrink:0}
.dev-ico svg{width:22px;height:22px}

/* Progress & Banners */
.prog-track{width:100%;height:10px;background:var(--primary-soft);border-radius:999px;overflow:hidden;margin-top:8px}
.prog-fill{height:100%;background:linear-gradient(90deg,#8bc591,#5a9660);transition:.3s width}
.banner{padding:14px 16px;border-radius:13px;border:1px solid var(--border-strong);background:var(--primary-soft);color:#274c2b;margin-bottom:16px;display:flex;align-items:center;justify-content:space-between;gap:12px;flex-wrap:wrap;font-size:13.5px}
.banner.warn{background:var(--warn-soft);border-color:#f1d396;color:#7a4d0a}
.banner.err{background:var(--danger-soft);border-color:#f5bdbd;color:#8c2323}
.banner.ok{background:var(--success-soft);border-color:#a8dfc0;color:#1d5a3b}

.float-sync{position:fixed;bottom:22px;left:50%;transform:translateX(-50%);z-index:45;background:#1f2933;color:#fff;padding:12px 18px;border-radius:14px;box-shadow:0 12px 32px rgba(31,41,51,.3);display:flex;align-items:center;gap:14px;max-width:92vw;flex-wrap:wrap}
@media(max-width:900px){.float-sync{bottom:82px}}

details.adv{border:1px solid var(--border);border-radius:12px;padding:11px 14px;background:var(--surface-2);margin:12px 0}
details.adv summary{cursor:pointer;font-weight:700;font-size:13px;color:var(--primary);list-style:none;display:flex;align-items:center;justify-content:space-between}
details.adv[open] summary{margin-bottom:12px}

.guide-step{padding:15px 17px;border:1px solid var(--border);border-radius:13px;background:var(--surface-2);margin-bottom:12px}
.guide-step h4{color:var(--primary);margin-bottom:6px;font-size:15px}
.code-pill{display:inline-flex;align-items:center;gap:6px;background:#1f2933;color:#a5e0ab;padding:3px 10px;border-radius:7px;font-family:monospace;font-size:12.5px;font-weight:700}

/* Modals */
.modal-bg{position:fixed;inset:0;background:rgba(31,41,51,.48);backdrop-filter:blur(3px);z-index:80;display:flex;align-items:center;justify-content:center;padding:18px}
.modal-box{width:100%;max-width:450px;background:#fff;border:1px solid var(--border);border-radius:20px;padding:24px;box-shadow:0 24px 50px rgba(74,128,79,.22);max-height:88vh;display:flex;flex-direction:column}
.modal-box.wide{max-width:740px}
.modal-title{font-size:18px;font-weight:800;margin-bottom:5px}
.modal-sub{font-size:13px;color:var(--muted);margin-bottom:14px}
.modal-actions{display:flex;justify-content:flex-end;gap:10px;margin-top:16px}
.icon-picker{display:grid;grid-template-columns:repeat(3,1fr);gap:8px;margin-top:8px}
.ipick{border:1.5px solid var(--border);border-radius:11px;padding:10px 6px;background:var(--surface-2);cursor:pointer;display:flex;flex-direction:column;align-items:center;gap:4px;font-size:11.5px;font-weight:700;color:var(--muted)}
.ipick svg{width:20px;height:20px}
.ipick.active{border-color:var(--primary);background:var(--primary-soft);color:var(--primary)}

.cat-list{overflow-y:auto;flex:1;border:1px solid var(--border);border-radius:12px;background:var(--surface-2)}
.cat-item{display:flex;align-items:center;justify-content:space-between;gap:12px;padding:12px 14px;border-bottom:1px solid var(--border);background:#fff}
.cat-item:last-child{border-bottom:none}

#toast{position:fixed;top:18px;right:20px;z-index:99;background:#1f2933;color:#fff;padding:12px 18px;border-radius:12px;font-size:13px;font-weight:600;box-shadow:0 10px 30px rgba(0,0,0,.22);opacity:0;transform:translateY(-10px);transition:.25s all;pointer-events:none;max-width:360px}
#toast.show{opacity:1;transform:translateY(0)}

/* Premium dashboard theme: CSS-only; layout, behavior and breakpoints are preserved. */
:root{--accent-blue:#459bff;--accent-blue-soft:#142b3d}
body{background:var(--bg);background-attachment:fixed}
.sidebar,.mobile-bar,.bottom-nav{background:var(--surface-2);border-color:var(--border);backdrop-filter:blur(12px)}
.sidebar{box-shadow:6px 0 22px rgba(0,0,0,.12)}
.sb-brand{border-color:var(--border)}
.sb-brand img,.mobile-bar img,.brand-logo-img{background:#000;border-radius:10px;padding:4px}
.sb-item:hover,.btn-ghost:hover,.sb-ip-box:hover,.seg-opt:hover{background:#1b2921}
.sb-item.active{background:var(--primary-soft);color:var(--primary)}
.sb-ip-box{background:var(--surface-2);border-color:var(--border)}
.container{max-width:1280px;padding-top:30px}
.card{background:var(--surface);border-color:var(--border);box-shadow:var(--shadow);transition:border-color .18s,box-shadow .18s}
.card:hover{border-color:#3a5143;box-shadow:0 10px 28px rgba(0,0,0,.18)}
.hero-card{background:linear-gradient(108deg,#0d2a1d 0%,#0e2017 58%,#0b1711 100%);border-color:#20523b;box-shadow:var(--shadow)}
.hero-card.paused{background:#211e16;border-color:#5a4824}
.hero-card.off{background:#24191b;border-color:#5b3034}
.hero-shield{background:var(--surface-2);border-color:var(--border-strong)}
.btn-primary{background:var(--primary);color:#07130b;box-shadow:none}
.btn-primary:hover{background:var(--primary-hover);filter:none;box-shadow:0 4px 14px rgba(36,216,135,.16)}
.btn-outline{background:var(--surface-2);color:var(--primary);border-color:var(--border-strong)}
.btn-outline:hover{background:#1b2921;border-color:#42634f}
.btn-danger{background:var(--danger-soft);color:var(--danger);border-color:#63363a}
.btn-danger:hover{background:#422428}
.btn-success{background:var(--success-soft);color:var(--success);border-color:#315340}
.auth-wrap{background:var(--bg)}
.auth-card,.modal-box{background:var(--surface);border-color:var(--border);box-shadow:0 20px 48px rgba(0,0,0,.28)}
input[type=text],input[type=password],input[type=number],input[type=url],select,textarea{background:#0d1410;border-color:var(--border);color:var(--text)}
input::placeholder,textarea::placeholder{color:#718077}
input:focus,select:focus,textarea:focus{border-color:var(--primary);box-shadow:0 0 0 3px rgba(36,216,135,.14)}
.step-pill,.wifi-list,.guide-step,.seg-opt,.log-mcard,details.adv,.cat-list,.ipick{background:var(--surface-2);border-color:var(--border)}
.step-pill.active,.seg-opt.active,.ipick.active{background:var(--primary-soft);border-color:var(--primary);color:var(--primary)}
.step-pill.done{background:var(--success-soft);border-color:#315340;color:var(--success)}
.wifi-item{border-color:var(--border)}
.wifi-item:hover,.wifi-item.selected{background:var(--primary-soft)}
.sig-bars span{background:#45554b}
.kpi-icon{background:var(--primary-soft);color:var(--primary)}
.subtabs{background:var(--surface-2);border-color:var(--border)}
.subtab.active{background:var(--primary);color:#07130b;box-shadow:none}
.kpi-icon.blue{background:var(--accent-blue-soft);color:var(--accent-blue)}
.rank-track,.prog-track{background:#202d25}
.rank-fill,.prog-fill{background:var(--primary)}
.rank-fill.red{background:var(--danger)}
.bar-allow{background:var(--primary)}
.bar-block{background:var(--danger)}
.bar-tip,.float-sync,#toast{background:#1b2921;color:var(--text);border:1px solid #34483b}
th{background:var(--surface-2);border-color:var(--border)}
td{border-color:var(--border)}
tr:hover td{background:#19231d}
.dev-card,.cat-item{background:var(--surface);border-color:var(--border)}
.svc-card{background:var(--surface-2);border-color:var(--border)}
.svc-card.blocked{background:#24191b;border-color:#5b3034}
.svc-card.privacy{background:#14251b;border-color:#315340}
.banner{background:var(--primary-soft);border-color:#315340;color:#b5f4d0}
.banner.warn{background:var(--warn-soft);border-color:#5a4824;color:#f5d998}
.banner.err{background:var(--danger-soft);border-color:#5b3034;color:#ffb8b8}
.banner.ok{background:var(--success-soft);border-color:#315340;color:#b5f4d0}
.code-pill{background:#0b100d;color:#a8edc4}
.table-wrap{border-radius:12px}
.table-wrap,.chart-wrap{border-color:var(--border)}
.badge[style*="background:#f1f5f1"]{background:#202a23!important;color:var(--muted)!important}
.sb-brand{flex-direction:column;gap:7px;padding:12px 6px 17px}
.sb-brand img{height:54px;max-width:194px}
.sb-brand-caption{font-size:12px;color:var(--muted);font-weight:500}
.sb-foot{gap:6px}
.sidebar-chip-art{height:118px;flex:0 0 118px;display:flex;align-items:flex-end;justify-content:center;overflow:hidden;opacity:.78}
.sidebar-chip-art svg{width:100%;max-width:220px;height:118px}
.topbar{min-height:66px;padding:12px 30px;display:flex;align-items:center;justify-content:space-between;gap:18px;border-bottom:1px solid var(--border);background:rgba(16,32,25,.9)}
.topbar-network,.topbar-item,.topbar-account{display:flex;align-items:center;gap:10px}
.topbar-network{min-width:0;color:var(--muted);font-size:13px}
.topbar-item{white-space:nowrap}
.topbar-item svg{width:19px;height:19px;color:var(--accent-blue);flex-shrink:0}
.topbar-item strong{color:var(--text);font-weight:600;max-width:220px;overflow:hidden;text-overflow:ellipsis}
.topbar-divider{height:22px;width:1px;background:var(--border-strong);margin:0 7px}
.online-dot{display:inline-block;width:9px;height:9px;border-radius:50%;background:var(--primary);box-shadow:0 0 10px rgba(36,216,135,.35);flex:0 0 auto}
.topbar-account{border:0;background:transparent;color:var(--text);font-weight:600;cursor:pointer;padding:8px 10px;border-radius:10px}
.topbar-account:hover{background:var(--surface)}
.topbar-account svg{width:17px;height:17px;color:var(--muted)}
.account-menu-wrap{position:relative;display:flex;align-items:center}
.topbar-account[aria-expanded="true"]{background:var(--surface)}
.topbar-account[aria-expanded="true"] svg{transform:rotate(180deg)}
.account-menu{position:absolute;z-index:70;top:calc(100% + 7px);right:0;width:min(310px,calc(100vw - 32px));padding:9px;border:1px solid var(--border-strong);border-radius:14px;background:var(--surface);box-shadow:0 18px 42px rgba(0,0,0,.38)}
.account-menu-divider{height:1px;margin:4px 3px;background:var(--border)}
.account-menu-item{display:flex;width:100%;min-height:42px;align-items:center;gap:11px;padding:0 11px;border:0;border-radius:9px;background:transparent;color:var(--text);font-size:13px;font-weight:600;text-align:left;cursor:pointer;transition:background .16s,color .16s}
.account-menu-item.hidden+.account-menu-divider{display:none}
.account-menu-item:hover{background:var(--surface-2);color:var(--primary)}
.account-menu-item svg{width:18px;height:18px;flex:0 0 18px;color:var(--primary)}
.account-menu-item.logout{color:#ffb8b8}
.account-menu-item.logout svg{color:var(--danger)}
.account-menu-item:focus-visible{outline:2px solid var(--primary);outline-offset:1px}
.about-modal-box{max-width:560px;gap:14px}
.about-modal-description,.about-modal-note{margin:0;color:var(--muted);font-size:13px;line-height:1.65}
.about-modal-grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:10px}
.about-modal-grid>div{display:flex;flex-direction:column;gap:5px;padding:13px;border:1px solid var(--border);border-radius:11px;background:var(--surface-2)}
.about-modal-grid strong{color:var(--text);font-size:13px}
.about-modal-grid span{color:var(--muted);font-size:12px;line-height:1.5}
.about-modal-note{padding-top:12px;border-top:1px solid var(--border);font-size:12px}
@media(max-width:520px){.about-modal-grid{grid-template-columns:1fr}.about-modal-box{padding:19px}}
#top-network-dot.offline{background:var(--danger);box-shadow:none}
.container{padding-top:12px}
.hero-card{min-height:142px;margin-bottom:23px;padding:24px 28px;position:relative;overflow:hidden;background:radial-gradient(ellipse at 82% 55%,rgba(36,216,135,.12),transparent 34%),linear-gradient(112deg,#10241a,#111c16 70%);border-color:#28543b}
.hero-card:after{content:"";position:absolute;pointer-events:none;inset:0 14% 0 37%;opacity:.33;background:repeating-radial-gradient(ellipse at 70% 20%,transparent 0 25px,rgba(36,216,135,.32) 26px 27px,transparent 28px 46px);mask-image:linear-gradient(90deg,transparent,#000 30%,#000 85%,transparent)}
.hero-left,.hero-actions{position:relative;z-index:1}
.hero-shield{width:82px;height:90px;border:0;background:transparent;box-shadow:none;padding:2px;color:var(--primary)}
.hero-shield svg{width:100%;height:100%;filter:drop-shadow(0 0 12px rgba(36,216,135,.18))}
.hero-title{font-size:30px;letter-spacing:-.55px}
.hero-sub{max-width:620px;font-size:15px}
.hero-actions{gap:9px}
.system-online{display:inline-flex;align-items:center;gap:9px;border:1px solid rgba(36,216,135,.5);border-radius:999px;padding:9px 14px;color:#a6f3c8;font-size:13px;font-weight:700;white-space:nowrap;background:rgba(9,25,16,.5)}
.system-online.offline{border-color:rgba(240,100,100,.55);color:#ffb7b7;background:var(--danger-soft)}
.system-online.offline .online-dot{background:var(--danger);box-shadow:none}
.dashboard-kpis{display:grid;grid-template-columns:repeat(5,minmax(0,1fr));gap:18px;margin-bottom:25px}
.dashboard-kpis .card{min-width:0;min-height:176px;margin-bottom:0;padding:17px;position:relative;overflow:hidden}
.dashboard-kpis .kpi-val{font-size:27px;letter-spacing:-.6px;white-space:nowrap}
.dashboard-kpis .kpi-top{gap:7px}
.dashboard-kpis .kpi-label{font-size:11.5px;letter-spacing:.01em}
.kpi-icon.blue{background:#142c3d;color:var(--accent-blue)}
.kpi-icon.red{background:#321c20;color:var(--danger)}
.kpi-rate-card{display:grid;grid-template-columns:1fr auto;align-content:start;align-items:center}
.kpi-rate-card .kpi-top{grid-column:1/-1}
.kpi-rate-card .kpi-sub{grid-column:1/-1}
.rate-ring{--rate:0%;width:82px;height:82px;border-radius:50%;display:grid;place-items:center;position:relative;margin:2px auto 6px;color:var(--primary)}
.rate-ring svg{position:absolute;inset:0;width:100%;height:100%;overflow:visible;transform:rotate(-90deg)}
.rate-ring .gauge-track{fill:none;stroke:#26332b;stroke-width:8}
.rate-ring .gauge-value{fill:none;stroke:currentColor;stroke-width:8;stroke-linecap:round;stroke-dasharray:100;stroke-dashoffset:100;opacity:0;filter:drop-shadow(0 0 3px currentColor);transition:stroke-dashoffset .35s ease,opacity .2s ease}
.rate-ring span{position:relative;font-size:17px;font-weight:800;color:var(--text)}
.mini-spark{position:absolute;right:12px;bottom:9px;width:76px;height:30px;opacity:.92;pointer-events:none}
.mini-spark svg{width:100%;height:100%;overflow:visible}
.mini-spark polyline{fill:none;stroke:currentColor;stroke-width:2.4;stroke-linecap:round;stroke-linejoin:round}
.mini-spark path{fill:none;stroke:currentColor;stroke-width:2.1;stroke-linecap:round;stroke-linejoin:round}
.mini-spark.unavailable:before{content:"";position:absolute;left:2px;right:2px;top:50%;border-top:1px dashed rgba(139,155,145,.42)}
.mini-spark.unavailable:after{content:"N/D";position:absolute;right:2px;bottom:0;padding:1px 4px;border-radius:5px;background:rgba(11,15,13,.78);color:var(--muted);font-size:9px;font-weight:700;letter-spacing:.04em}
.spark-blue{color:var(--accent-blue)}
.spark-violet{color:#a96bff}
.spark-green{color:var(--primary)}
.spark-red{color:var(--danger)}
.dashboard-activity-grid{display:grid;grid-template-columns:minmax(0,2.14fr) minmax(285px,1fr);gap:20px;align-items:stretch;margin-bottom:22px}
.dashboard-activity-grid>.card{margin-bottom:0;min-width:0}
.activity-card{padding:20px 26px}
.activity-heading{display:flex;align-items:center;gap:23px}
.activity-heading>svg{width:31px;height:34px;flex:0 0 31px;color:var(--primary)}
.activity-heading .card-title{font-size:22px}
.activity-heading .card-sub{font-size:14px}
.chart-controls{display:flex;align-items:center;gap:8px;flex-wrap:wrap;justify-content:flex-end}
.chart-periods{flex-wrap:nowrap}
.chart-period{padding:6px 10px;font-size:12px}
.chart-legend{display:flex;justify-content:flex-end;gap:18px;font-size:12px;color:var(--muted);margin:4px 4px -4px}
.chart-legend span{display:inline-flex;align-items:center;gap:7px}
.legend-dot{width:8px;height:8px;border-radius:50%}
.legend-queries{background:var(--primary)}
.legend-blocks{background:var(--accent-blue)}
.chart-box.chart-line{height:232px;display:block;padding:6px 0 0;border:0;overflow:hidden}
.activity-svg{display:block;width:100%;height:100%;overflow:visible}
.activity-gridline{stroke:#26332b;stroke-width:1}
.activity-line-queries{stroke:var(--primary);stroke-width:3;fill:none;stroke-linecap:round;stroke-linejoin:round}
.activity-line-blocks{stroke:var(--accent-blue);stroke-width:2.5;fill:none;stroke-linecap:round;stroke-linejoin:round}
.activity-point-queries{fill:var(--primary)}
.activity-point-blocks{fill:var(--accent-blue)}
.activity-area-queries{fill:url(#activity-query-fill)}
.activity-area-blocks{fill:url(#activity-block-fill)}
.activity-empty-label{fill:var(--muted);font:700 14px Arial,sans-serif;text-anchor:middle;dominant-baseline:middle;letter-spacing:.06em}
.chart-empty{height:100%;display:grid;place-items:center;color:var(--muted);font-size:13px;text-align:center}
.chart-axis{margin:3px 0 0;padding:0 8px;gap:4px;font-size:10.5px}
.chart-axis span{flex:1;text-align:center}
.doh-overview-card{padding:20px;display:flex;flex-direction:column;gap:14px}
.doh-title-icon{width:34px;height:34px;flex:0 0 34px}
.doh-title-icon svg{width:20px;height:20px}
.doh-health-card{display:flex;align-items:center;gap:14px;padding:12px;border:1px solid var(--border);border-radius:13px;background:var(--surface-2);transition:background .16s,border-color .16s}
.doh-health-card.is-ok{background:rgba(23,53,38,.65);border-color:#2d6444}
.doh-health-card.is-warn{background:var(--warn-soft);border-color:#695222}
.doh-health-card.is-error{background:var(--danger-soft);border-color:#6c353a}
.doh-status-mark{width:60px;height:60px;flex:0 0 60px;border-radius:50%;display:grid;place-items:center;background:rgba(36,216,135,.13);color:var(--primary);box-shadow:0 0 0 8px rgba(36,216,135,.07)}
.doh-health-card.is-warn .doh-status-mark{background:rgba(240,184,75,.13);color:var(--warn);box-shadow:0 0 0 8px rgba(240,184,75,.06)}
.doh-health-card.is-error .doh-status-mark{background:rgba(240,100,100,.14);color:var(--danger);box-shadow:0 0 0 8px rgba(240,100,100,.06)}
.doh-status-mark svg{width:27px;height:27px}
.doh-summary-copy{display:flex;flex-direction:column;gap:4px;min-width:0}
.doh-summary-copy strong{font-size:18px;color:var(--primary)}
.is-warn .doh-summary-copy strong{color:var(--warn)}
.is-error .doh-summary-copy strong{color:var(--danger)}
.doh-summary-copy .card-sub{line-height:1.4}
.doh-provider-row{display:flex;align-items:center;justify-content:space-between;gap:10px;padding:4px 0 12px;border-bottom:1px solid var(--border);font-size:13px;color:var(--muted)}
.doh-provider-row strong{color:var(--text);text-align:right;overflow-wrap:anywhere}
.doh-diagnostics-trigger{width:100%;display:flex;align-items:center;justify-content:space-between;gap:10px;padding:12px 0 0;border:0;border-top:1px solid var(--border);background:transparent;text-align:left;color:var(--muted);font-size:12px;font-weight:700;cursor:pointer}
.doh-diagnostics-trigger:hover{color:var(--text)}
.doh-open-label{color:var(--primary);font-size:11px;white-space:nowrap}
.doh-modal-box{max-width:760px;max-height:min(88vh,780px);overflow-y:auto;gap:0}
.doh-modal-head{display:flex;align-items:flex-start;justify-content:space-between;gap:14px;padding-bottom:14px;border-bottom:1px solid var(--border)}
.doh-modal-head .modal-title{margin:0}
.doh-modal-head .modal-sub{margin:4px 0 0}
.doh-modal-body{display:grid;grid-template-columns:minmax(0,1.15fr) minmax(0,.85fr);gap:12px;padding-top:16px}
.doh-modal-panel{min-width:0;padding:15px;border:1px solid var(--border);border-radius:13px;background:var(--surface-2)}
.doh-modal-panel .doh-latencies{margin-top:0}
.doh-modal-panel .doh-diagnostics{gap:10px}
.doh-modal-panel .doh-provider-diagnostics{overflow-wrap:anywhere;line-height:1.5}
.doh-modal-panel .doh-usage-row{justify-content:flex-start}
.doh-modal-close{flex:0 0 auto}
.doh-diagnostics{display:grid;gap:7px}
.doh-health-title{font-weight:700;font-size:12px;color:var(--muted)}
.doh-diagnostics .btn{justify-self:start;margin-top:3px}
.doh-usage-row{display:flex;flex-wrap:wrap;justify-content:space-between;gap:6px 12px;font-size:11px;color:var(--muted)}
.doh-latencies{margin-top:auto;border-top:1px solid var(--border);padding-top:12px}
.doh-latencies>.card-title{font-size:13px;margin-bottom:8px}
.latency-mini-grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:10px}
.latency-mini-grid>div{display:grid;gap:2px;min-width:0}
.latency-mini-grid span,.latency-mini-grid small{font-size:10.5px;color:var(--muted)}
.latency-mini-grid strong{font-size:15px;color:var(--text)}
.dashboard-bottom-grid{display:grid;grid-template-columns:minmax(0,1.1fr) repeat(2,minmax(0,1fr));gap:20px;margin-bottom:18px}
.dashboard-bottom-grid{grid-template-columns:repeat(3,minmax(0,1fr))}
.dashboard-bottom-grid>.card{min-width:0;margin-bottom:0}
.resource-gauges{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:8px;margin-top:8px}
.resource-card .card-head .card-sub{display:none}
.resource-card .card-title{display:flex;align-items:center;gap:12px;font-size:18px}
.resource-title-icon{width:32px;height:32px;flex:0 0 32px;color:var(--accent-blue)}
.resource-title-icon svg{width:100%;height:100%}
.resource-gauge{display:flex;align-items:center;flex-direction:column;gap:5px;text-align:center;min-width:0}
.resource-dial{--gauge-color:var(--primary);width:96px;height:96px;border-radius:50%;display:grid;place-items:center;position:relative;color:var(--gauge-color)}
.resource-dial>svg{position:absolute;inset:0;width:100%;height:100%;overflow:visible;transform:rotate(-90deg)}
.resource-dial .gauge-track{fill:none;stroke:#26332b;stroke-width:8}
.resource-dial .gauge-value{fill:none;stroke:currentColor;stroke-width:8;stroke-linecap:round;stroke-dasharray:100;stroke-dashoffset:100;opacity:0;filter:drop-shadow(0 0 3px currentColor);transition:stroke-dashoffset .35s ease,opacity .2s ease}
.resource-dial span{position:relative;z-index:1;font-size:14px;font-weight:800;color:var(--text)}
.dial-ram{--gauge-color:var(--primary)}
.dial-psram{--gauge-color:var(--accent-blue)}
.dial-flash{--gauge-color:#a96bff}
.resource-gauge>strong{font-size:12px;color:var(--text)}
.resource-gauge>small{max-width:100%;font-size:10px;line-height:1.35;color:var(--muted)}
.network-list{display:grid;gap:12px;margin-top:4px}
.network-list>div{display:grid;grid-template-columns:18px minmax(62px,.8fr) minmax(0,1.2fr);align-items:center;gap:8px;font-size:12px;min-width:0}
.ipv6-diagnostics-card .network-list>div{grid-template-columns:minmax(120px,.8fr) minmax(0,1.2fr)}
.ipv6-diagnostics-card .network-list strong,.ipv6-diagnostics-card .card-sub{overflow-wrap:anywhere}
.network-list svg{width:16px;height:16px;color:var(--muted)}
.network-list span{color:var(--muted)}
.network-list strong{min-width:0;color:var(--text);font-weight:600;text-align:right;overflow-wrap:normal;word-break:normal}
.network-list .network-ipv6{font-family:ui-monospace,Consolas,monospace;font-size:10px;letter-spacing:-.25px;line-height:1.35}
.network-host{border-top:1px solid var(--border);margin-top:13px;padding-top:9px;text-align:right;font-family:ui-monospace,monospace;font-size:10.5px;color:var(--accent-blue);overflow-wrap:anywhere}
.hash-total{font-size:35px;line-height:1.1;font-weight:800;letter-spacing:-.8px;margin:8px 0 4px}
.hash-card{position:relative}
.hash-card .mini-spark{right:15px;bottom:13px;width:112px;height:42px}
.hash-storage{display:flex;align-items:center;gap:8px;margin-top:13px;padding-top:0;border-top:0;font-size:11px;color:var(--muted)}
.hash-storage svg{position:absolute;right:22px;top:69px;width:43px;height:43px;color:var(--accent-blue);flex:0 0 auto}
.dashboard-domain-lists{margin-bottom:20px}
/* Premium dashboard reference refinements */
@media(min-width:901px){.container{max-width:1360px;padding-left:24px;padding-right:24px}}
.sidebar{padding-left:14px;padding-right:14px}
.sidebar>*:not(.sidebar-chip-art){position:relative;z-index:1}
.sb-nav{flex:0 0 auto;gap:0;margin-left:-14px;margin-right:-14px;overflow:visible}
.sb-item{min-height:52px;padding:15px 13px 15px 30px;gap:22px;border-radius:0;font-size:14px}
.sb-item svg{width:20px;height:20px}
.sb-nav .sb-item:first-child{min-height:48px;padding-top:12px;padding-bottom:12px}
.sb-divider{height:1px;flex:0 0 1px;margin:23px 14px 0;background:var(--border)}
.sidebar-chip-art{position:absolute;z-index:0;left:0;right:0;bottom:0;height:210px;flex:0 0 210px;opacity:.78}
.sidebar-chip-art svg{width:100%;height:100%;max-width:none}
.topbar{min-height:56px;padding-left:40px;padding-right:36px}
.hero-card{min-height:134px;margin-bottom:25px;padding:9px 28px 9px 32px}
.hero-left{gap:36px}
.hero-shield{width:125px;height:120px;flex:0 0 125px}
.dashboard-kpis{grid-template-columns:repeat(5,minmax(0,1fr));gap:18px;margin-bottom:25px}
.dashboard-activity-grid{grid-template-columns:minmax(0,2.14fr) minmax(285px,1fr);gap:20px;margin-bottom:22px}
.dashboard-activity-grid>.card{height:281px}
.dashboard-activity-grid>.doh-overview-card{height:auto;min-height:281px;overflow:visible}
.doh-diagnostics-trigger{min-height:38px;flex:0 0 auto;position:relative;z-index:1}
.doh-diagnostics-trigger>span:first-child{min-width:0}
.doh-open-label{display:inline-flex;align-items:center;flex:0 0 auto;min-width:max-content;padding:5px 8px;border:1px solid var(--border);border-radius:7px;background:var(--surface-2)}
.dashboard-bottom-grid{grid-template-columns:minmax(0,1.09fr) repeat(2,minmax(0,1fr));gap:20px}
.dashboard-bottom-grid>.card{padding-top:16px}
.dashboard-domain-lists{margin-top:40px}
.chart-box.chart-line{height:150px}
.doh-status-mark{width:76px;height:76px;flex-basis:76px}
.resource-dial{width:84px;height:84px}
.resource-card{padding-bottom:16px}
.resource-card .card-head{margin-bottom:10px}
.resource-gauges{margin-top:4px}
.resource-gauge{gap:3px}
.network-list{gap:9px}
.network-host{margin-top:7px;padding-top:5px}
.doh-overview-card{padding-left:28px;padding-right:22px}
.doh-overview-card .card-title{gap:22px;font-size:20px}
.doh-title-icon{width:28px;height:28px;flex-basis:28px}
.resource-card .card-head .card-sub{display:none}
@media(max-width:1240px){.resource-dial{width:82px;height:82px}}
@media(max-width:1050px){.dashboard-activity-grid>.card{height:auto}}
@media(max-width:900px){.sb-nav{flex:1 1 auto;margin:0;gap:4px}.sb-item{min-height:44px;padding:11px 13px;gap:11px;font-size:14px}.sb-item svg{width:19px;height:19px}.sidebar-chip-art{display:none}.dashboard-bottom-grid{grid-template-columns:repeat(2,minmax(0,1fr))}}
@media(max-width:680px){.dashboard-bottom-grid{grid-template-columns:1fr;gap:10px}.chart-box.chart-line{height:155px}.resource-dial{width:72px;height:72px}}
.sb-item{position:relative;border-radius:0 10px 10px 0}
.sb-item.active:before{content:"";position:absolute;left:0;top:0;bottom:0;width:5px;background:var(--primary);border-radius:0 4px 4px 0}
.sb-brand{height:166px;min-height:166px;justify-content:flex-start;padding:0 6px 12px;gap:6px}
.sb-brand-mark{display:block;width:86px;height:82px;object-fit:contain;background:transparent!important;border:0;border-radius:0!important;padding:0!important;filter:none}
.sidebar .sb-brand img.sb-brand-mark{width:86px;height:82px;max-width:none;object-fit:contain;background:transparent;border-radius:0;padding:0}
.sb-brand-name{font-size:23px;line-height:1.15;font-weight:800;color:var(--text);letter-spacing:-.3px}
.sb-brand-caption{font-size:15px}
.sb-brand-caption{font-size:14px;color:var(--muted);font-weight:500}
.hero-card:after{content:"";position:absolute;inset:0 8% 0 30%;pointer-events:none;opacity:.78;background-image:url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 900 160' fill='none'%3E%3Cpath d='M0 112C145 112 151 145 271 115S412 16 520 68 660 127 750 78 833 36 900 50' stroke='%2335d982' stroke-opacity='.52' stroke-width='1.5'/%3E%3Cpath d='M0 122C140 122 160 151 280 122S410 30 520 78 669 138 754 88 842 48 900 60' stroke='%2335d982' stroke-opacity='.28' stroke-width='1'/%3E%3Cpath d='M20 98C156 98 185 136 292 105S421 3 530 57 666 111 752 64 838 25 900 39' stroke='%2335d982' stroke-opacity='.22' stroke-width='1'/%3E%3C/svg%3E");background-size:100% 100%;mask-image:linear-gradient(90deg,transparent,#000 20%,#000 90%,transparent)}
.dashboard-kpis .card{min-height:184px;padding:17px 18px}
.dashboard-kpis .kpi-top{justify-content:flex-start;margin-bottom:9px}
.dashboard-kpis .kpi-icon{width:48px;height:48px;border-radius:14px}
.dashboard-kpis .kpi-icon svg{width:36px;height:36px}
.dashboard-kpis .kpi-label{font-size:16px;line-height:1.25;color:var(--text);font-weight:600}
.dashboard-kpis .kpi-val{font-size:34px;margin-bottom:1px}
.dashboard-kpis .kpi-sub{font-size:13px}
.kpi-rate-card{grid-template-columns:auto 1fr;column-gap:14px;align-content:center}
.kpi-rate-card .kpi-top{grid-column:2;grid-row:1;align-self:end;margin:0 0 4px}
.kpi-rate-card .rate-ring{grid-column:1;grid-row:1 / span 2;width:108px;height:108px;margin:0}
.kpi-rate-card .rate-ring:before{inset:8px}
.kpi-rate-card .rate-ring span{font-size:19px}
.kpi-rate-card .kpi-sub{grid-column:2;grid-row:2;align-self:start}
.mini-spark{width:112px;height:48px;right:11px;bottom:8px}
@media(min-width:1241px){.dashboard-kpis .kpi:not(.kpi-rate-card) .kpi-sub{max-width:calc(100% - 96px);line-height:1.35}.dashboard-kpis .kpi:not(.kpi-rate-card) .mini-spark{width:82px;height:34px}}
.hash-card .card-title .kpi-icon{width:40px;height:40px}
.hash-card .card-title .kpi-icon svg{width:25px;height:25px}
.chart-box.chart-line{height:150px}
.chart-axis{padding-left:40px;padding-right:8px;font-size:11px}
.activity-y-label{fill:#a7b2ab;font-size:13px;font-family:Arial,sans-serif;text-anchor:end;dominant-baseline:middle}
@media(max-width:1240px){.dashboard-kpis .card{min-height:182px}.dashboard-kpis .kpi-icon{width:42px;height:42px}.dashboard-kpis .kpi-icon svg{width:26px;height:26px}.kpi-rate-card .rate-ring{width:88px;height:88px}}
@media(max-width:680px){.sb-brand{min-height:0}.dashboard-kpis .card{min-height:162px}.dashboard-kpis .kpi-label{font-size:13px}.dashboard-kpis .kpi-val{font-size:27px}.dashboard-kpis .kpi-icon{width:38px;height:38px}.dashboard-kpis .kpi-icon svg{width:23px;height:23px}.kpi-rate-card{grid-template-columns:1fr auto}.kpi-rate-card .kpi-top{grid-column:1/-1;grid-row:1}.kpi-rate-card .rate-ring{grid-column:1;grid-row:2;width:74px;height:74px}.kpi-rate-card .kpi-sub{grid-column:2;grid-row:2}.mini-spark{width:82px;height:36px}}
@media(max-width:1240px){.dashboard-kpis{grid-template-columns:repeat(3,minmax(0,1fr))}.dashboard-activity-grid{grid-template-columns:minmax(0,1.35fr) minmax(275px,1fr)}}
@media(max-width:1050px){.dashboard-activity-grid{grid-template-columns:1fr}.doh-overview-card{display:grid;grid-template-columns:minmax(0,1fr) minmax(0,1fr);align-items:start}.doh-overview-card>.card-head,.doh-health-card,.doh-provider-row{grid-column:1/-1}.doh-latencies{margin-top:0}}
@media(max-width:900px){.topbar{display:none}.sidebar-chip-art{display:none}.dashboard-bottom-grid{grid-template-columns:repeat(2,minmax(0,1fr))}.mobile-bar{flex-wrap:wrap;gap:7px 12px}.mobile-status{order:3;flex-basis:100%;display:flex;justify-content:space-between;gap:10px;border-top:1px solid var(--border);padding-top:6px;font-size:10.5px;color:var(--muted)}.mobile-status span{overflow:hidden;text-overflow:ellipsis;white-space:nowrap}}
@media(max-width:680px){
  .topbar{display:none}
  .dashboard-kpis{grid-template-columns:repeat(2,minmax(0,1fr));gap:10px}
  .dashboard-kpis .card{min-height:162px;padding:14px}
  .dashboard-kpis .kpi-val{font-size:24px}
  .dashboard-activity-grid{gap:10px}
  .activity-card{padding:15px 13px}
  .activity-card .card-head{align-items:flex-start}
  .chart-controls{width:100%;justify-content:space-between}
  .chart-periods{overflow-x:auto;max-width:100%;padding:3px;gap:1px}
  .chart-period{padding:6px 8px}
  .chart-box.chart-line{height:190px}
  .dashboard-bottom-grid{grid-template-columns:1fr;gap:10px}
  .doh-overview-card{display:flex}
  .resource-dial{width:72px;height:72px}
  .dashboard-domain-lists{grid-template-columns:1fr}
}
@media(max-width:420px){.dashboard-kpis{grid-template-columns:1fr}.dashboard-kpis .card{min-height:138px}.mini-spark{width:90px}.network-list>div{grid-template-columns:18px 72px minmax(0,1fr)}}
button:focus-visible,[role=button]:focus-visible{outline:2px solid var(--primary);outline-offset:3px}
@media(max-width:900px){.mobile-bar{box-shadow:0 6px 20px rgba(0,0,0,.16)}.bottom-nav{box-shadow:0 -6px 20px rgba(0,0,0,.2)}}
@media(max-width:600px){
  .container{padding:16px 12px 18px}
  .bottom-nav{height:68px;height:calc(68px + env(safe-area-inset-bottom))}
  .bn-item{font-size:9.5px}
  .doh-modal-body{grid-template-columns:1fr}
  .doh-modal-box{max-height:calc(100vh - 20px);padding:17px}
  .doh-modal-head{align-items:center}
  .subtabs{display:flex;width:100%;overflow-x:auto;flex-wrap:nowrap;-webkit-overflow-scrolling:touch}
  .subtab{flex:0 0 auto}
  .card-head{gap:8px}
  .hero-card{padding:18px;flex-direction:column;align-items:stretch;gap:14px}
  .hero-left{min-width:0;width:100%;flex:0 1 auto;align-items:flex-start}
  .hero-left>div:last-child{min-width:0;flex:1}
  .hero-title{font-size:18px}
  .hero-actions{width:100%;display:grid;grid-template-columns:minmax(0,1fr);gap:8px}
  .hero-actions>.btn,.hero-actions>select{width:100%!important;max-width:100%;box-sizing:border-box}
  .card{padding:16px}
  .page-title{font-size:20px}
  #toast{left:12px;right:12px;top:12px;max-width:none}
}
@media(prefers-reduced-motion:reduce){.card{transition:none}}
.sb-foot{border-top:0;padding-top:0;margin-top:0;gap:0}
.sb-ip-box,.sb-foot .badge{display:none}
.sidebar-chip-art{color:var(--primary)}
.activity-card{padding:16px 26px 2px}
.activity-card .card-head{margin-bottom:8px}
.chart-legend{margin:0 4px -4px}
.chart-axis{margin-top:0}
@media(max-width:680px){.activity-card{padding:15px 13px}}
@media(max-width:600px){.hero-card{padding:18px}.hero-left{gap:12px}.hero-shield{width:60px;height:60px;flex-basis:60px}}

/* Login view only: keep the setup wizard and the rest of the panel unchanged. */
#view-login{position:relative;isolation:isolate;overflow:hidden;min-height:100vh;min-height:100svh;padding:24px;background:#0b120f}
#view-login:before{content:"";position:absolute;z-index:-1;inset:0;pointer-events:none;background:radial-gradient(ellipse at 50% 38%,rgba(34,197,94,.09),transparent 42%),radial-gradient(ellipse at 12% 90%,rgba(34,197,94,.035),transparent 36%)}
#view-login .auth-card{width:100%;max-width:400px;padding:36px;border:1px solid #263a30;border-radius:22px;background:#142019;box-shadow:0 24px 64px rgba(0,0,0,.34),0 0 36px rgba(34,197,94,.035)}
#view-login .brand-logo-wrap{gap:12px;margin-bottom:30px}
#view-login .brand-logo-img{height:66px;max-width:240px;padding:0;border-radius:0;background:transparent}
#view-login .brand-sub{font-size:13px;line-height:1.5;color:#9ca3af;letter-spacing:.01em}
#view-login .field{margin-bottom:19px}
#view-login .field label{margin-bottom:7px;color:#f9fafb;font-size:13px;font-weight:600}
#view-login input{width:100%;min-height:48px;padding:12px 14px;border:1px solid #263a30;border-radius:11px;outline:none;background:#0d1511;color:#f9fafb;transition:border-color .18s ease,box-shadow .18s ease,background-color .18s ease}
#view-login input::placeholder{color:#758179}
#view-login input:hover{border-color:#365342}
#view-login input:focus{border-color:#22c55e;background:#0d1511;box-shadow:0 0 0 3px rgba(34,197,94,.14)}
#view-login .btn-primary{width:100%;min-height:48px;margin-top:2px;border:1px solid transparent;border-radius:11px;background:#22c55e;color:#07130b;font-size:14px;font-weight:700;box-shadow:0 7px 18px rgba(34,197,94,.12);transition:background-color .18s ease,box-shadow .18s ease,transform .18s ease}
#view-login .btn-primary:hover{background:#16a34a;box-shadow:0 9px 22px rgba(34,197,94,.18);transform:translateY(-1px)}
#view-login .btn-primary:active{transform:translateY(0)}
#view-login .btn-primary:focus-visible{outline:2px solid #f9fafb;outline-offset:3px}
#view-login #lg-err{margin:0 0 16px;border-color:#7f3030;background:rgba(239,68,68,.1);color:#fecaca}
@media(max-width:480px){#view-login{padding:18px}#view-login .auth-card{padding:29px 22px;border-radius:18px}#view-login .brand-logo-wrap{margin-bottom:25px}#view-login .brand-logo-img{height:60px}}
@media(prefers-reduced-motion:reduce){#view-login input,#view-login .btn-primary{transition:none}}
</style>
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
      <div class="sb-brand-name">AdBlock</div>
      <div class="sb-brand-caption">Sua rede mais segura</div>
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

<script>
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
  {id:'dashboard', label:'Dashboard', short:'Dashboard', icon:ICONS.home},
  {id:'parental', label:'Controle Parental', short:'Parental', icon:ICONS.parental},
  {id:'privacy', label:'Filtros DNS', short:'Filtros', icon:ICONS.privacy},
  {id:'querylog', label:'Registros', short:'Registros', icon:ICONS.logs},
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
</script>
<footer style="text-align:center;color:var(--muted);font-size:12px;padding:12px 16px 20px;border-top:1px solid var(--border);margin-top:24px">AdBlock-ESP32 <span id="footer-version">versão</span></footer>
</body>
</html>)rawliteral";
