# Auditoria e compatibilidade do redesign do painel

Branch: `redesign-dashboard` (base `origin/main`, commit `864ffb6`).

## Arquivos auditados

- `web_ui.h`: pagina do painel na constante `WEB_UI_HTML`, armazenada em `PROGMEM`; inclui CSS, HTML e JavaScript.
- `web_server.h`: rotas HTTP, autenticacao, protecao CSRF, respostas JSON e OTA.
- `stats.h`: estatisticas, historico e informacoes de clientes.
- `dns_server.h`: DNS, cache, upstream DoH e metricas de latencia.
- `config.h`: configuracoes persistentes e definicoes de hardware.
- `AdBlock.ino`: inicializacao e integracao dos servicos.

## Escopo da alteracao

Apenas os tokens de cor e as regras CSS visuais em `web_ui.h` mudaram. A estrutura das telas, IDs, eventos, JavaScript, rotas, JSON, autenticacao, CSRF, configuracoes e OTA ficaram intactos. Nenhum endpoint, dado simulado ou dependencia foi adicionado.

Paleta: fundo `#0B0F0D`, sidebar `#101713`, cards `#151E19`, bordas `#26332B`, verde `#35D982`, azul `#399BFF`, texto `#F1F5F2`, texto secundario `#8B9B91`, aviso `#F0B84B` e erro `#F06464`. Foram ajustados botoes, formularios, tabelas, graficos, estados e foco acessivel. Breakpoints e navegacao movel existentes foram preservados.

## Backup

- Arquivo local: `backups/redesign-dashboard-before/web_ui.h`.
- SHA-256 do backup: `FB892F31B1C318CE8F09BAF1AFCDF274C391125B0CEC5C82B98C1DAD956FC3F8`.
- SHA-256 atual: `E3CEB7D0A25E1A76FF91220F5C215060D7F4E98EA671C2D0F017E36354DEEEBD`.
- Tamanho atual: `139682` bytes.

## Compatibilidade

- IDs HTML: 181 antes e depois; conjunto identico.
- Funcoes JavaScript: 84 antes e depois; conjunto identico.
- Bloco JavaScript: identico apos normalizar finais de linha.
- Atributos inline de evento: 80 antes e depois.
- Rotas de `web_server.h`: 44; arquivo sem alteracoes.
- `web_server.h`, `stats.h`, `dns_server.h`, `config.h` e `AdBlock.ino`: sem alteracoes.
- Dashboard continua consumindo os dados reais de `/api/dashboard` e `/api/status` e os contratos existentes das demais telas.

## Validacao

- [x] Branch de trabalho e estado Git verificados.
- [x] Backup criado e hash conferido.
- [x] Inventario das responsabilidades dos arquivos concluido antes da edicao.
- [x] CSS alterado sem modificar JavaScript, IDs, eventos ou rotas.
- [x] `git diff --check` sem erros de whitespace.
- [x] Compilacao ESP32-S3 N16R8 concluida: programa 1.396.707 bytes (88% do limite); RAM global 118.044 bytes (36%). A saida ficou em pasta temporaria; nenhum BIN publicado foi substituido.
- [ ] Conferencia visual em navegador desktop e celular pendente.
- [ ] Login, dados e controles no ESP32, selecao de porta e OTA dependem de navegador e dispositivo fisico; nao foram declarados como testados.