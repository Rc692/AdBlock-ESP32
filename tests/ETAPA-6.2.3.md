# Etapa 6.2.3 — harness host e Playwright

## Execução

Harness C++ (PowerShell, MSVC x64, C++17):

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\tests\host\run-host-tests.ps1
```

Playwright/Chromium. Os caminhos abaixo correspondem à preparação de ferramentas desta máquina. Inicie o servidor local em um terminal:

```powershell
$env:PLAYWRIGHT_BROWSERS_PATH='D:\Projetos\tools\adblock-test-tools\browsers'
$node='D:\Projetos\tools\adblock-test-tools\node-v26.15.1-win-x64\node.exe'
& $node .\tests\playwright\server.cjs
```

Em outro terminal, execute:

```powershell
$env:PLAYWRIGHT_BROWSERS_PATH='D:\Projetos\tools\adblock-test-tools\browsers'
$env:NODE_PATH='D:\Projetos\tools\adblock-test-tools\playwright\node_modules'
$node='D:\Projetos\tools\adblock-test-tools\node-v26.15.1-win-x64\node.exe'
& $node D:\Projetos\tools\adblock-test-tools\playwright\node_modules\@playwright\test\cli.js test --config .\tests\playwright\playwright.config.cjs
```

Para verificar sintaxe JS, execute `node --check` nos arquivos em `ui-prototype/scripts` e `tests/playwright`.

## O que foi executado

- MSVC C++17 compilou e executou o `DnsRewriteStore` real de `dns_rewrites.h`. O runner só troca o include `config.h` pelo adaptador host e extrai literalmente métodos selecionados de `dns_server.h` para o harness. Não há cópia alternativa do algoritmo.
- Foram executados 97 checks sobre validação, consulta, wildcard, precedência exata, CNAME local e encadeado, CNAME encaminhado/composição de resposta, NODATA, ciclo/profundidade, limite de 64 registros, persistência/reinicialização, escrita parcial, falha de abertura/escrita/rename, backup, pacotes DNS e `clearCache`.
- Playwright executou 12 testes Chromium com mocks HTTP controlados para a prévia: leitura, busca, add/edit/toggle/delete, limite, loading, 401, 403, desconexão e erro HTTP. Os mocks não validam firmware, autenticação real, CSRF real ou CORS entre origens.
- `node --check` passou nos oito módulos JS da prévia e nos três arquivos CJS de teste/configuração/servidor.

## Adaptadores e limites

`LittleFS.h` é um sistema de arquivos em memória com falhas injetáveis; não é LittleFS físico. `Arduino.h` e `IPAddress.h` fornecem tipos/utilitários host mínimos. UDP é um coletor de pacotes em memória e o envio ao upstream é uma seam observável. Os métodos de parse, validação, criação de registros/respostas, encaminhamento/composição e limpeza de cache foram extraídos da implementação real.

O harness não executa `handleClientPacket()` completo. Portanto, precedência integrada entre captive portal, hostname, política allow/deny, SafeSearch/YouTube, rewrites, cache e upstream ainda precisa de teste de integração/placa. Persistência física, heap/PSRAM em runtime, browser contra sessão real e reinicialização do ESP32 também seguem pendentes. A etapa 6.2 não deve ser marcada como concluída até essas validações.

## Correção encontrada pelo teste

No caminho CNAME local seguido de upstream, o prefixo tinha os bytes do CNAME mas o cabeçalho DNS mantinha ANCOUNT zero. Antes de encaminhar, `dns_server.h` agora escreve o número de respostas locais no cabeçalho; o compositor acrescenta corretamente as respostas upstream. O teste verifica ID, ANCOUNT, ambos os RRs e seus limites.

## Build N16R8 após a correção

Build temporária com as flags do script `build-web-installer-n16r8.bat`, core ESP32 3.3.12, OTA habilitado e partições atuais. Artefato em `%TEMP%\adblock-6.2.3-build\out\AdBlock.ino.bin` (não publicado nem enviado à placa): 1.537.856 bytes. Com `upload.maximum_size=1.572.864`, margem: 35.008 bytes. RAM estática informada pelo compilador: 181.596 bytes de 327.680, restando 146.084 bytes para variáveis locais. Heap/PSRAM dinâmicos não medidos.

O limite de 24.576 bytes continua atendido. Comparado à margem reportada para a build aprovada da Etapa 6.1 (35.024 bytes), a correção custa 16 bytes. Nenhum binário ou tabela de partições em `docs/firmware/esp32s3-n16r8` foi modificado.
