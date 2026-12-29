# Inventário de preservação do redesign

Este inventário foi feito na branch `redesign` antes de alterar a apresentação. O redesign deve preservar estes caminhos e comportamentos.

## Arquivos e responsabilidades

- `docs/index.html`: página pública do GitHub Pages. Contém o instalador Web USB, apresentação, compatibilidade, instruções, guia interativo de DNS, FAQs e seleção PT/EN.
- `docs/assets/css/site.css` e `docs/assets/js/site.js`: CSS e JavaScript separados da página pública. O JavaScript existente foi movido preservando seu conteúdo e ampliado com navegação móvel, preview de acesso ao painel, acessibilidade das abas, idioma e animações respeitando redução de movimento.
- `docs/index-before-redesign.html`: cópia da página anterior, preservada como referência durante o redesign.
- `docs/manifest.json`: instalador geral ESP Web Tools, versão 3.2.0, com detecção por `chipFamily` e 5 variantes.
- `docs/manifest-n16r8.json`: instalador dedicado ESP32-S3 N16R8, versão 3.3.0.
- `docs/firmware/<variante>/{bootloader.bin,partitions.bin,boot_app0.bin,adblock-esp32.bin}`: imagens referenciadas nos manifests. Todos os arquivos existem no checkout.
- `build-web-installer.bat`: compila e copia as 5 variantes gerais aos caminhos de `docs/firmware/`.
- `build-web-installer-n16r8.bat`: build dedicado N16R8 com partição OTA e PSRAM OPI.
- `docs/assets/`: logo, diagrama de placa, porta serial e fluxo de configuração do celular.
- `web_ui.h`: painel real servido pelo ESP32; contém setup, autenticação, dashboard, listas, regras, filtros, parental, logs e configurações. Não é a página GitHub Pages.
- `web_server.h`: rotas HTTP existentes do painel, autenticação, segurança, API e OTA.
- `AdBlock.ino`, `config.h`, `dns_server.h`, `hash_engine.h`, `stats.h`, `partitions_n16r8.csv`, `logo_assets.h`: firmware, DNS, armazenamento/configuração, estatísticas, partições e recursos compilados. A lógica desses arquivos não foi alterada.
- `web_ui.h`: painel real compilado na placa. Nesta branch, somente o CSS visual recebeu acabamento; o HTML funcional, IDs, JavaScript e contratos de API ficaram intactos. Essa melhoria visual entra na placa após compilar/gravar o firmware.
- `README.md`: instalação, configuração da rede, OTA, recuperação e compilação.

## Instalador Web USB

`docs/index.html` carrega `esp-web-tools@10` e mantém dois elementos `esp-web-install-button`:

1. `manifest="manifest.json"` para ESP32, ESP32-C3, ESP32-S2, ESP32-S3 e ESP32-C6.
2. `manifest="manifest-n16r8.json"` para ESP32-S3 N16R8.

O navegador/ESP Web Tools faz a detecção automática do chip, solicita a porta pela Web Serial API e grava os segmentos na ordem e offsets do manifesto. Os botões/slots atuais incluem `activate`, `unsupported` e `not-allowed`. O feedback próprio observa conexão/desconexão em `navigator.serial` e o diálogo do componente via `MutationObserver`, atualizando as quatro etapas e os estados de erro/conclusão.

Manter Chrome/Edge, HTTPS, mensagens de porta/cabo, a experiência de celular, a configuração posterior em `AdBlock-ESP32-Setup`/`192.168.4.1` e os dois manifests. Não instalar por meio de um fluxo alternativo.

## Manifestos e endereços/offsets verificados

### `docs/manifest.json`

| Chip | Bootloader | Partições | boot_app0 | Firmware |
| --- | --- | --- | --- | --- |
| ESP32 | `firmware/esp32/bootloader.bin` @ 4096 | `firmware/esp32/partitions.bin` @ 32768 | `firmware/esp32/boot_app0.bin` @ 57344 | `firmware/esp32/adblock-esp32.bin` @ 65536 |
| ESP32-C3 | `firmware/esp32c3/bootloader.bin` @ 0 | `firmware/esp32c3/partitions.bin` @ 32768 | `firmware/esp32c3/boot_app0.bin` @ 57344 | `firmware/esp32c3/adblock-esp32.bin` @ 65536 |
| ESP32-S2 | `firmware/esp32s2/bootloader.bin` @ 4096 | `firmware/esp32s2/partitions.bin` @ 32768 | `firmware/esp32s2/boot_app0.bin` @ 57344 | `firmware/esp32s2/adblock-esp32.bin` @ 65536 |
| ESP32-S3 | `firmware/esp32s3/bootloader.bin` @ 0 | `firmware/esp32s3/partitions.bin` @ 32768 | `firmware/esp32s3/boot_app0.bin` @ 57344 | `firmware/esp32s3/adblock-esp32.bin` @ 65536 |
| ESP32-C6 | `firmware/esp32c6/bootloader.bin` @ 0 | `firmware/esp32c6/partitions.bin` @ 32768 | `firmware/esp32c6/boot_app0.bin` @ 57344 | `firmware/esp32c6/adblock-esp32.bin` @ 65536 |

### `docs/manifest-n16r8.json`

| Chip | Bootloader | Partições | boot_app0 | Firmware |
| --- | --- | --- | --- | --- |
| ESP32-S3 | `firmware/esp32s3-n16r8/bootloader.bin` @ 0 | `firmware/esp32s3-n16r8/partitions.bin` @ 32768 | `firmware/esp32s3-n16r8/boot_app0.bin` @ 57344 | `firmware/esp32s3-n16r8/adblock-esp32.bin` @ 65536 |

Offsets estão em bytes. Os paths relativos são resolvidos desde `docs/`, a pasta de publicação do GitHub Pages. Versões, offsets e paths foram lidos dos JSONs e os arquivos de destino foram encontrados no checkout.

## JavaScript e interações atuais da página

O JavaScript original de `docs/index.html` governa os estados do instalador, a detecção serial, a observação do diálogo, cópia para clipboard com fallback, acordeões, IP dinâmico no guia, abas por dispositivo e tradução PT/EN. Separar em arquivo externo é permitido apenas mantendo o comportamento e as strings/IDs traduzidos.

## Conteúdo e funcionalidades a preservar

- Header com logo, link do GitHub e PT/EN.
- Hero e instalador geral e N16R8, barra de quatro etapas, estados e avisos de erro/HTTPS/ausência de suporte.
- Compatibilidade ESP32, C3, S2, S3 e C6, requisitos e ilustração.
- Ajuda de seleção da porta e dicas de Windows/BOOT/USB.
- Passos para conectar o ESP32 ao Wi-Fi pelo celular, usar `192.168.4.1` e reservar IP estático.
- Guia dinâmico por Roteador, Windows, Android, iPhone/iPad e Smart TV, edição/cópia de IP.
- FAQ de porta, abertura do painel e reset.
- Descrições existentes de hash/listas, DoH, controle parental, rastreamento nativo, dispositivos e operação 24/7.
- Apresentação e chamadas de contribuição adicionadas à página.
- Painel embarcado e todas as suas integrações continuam funcionais e reais; não criar dados simulados nem endpoints novos.

## Rotas atuais do firmware (não inventar nem renomear)

- `/`, `/logo-full.png`, `/logo-icon.png`, `/favicon.ico`.
- `/api/status`, `/api/dns/diagnostics.csv`.
- Setup/autenticação: `/api/setup/account`, `/api/setup/wifi`, `/api/setup/finish`, `/api/login`, `/api/logout`, `/api/wifi/scan`.
- Dashboard/uso: `/api/dashboard`, `/api/clients/rename`, `/api/protection`, `/api/querylog`.
- Listas/sync: `/api/lists`, `/api/lists/toggle`, `/api/lists/add`, `/api/lists/delete`, `/api/lists/schedule`, `/api/sync/start`, `/api/sync/status`.
- Regras/filtros/parental: `/api/rules`, `/api/parental`, `/api/filters/toggle`, `/api/filters/check`, `/api/rules/add`, `/api/rules/remove`.
- Configuração/sistema: `/api/settings`, `/api/settings/dns`, `/api/settings/retention`, `/api/settings/ap`, `/api/cache/clear`, `/api/settings/network`, `/api/settings/account`, `/api/system/reset-stats`, `/api/system/reboot`, `/api/system/factory-reset`, `/api/system/firmware` (quando OTA está compilado).

O painel atual usa essas rotas para status, contadores, latência/cache, clientes, listas, logs, controles, conta, rede, DNS e OTA. Mudança visual deve manter IDs, handlers e contratos de API já associados a cada controle. O CSS visual de `web_ui.h` foi ajustado sem mexer nessas ligações.

## Lista de validação do redesign

- Consulte `REDESIGN_TESTS.md` para os resultados e as validações ainda dependentes de navegador com porta serial e placa física.
