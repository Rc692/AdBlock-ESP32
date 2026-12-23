# CONTEXTO_PROJETO.md

# Projeto AdBlock-ESP32 versão otimizada — MODULO ESP32-S3 N16R8

## 1. Objetivo do projeto

O objetivo é utilizar o projeto original AdBlock-ESP32 como base para construir uma versão otimizada para o hardware ESP32-S3 N16R8.

Repositório original usado como base:
https://github.com/celobytes/AdBlock-ESP32

Repositório deste fork:
https://github.com/Rc692/AdBlock-ESP32

Instalador Web:
https://rc692.github.io/AdBlock-ESP32/

A intenção é transformar o ESP32 em um servidor DNS dedicado à filtragem de domínios, anúncios, rastreadores e conteúdo indesejado.

O projeto deve priorizar:
- Baixa latência.
- Estabilidade 24 horas por dia.
- Baixo consumo de memória.
- Eficiência no processamento DNS.
- Facilidade de administração.
- Segurança.
- Compatibilidade com o firmware original.

## 2. Hardware escolhido

Placa prevista:

ESP32-S3-WROOM-1-N16R8

Especificações anunciadas:
- Processador dual-core até 240 MHz.
- 16 MB de Flash.
- 8 MB de PSRAM.
- Wi-Fi 2,4 GHz.
- Bluetooth BLE.
- Duas portas USB-C na placa de desenvolvimento.
- Conversor USB CH343P.
- LED RGB WS2812B.

Modelo da placa anunciado:
YD-ESP32-23 V1.3.

IMPORTANTE:
As especificações ainda precisam ser verificadas fisicamente.

Não presumir que a PSRAM esteja habilitada ou que toda a Flash esteja aproveitada pelo firmware.

## 3. Rede doméstica

Roteador principal:

TP-Link Archer.

A função continuará sendo:
- Roteamento.
- Wi-Fi.
- Rede cabeada.
- Distribuição de endereços IP.
- Conexão com a internet.

O ESP32 será um equipamento independente, responsável exclusivamente pela filtragem DNS.

Quantidade aproximada de dispositivos:
- 3 Smart TVs.
- 4 celulares ou outros dispositivos.
- 2 computadores.
- Possibilidade de expansão.

### Arquitetura desejada

O ESP32 deverá funcionar como servidor DNS independente conectado à rede doméstica.

Preferência inicial:
- Não alterar o DNS DHCP do AX53.
- Configurar manualmente o DNS dos dispositivos que utilizarão o filtro.
- Manter os equipamentos conectados por Wi-Fi ou Ethernet.
- Não colocar o ESP32 no caminho do tráfego normal da internet.

Observação:
O DNS manual por dispositivo permite manter o AX53 sem alterações no DNS. Para proteção automática de todos os dispositivos, será necessário avaliar outra arquitetura.

## 4. Projeto original

Arquivos principais identificados:

- AdBlock.ino
- config.h
- dns_server.h
- hash_engine.h
- stats.h
- web_server.h
- web_ui.h
- logo_assets.h
- README.md
- build-web-installer.bat

O projeto original já possui:
- Suporte a várias famílias ESP32.
- Servidor DNS.
- DNS over HTTPS (DoH).
- Motor de hash de 64 bits.
- Bloom Filter de 16 KB.
- Cache DNS LRU de 32 entradas.
- Listas de bloqueio.
- Filtros AdGuard.
- URLHaus.
- HaGeZi.
- Controle parental.
- SafeSearch.
- Agendamento de bloqueios.
- Descoberta de dispositivos.
- Painel administrativo Web.
- Reconexão automática Wi-Fi.
- Watchdog.

Essas funcionalidades devem ser preservadas.

## 5. Objetivos da otimização N16R8

### 5.1 Flash de 16 MB

Investigar:
- Configuração atual das partições.
- Aproveitamento dos 16 MB.
- Espaço disponível para firmware.
- Espaço disponível para LittleFS.
- Possibilidade de armazenar listas maiores.
- Estratégia de atualização do firmware.

O README original recomenda, para builds genéricos:

No OTA (2MB APP/2MB SPIFFS).

A variante ESP32-S3 N16R8 usa a tabela OTA dedicada: ota_0 e ota_1 com 1.5 MB cada, otadata e o mesmo LittleFS/spiffs no mapa original. Essa variante só deve ser aplicada por uma instalação USB inicial.

No painel, a atualização OTA aceita somente o binário da aplicação `docs/firmware/esp32s3-n16r8/adblock-esp32.bin`, máximo de 1.5 MB. Não enviar bootloader, tabela de partições, boot_app0 ou binário de outro modelo/esquema pelo painel. Arquivo errado ou procedimento incorreto pode exigir reinstalação pelo USB e reconfiguração da rede/conta.

Não alterar o esquema da variante sem analisar os requisitos de inicialização, rollback, armazenamento e compatibilidade do instalador Web.

### 5.2 PSRAM de 8 MB

Verificar:
- Detecção da PSRAM.
- Inicialização correta.
- Quantidade real de memória disponível.
- Compatibilidade com o core ESP32 utilizado.
- Possibilidade de utilização pelo motor de listas.

Avaliar o uso da PSRAM para:
- Buffers de processamento.
- Sincronização de listas.
- Estruturas auxiliares.
- Operações que não precisam ficar na RAM interna.

Não transferir automaticamente todas as estruturas para PSRAM.

A memória interna deve continuar disponível para tarefas críticas e operações de baixa latência.

### 5.3 Motor DNS

Analisar:
- Cache atual de 32 entradas.
- Consultas simultâneas.
- Consultas pendentes.
- Tempo de resposta.
- Consumo de RAM.
- Processamento do Bloom Filter.
- Busca de hashes.
- Consultas DoH.
- Tratamento de falhas de conexão.

Não aumentar o cache ou a quantidade de consultas simultâneas sem testes comparativos.

### 5.4 Listas de bloqueio

Objetivos:
- Melhorar a capacidade de armazenamento.
- Manter a velocidade das consultas.
- Evitar consumo excessivo de RAM.
- Melhorar a sincronização das listas.
- Preservar a integridade dos dados.

Investigar a capacidade real antes de aumentar o limite de domínios.

### 5.5 Estabilidade

O dispositivo deverá funcionar continuamente.

Avaliar:
- Watchdog.
- Reconexão Wi-Fi.
- Falhas de DNS upstream.
- Falta de memória.
- Fragmentação de heap.
- Reinicializações inesperadas.
- Temperatura e consumo energético, quando mensuráveis.

## 6. Regras de filtragem desejadas

O sistema deverá permitir administrar:

- Lista de domínios permitidos (Allowlist).
- Lista de domínios bloqueados (Blocklist).
- Bloqueio de anúncios.
- Bloqueio de rastreadores.
- Bloqueio de domínios maliciosos.
- Categorias de conteúdo.
- Exceções personalizadas.

Também investigar a possibilidade de políticas individuais por dispositivo.

IMPORTANTE:
Não presumir que o firmware original já oferece regras individuais de Allowlist e Blocklist por dispositivo.

Verificar a implementação existente antes de propor alterações.

## 7. Latência e desempenho

A prioridade é manter o impacto mínimo na rede.

O ESP32 será utilizado somente para consultas DNS.

Não deverá funcionar como roteador, gateway ou intermediário do tráfego normal.

Realizar testes comparativos de:
- Consulta DNS com filtro ativo.
- Consulta DNS com cache.
- Consulta DNS sem cache.
- Domínios permitidos.
- Domínios bloqueados.
- Consultas simultâneas.
- Resposta DoH.
- Reconexão após queda de Wi-Fi.

Não confundir tempo de resposta DNS com velocidade de download e upload.

## 8. Ferramentas de desenvolvimento

Ambiente previsto:
- Windows.
- Visual Studio Code.
- Extensão Codex da OpenAI.
- Arduino IDE 2.
- Pacote oficial ESP32 da Espressif.
- Git.

O projeto será versionado com Git.

Manter uma cópia original e outra de desenvolvimento.

Estrutura sugerida:

AdBlock-ESP32/
  CONTEXTO_PROJETO.md
  original/
  desenvolvimento/
  testes/
  documentacao/

Adaptar a estrutura conforme a organização real do repositório, evitando duplicar desnecessariamente arquivos grandes.

## 9. Regras obrigatórias para o uso da IA de programação

Antes de qualquer alteração:

1. Ler este documento.
2. Analisar a estrutura completa do repositório.
3. Identificar o funcionamento original.
4. Identificar as configurações específicas do ESP32-S3.
5. Verificar o uso atual de Flash e PSRAM.
6. Apresentar um relatório técnico.
7. Explicar os riscos de cada alteração.
8. Aguardar autorização antes de modificar arquivos.

Nunca:
- Apagar funcionalidades originais sem autorização.
- Alterar o firmware de todas as famílias ESP32 sem necessidade.
- Modificar o instalador Web sem analisar suas dependências.
- Aumentar limites de memória sem medições.
- Remover mecanismos de segurança.
- Substituir arquivos originais sem backup.
- Inventar funcionalidades que não existem no código.

Todas as alterações deverão ser documentadas.

## 10. Primeira tarefa do Codex

Quando abrir este projeto, executar somente uma análise técnica.

Investigar:

1. Estrutura completa do código.
2. Configuração atual de compilação do ESP32-S3.
3. Tabela de partições.
4. Suporte a Flash de 16 MB.
5. Suporte a PSRAM de 8 MB.
6. Consumo atual de RAM.
7. Funcionamento do DNS.
8. Motor de hashes e Bloom Filter.
9. Cache DNS.
10. Possíveis melhorias de desempenho.

Entregar um relatório com:

- Situação atual.
- Problemas encontrados.
- Melhorias recomendadas.
- Arquivos que precisariam ser modificados.
- Riscos de compatibilidade.
- Plano de testes.

Não realizar alterações nesta primeira etapa.

## 11. Objetivo final

Construir uma versão estável do AdBlock-ESP32 otimizada para ESP32-S3 N16R8.

O equipamento deverá funcionar como filtro DNS independente na rede doméstica, mantendo o roteador responsável pelo roteamento.

Prioridades, nesta ordem:

1. Estabilidade.
2. Compatibilidade.
3. Baixa latência.
4. Eficiência de memória.
5. Capacidade de listas.
6. Facilidade de manutenção.

Preservar sempre o projeto original como referência.

---
