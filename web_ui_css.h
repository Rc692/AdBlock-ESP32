#pragma once
#include <Arduino.h>

static const char WEB_UI_CSS[] PROGMEM = R"ui_css(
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
)ui_css";
