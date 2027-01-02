# Validação física de persistência — ESP32-S3 N16R8

## Estado da tentativa

Nenhuma placa ESP32 ou interface USB serial foi detectada neste ambiente. A enumeração do Windows mostrou COM1 e os modems Bluetooth COM10/COM11; não apareceu porta USB serial, CP210x ou CH340. Nenhuma porta foi aberta. Não houve acesso ao LittleFS, gravação, reinicialização ou alteração de configuração.

## Preparação obrigatória

1. Conectar a placa por USB e identificar a porta de dados (não usar COM1 nem COM10/COM11 sem confirmação do dispositivo).
2. Confirmar que a placa está executando o firmware compilado na etapa 4. A compilação temporária não foi gravada automaticamente. Se for necessário gravar o firmware, guardar antes uma cópia do firmware atualmente instalado e confirmar com o responsável que a atualização pode interromper o serviço.
3. Abrir o monitor serial a 115200 baud, capturar o boot completo e salvar o log original.
4. Confirmar no boot `[FS] LittleFS: ... bytes usados` e as linhas `[MEM]`. A linha de erro de montagem deve estar ausente. Se LittleFS falhar, parar sem formatar.
5. Pela interface existente, exportar para um arquivo local as respostas GET de `/api/settings`, `/api/lists`, `/api/rules` e `/api/dashboard`. Registrar data/hora, IP, heap e PSRAM. Não exportar cookies, tokens ou senhas.
6. Registrar manualmente os nomes atuais de dispositivos que serão usados no ensaio. A senha Wi-Fi não é retornada por `/api/settings`; não alterar SSID/senha na primeira rodada.

## Sequência segura

Executar uma etapa por vez e guardar request, resposta, horário e log serial. Usar a interface embarcada autenticada para preservar cookie e CSRF.

1. **Leitura inicial:** abrir dashboard, listas, regras e configurações. Comparar com os arquivos de referência. Nenhuma escrita.
2. **Configuração reversível:** alterar somente `cacheEnabled` (ou outra opção simples), confirmar HTTP de sucesso, reler `/api/settings`, reiniciar pelo endpoint autenticado e conferir o valor após boot. Restaurar o valor registrado originalmente e repetir leitura/reboot.
3. **Regra personalizada:** escolher um domínio de teste único, confirmar que não existe em `/api/rules`, adicionar, reler, reiniciar e reler. Remover somente a regra criada pelo teste, confirmar ausência e reler após outro boot. Nunca remover regra preexistente.
4. **Nome de dispositivo:** selecionar cliente conhecido, registrar nome/ícone, renomear para um marcador curto, verificar `/api/dashboard`, reiniciar e verificar. Restaurar nome e ícone originais e confirmar novamente. Não usar um cliente sem nome persistido se isso impedir restauração exata.
5. **Estatísticas:** guardar os totais antes do teste, gerar consultas DNS normais, reiniciar pelo endpoint autenticado (que grava estatísticas antes de reiniciar) e comparar após boot. Não usar reset de estatísticas. Os contadores são cumulativos; a diferença esperada precisa ser anotada e não há endpoint funcional para subtrair/restaurar os totais exatos.
6. **Temporários/backups:** observar apenas os logs de recuperação durante boot e o uso total do LittleFS. Não criar, apagar nem renomear arquivos manualmente. Sem endpoint de diagnóstico de arquivos, presença/recuperação individual só poderá ser verificada por instrumentação futura ou teste controlado em unidade de laboratório.
7. **Falha de gravação:** não preencher o LittleFS nem interromper energia durante escrita. Esses métodos podem danificar os dados. Validar respostas de erro com o teste de modelo já executado; uma falha real requer injeção de falha dedicada ou placa/dados descartáveis e autorização específica.
8. **Estabilidade:** após cada etapa, registrar heap livre, heap mínimo, PSRAM livre, uso LittleFS, estado Wi-Fi/DNS e uptime. Manter a placa em operação por pelo menos 10 minutos e verificar reinicializações inesperadas.

## Critérios de parada

- Qualquer erro de montagem, JSON inválido ou divergência não explicada nos valores originais.
- Qualquer resposta de sucesso sem mudança persistida após reboot.
- Qualquer erro de gravação, recuperação, reinicialização repetida ou queda acentuada de heap/PSRAM.
- Se ocorrer uma condição de parada, não repetir a escrita nem tentar formatar; salvar logs e estado para análise.

## Registro dos resultados

| Ensaio | Antes | Resposta | Após reboot | Restaurado | Log/observação |
|---|---|---|---|---|---|
| Montagem LittleFS | Pendente | — | — | — | — |
| Configuração reversível | Pendente | — | — | — | — |
| Regra de teste | Pendente | — | — | — | — |
| Nome/ícone cliente | Pendente | — | — | — | — |
| Estatísticas cumulativas | Pendente | — | — | N/A | — |
| Temporário/backup | Pendente | — | — | N/A | — |
| Falha física de escrita | Não executar nesta rodada | — | — | N/A | — |
| Heap/PSRAM/estabilidade | Pendente | — | — | — | — |
