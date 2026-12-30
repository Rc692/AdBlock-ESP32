# Inventário anterior ao redesign minimalista

Branch de trabalho: `minimalist`, criada a partir do `main` publicado (`9331e40`). A branch local `redesign` e a compilação N16R8 existente continuam preservadas separadamente.

## Backup confirmado

Antes de editar a interface foram copiadas e comparadas por SHA-256:

- `docs/index.html` → `backups/minimalist-before-change/index.html`
- `docs/assets/css/site.css` → `backups/minimalist-before-change/site.css`
- `docs/assets/js/site.js` → `backups/minimalist-before-change/site.js`

Os três pares têm hashes idênticos.

## Instalador Web USB

- A home atual carrega `esp-web-tools@10` e contém os dois elementos `esp-web-install-button`.
- Instalador geral: `manifest.json` (ESP32, ESP32-C3, ESP32-S2, ESP32-S3 e ESP32-C6).
- Instalador dedicado: `manifest-n16r8.json` (ESP32-S3 N16R8).
- Os dois manifests, 24 partes BIN e offsets foram listados e verificados em `REDESIGN_INVENTORY.md`; os manifests e arquivos de firmware não fazem parte deste redesign visual.
- `site.js` mantém seleção/estado Web Serial, callback do botão, observação de progresso e erros, cópia de texto, tabs do guia, IP dinâmico, tradução e navegação móvel.
- Continuam necessários HTTPS e Chrome/Edge compatíveis com Web Serial. A placa precisa continuar configurável após o flash em `AdBlock-ESP32-Setup` e `http://192.168.4.1`.

## Conteúdo atual a preservar e destino proposto

| Conteúdo/ação atual | Destino da informação |
| --- | --- |
| Header, hero, dois instaladores e barra de quatro etapas | Home minimalista |
| Explicação da consulta DNS e diagrama simples | Home |
| Recursos de filtros, DoH, cache/sync e painel | Home |
| Preview declarado ilustrativo e link ao painel local real | CTA compacto na home; URL local sem API nova |
| Compatibilidade ESP32/C3/S2/S3/C6, requisitos e ilustração | `hardware.html` |
| Dicas de porta serial, USB, BOOT/RST e erro de browser | `ajuda.html` |
| Configuração inicial no celular, Wi-Fi e IP estático | `instalacao.html` |
| Abas Router, Windows, Android, iPhone/iPad e Smart TV, campo/copiar IP | `dispositivos.html` |
| FAQ, documentação técnica e descrições de recursos restantes | `documentacao.html` e `ajuda.html` |
| Link do GitHub/contribuição e documentação | Footer compacto e página de documentação |
| Painel real compilado em `web_ui.h`, todas as rotas de `web_server.h` | Permanece intacto; somente links documentais no site |

Os arquivos HTML atuais e seus fragmentos DOM são a fonte para as páginas movidas. Conteúdo longo não deve ser apagado até existir no destino e ter PT/EN.

## Comportamento de idioma

- `site.js` mantém dicionários português/inglês e os IDs de conteúdo da home.
- As páginas novas devem usar as traduções existentes sempre que couber e receber chaves completas PT/EN para todo texto novo.
- `?lang=en` deve abrir em inglês; sem esse parâmetro, a página abre em português.

## Painel/API preservados

O monitoramento e controles são servidos pela própria placa; o site público não os simula. `web_ui.h` e `web_server.h` não fazem parte do escopo visual desta branch. A lista completa das rotas reais está em `REDESIGN_INVENTORY.md`.

## Proteção dos artefatos

- Não alterar `docs/manifest.json`, `docs/manifest-n16r8.json`, offsets ou arquivos BIN.
- Não alterar `web_ui.h`, `web_server.h`, firmware, configuração OTA, links públicos ou caminhos dos instaladores.
- Não remover a cópia e o inventário durante esta branch.
