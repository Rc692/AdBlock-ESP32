# Auditoria e compatibilidade do dashboard

Branch: `redesign-dashboard-reference`, baseada em `main` (`c41322b`).

## Arquivos auditados

- `web_ui.h`: HTML, CSS e JavaScript do painel dentro de `WEB_UI_HTML` em `PROGMEM`.
- `web_server.h`: rotas HTTP, autenticacao, CSRF, JSON e OTA.
- `stats.h`: estatisticas, historico e clientes.
- `dns_server.h`: DNS, cache, upstream DoH e metricas.
- `config.h`: configuracoes persistentes.
- `AdBlock.ino`: inicializacao e integracao do firmware.

## Alteracoes

- `web_ui.h`: sidebar com marca e desenho SVG local do ESP32, topo com Wi-Fi/uptime, banner de protecao, cinco KPIs, sparklines quando existe historico, grafico SVG de consultas/bloqueios, periodos 1h/6h/24h/7d/30d, resumo DoH com diagnosticos e latencias expansivos, gauges de RAM/PSRAM/Flash, estado da rede e hash, mantendo listas de dominios abaixo.
- `web_server.h`: foram acrescentados `gateway` e `dohUrl1` ao JSON de `/api/dashboard`, para apresentar gateway e provedor configurado com dados do ESP32. A rota e os campos anteriores permanecem.
- Nenhuma estatistica ficticia ou dependencia externa foi adicionada. As janelas do grafico usam apenas `hourlyAllowed`, `hourlyBlocked` e `dailyHistory` ja fornecidos pelo firmware.
- A navegacao OTA e mostrada somente quando o firmware informa suporte; abre a tela de sistema existente.

## Backup

- `backups/redesign-reference-before/web_ui.h`.
- SHA-256 backup: 99588741057054BA3392D24B0BC87C0269A957E6AD4A5FE514451D703EB6928E.
- SHA-256 atual: 91525C374C58D00F851002D35192C9780805CA08E2A6469281F84BC13910C857.
- Tamanho atual de `web_ui.h`: 163980 bytes.

## Compatibilidade

- 181 IDs originais preservados; 27 IDs novos; nenhum removido ou duplicado.
- As 84 funcoes JavaScript originais continuam presentes; foi acrescentada `renderMiniSparkline`.
- Os 80 handlers inline originais continuam presentes; 6 handlers novos foram acrescentados.
- As 44 rotas HTTP continuam presentes; nenhuma rota nova.
- Login, cookies, CSRF, configuracoes, dados das outras telas e OTA nao foram reescritos.
- `stats.h`, `config.h` e `AdBlock.ino` nao foram alterados.

## Validacao

- [x] Backup criado e conferido por SHA-256 antes da edicao.
- [x] Comparacao de IDs, funcoes e handlers: sem remocoes e sem IDs duplicados.
- [x] CSS com chaves balanceadas e `git diff --check` sem erros.
- [x] Captura local Edge em desktop; o painel foi exibido com estados de carregamento, sem dados simulados.
- [x] Captura local Edge em tamanho de celular; o Edge headless manteve viewport CSS minima de aproximadamente 490 px, entao isso nao substitui a verificacao em telefone com viewport real.
- [x] Compilacao ESP32-S3 N16R8 concluida: 1.420.887 bytes (90% do limite de 1.572.864); RAM global 118.044 bytes (36%). A compilacao ocorreu em pasta temporaria e nao substituiu BIN publicado.
- [ ] Login, dados ao vivo, controles, OTA e layout em telefone real: dependem de acesso autenticado ao ESP32 e nao foram testados neste ambiente.

Nenhuma gravacao em placa foi feita.