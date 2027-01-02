# Etapa 6.2.4 — preparação e validação física

## Evidência coletada

Verificações feitas em 2027-01-01, aproximadamente 23:34 BRT. Nenhuma escrita, atualização, reinicialização ou alteração de regra/configuração foi enviada.

| Verificação | Resultado observado |
|---|---|
| Resolução mDNS | `adblock-esp32.local` resolveu para `192.168.1.2` (também retornou IPv6 link-local). |
| Identidade antes de upload | `GET http://192.168.1.2/api/status` respondeu HTTP 200: `firmwareVersion=3.3.2`, `accountCreated=true`, `wifiConfigured=true`, `apMode=false`, `otaSupported=true`, `authenticated=false`, `ip=192.168.1.2`, `resetReason=3`, `uptimeSec=7118`, `totalHashes=96000`, `hostname=adblock-esp32`. |
| Identidade após confirmação do upload | Nova leitura pública de `/api/status` respondeu HTTP 200 com `firmwareVersion=3.3.2`, `resetReason=3` e `uptimeSec=59`. O uptime curto confirma reinicialização recente; o usuário informou que a atualização foi concluída e o dispositivo voltou a funcionar. |
| API autenticada | GETs diretos fora da sessão retornaram 401. Depois, o usuário forneceu pelo navegador autenticado o snapshot redigido abaixo. Não foram tentadas credenciais. |
| Snapshot autenticado enviado pelo usuário | HTTP 200 em todos: versão 3.3.2, uptime 573 s; dashboard: heap livre 43.256 B de 217.344 B, PSRAM livre 8.359.732 B de 8.388.608 B, LittleFS usado 798.720 B de 13.500.416 B, proteção `on`, SafeSearch desativado, YouTube restrict 0, 1.596 consultas, 493 bloqueadas, cache 15/64; rewrites `ready=true`, persistência `ok`, uso 0/64; config: cache ligado, bloqueio IPv6 ligado, retenção 30 dias. Este é o baseline recebido; não indica que operações de CRUD ou persistência já tenham sido testadas. |
| CRUD físico de criação | Seis regras de laboratório A, AAAA, CNAME local, CNAME upstream, wildcard e exata foram aceitas via API autenticada. GET subsequente informou `persistence=ok`, uso 6/64 e os seis destinos/estados esperados. Nenhuma regra anterior foi alterada. |
| DNS físico A/AAAA/CNAME/wildcard | Consultas enviadas pelo usuário ao servidor 192.168.1.2 retornaram A `192.0.2.61`, AAAA `2001:db8::61`, CNAME local `alias-624.lab.invalid → a-624.lab.invalid`, CNAME upstream `upstream-624.lab.invalid → example.com` com A de `example.com`, wildcard multinível `x.y.wild-624.lab.invalid → 192.0.2.62` e exato `exact.wild-624.lab.invalid → 192.0.2.63`. Logs completos foram fornecidos pelo usuário nesta conversa. |
| DNS NODATA e caminho normal | `a-624.lab.invalid` consultado como AAAA retornou RCODE `NOERROR`, zero answers/authority/additional; o CNAME local consultado como A retornou `a-624.lab.invalid` com `192.0.2.61`; consulta sem rewrite a `example.net` retornou A `104.20.21.8` e `172.66.175.59`. A saída também contém PTR auxiliar do `nslookup`, sem relação com a pergunta AAAA. |
| Edição/cache | API autenticada editou somente `a-624.lab.invalid` de `192.0.2.61` para `192.0.2.64`. GET confirmou destino novo, enabled e persistência `ok`; `nslookup` subsequente retornou `192.0.2.64`. O firmware limpa o cache após mutação bem-sucedida. |
| Memória após CRUD/consultas | Dashboard: heap livre 43.264 B de 217.344 B, PSRAM livre 8.365.784 B de 8.388.608 B, LittleFS 798.720/13.500.416 B, cache 14/64, totalQueries 1.752. Comparado ao snapshot inicial, heap livre variou +8 B e ocupação LittleFS não mudou. Mínimo de heap ainda não medido; depende do log serial. |
| Estado AAAA após tentativa | GET autenticado confirmou `aaaa-624.lab.invalid` com alvo `2001:db8::61`, `enabled=false`, persistência `ok` e uso 6/64. A consulta AAAA retornou NXDOMAIN. O script de toggle anterior abortou antes do POST; não há evidência de qual ação desativou a regra. |
| Toggle AAAA | POST autenticado `enabled=1` respondeu HTTP 200/`ok=true`; GET confirmou `enabled=true` e persistência `ok`; a consulta física retornou `2001:db8::61`. Junto ao NXDOMAIN observado quando desativada, a transição ativa/inativa está demonstrada, embora a ação anterior que deixou a regra desativada não tenha log conhecido. |
| Precedência deny/rewrite | Criada regra deny de laboratório e rewrite A para `deny-624.lab.invalid` (`192.0.2.65`). GET confirmou ambas persistidas; com proteção ativa, a consulta DNS retornou `0.0.0.0`. Bloqueio prevaleceu sobre rewrite. |
| Proteção pausada/restaurada | Dashboard informou `pause5`/`false`; consulta com deny + rewrite retornou `192.0.2.65`. O timer ainda não havia disparado quando medido. Restauração manual autenticada respondeu HTTP 200/`ok=true`; dashboard confirmou `protectionMode=on`, `protectionActive=true`. A consulta DNS bloqueada pós-restauração ainda está pendente. |
| USB/serial | `arduino-cli board list` mostrou COM1, COM10 e COM11 como “Serial Port Unknown”; nenhuma foi identificada como ESP32-S3. Consultas WMI para descrição da porta foram negadas pelo ambiente. Nenhuma porta foi aberta. |
| DNS real | Pacotes UDP A (`example.com`, ID `0x6241`) e AAAA (ID `0x6242`) para `192.168.1.2:53` expiraram após 2,5 s. Uma consulta `nslookup` ao gateway `192.168.1.1` também expirou. O ambiente não consegue validar DNS UDP; isso não demonstra, por si só, falha do DNS da placa. |

## Binário candidato

A build N16R8 da Etapa 6.2.3 está em `%TEMP%\adblock-6.2.3-build\out\AdBlock.ino.bin`:

- Tamanho: 1.537.856 bytes.
- SHA-256: `E12AE65C6C3DBCDC9CAF4FFA52ED8242E9343A5017CACE5E0E811A325A690342`.
- Versão compilada: 3.3.2.
- FQBN: `esp32:esp32:esp32s3:CDCOnBoot=cdc,FlashMode=dio,FlashSize=16M,PartitionScheme=no_ota,PSRAM=opi`; flags de OTA N16R8 habilitadas.
- Partições do projeto: slots `ota_0` e `ota_1` de `0x180000` e LittleFS na partição `spiffs`. Nenhuma tabela foi alterada.

O endpoint público informa a versão 3.3.2, igual à versão do candidato, mas não informa hash do app ativo. Portanto não foi possível confirmar identidade binária exata. O `docs/firmware/esp32s3-n16r8/adblock-esp32.bin` publicado tem hash `AC5C148CE81F1E33D7F1AA7835BB8D2DE08E9F956E5A3117C03E7DFA2B332925`, diferente do candidato. Nenhum binário publicado foi substituído.

## Limites atuais

Não foi possível registrar o estado original de `/api/rewrites`, `/api/settings`, `/api/rules`, estatísticas, heap, PSRAM ou ocupação LittleFS porque os endpoints autenticados retornam 401 sem sessão. Também não há porta serial identificada para capturar `[FS]`/`[MEM]` ou ler um backup de flash. Nenhuma regra foi criada e não houve reboot. A interface web real não foi exercitada além da identificação do firmware e da resposta 401.

## Roteiro seguro ao retomar

1. Abrir `http://adblock-esp32.local/` em um navegador na mesma LAN e autenticar localmente. Não enviar senha ou cookie `sid` no chat.
2. Com a sessão do próprio navegador, salvar respostas sem segredos de `GET /api/status`, `/api/dashboard`, `/api/settings`, `/api/rules` e `/api/rewrites`. Registrar hora, total/capacidade de regras, `fsUsed/fsTotal`, `freeHeap`, `freePsram`, `uptimeSec`, estado de proteção e configurações SafeSearch/YouTube. Guardar esses dados localmente para restauração.
3. Confirmar que o valor inicial de rewrites e a lista de bloqueios estão preservados. Criar somente nomes de laboratório novos, por exemplo:
   - `a-624.lab.invalid` → A `192.0.2.61`;
   - `aaaa-624.lab.invalid` → AAAA `2001:db8::61`;
   - `alias-624.lab.invalid` → CNAME `a-624.lab.invalid`;
   - `upstream-624.lab.invalid` → CNAME `example.com`;
   - `*.wild-624.lab.invalid` → A `192.0.2.62`, mais um registro exato de laboratório com outro IP.
4. Testar cada alteração antes e depois de reler `/api/rewrites`. Editar e excluir somente registros criados nesta rodada. Interromper se o estado recebido não corresponder ao esperado.
5. De um cliente na LAN cujo transporte UDP DNS funcione, consultar diretamente `192.168.1.2` (porta 53). Guardar pacote/resposta e testar A, AAAA, CNAME local e upstream, wildcard multinível, exato, NODATA e nome sem regra. Fazer as consultas antes e depois de uma edição para observar invalidação do cache.
6. Para prioridade de bloqueio, selecionar primeiro um domínio já existente em `/api/rules` e confirmar que ele não coincide com regra de laboratório. Não adicionar nem remover uma regra de bloqueio preexistente. Para proteção pausada, usar a pausa temporária da interface só durante uma consulta de laboratório e reativar imediatamente. Registrar o estado SafeSearch/YouTube e não mudar esses recursos durante o ensaio.
7. Capturar `/api/dashboard` antes, durante e após CRUD. Ele fornece `freeHeap`, `totalHeap`, `freePsram`, `totalPsram`, `fsUsed` e `fsTotal`. O heap mínimo disponível no firmware é mostrado no boot serial (`[MEM] heap minimo`); sem serial, esse valor não pode ser medido.
8. Depois de confirmar que todas as regras de laboratório estão gravadas e que a lista original permanece idêntica, fazer reinicialização normal autenticada. Relê-las após o boot. Não usar reset de fábrica, formatação ou interrupção de energia.
9. Para recuperação, manter o JSON original de rewrites/regras/configuração e remover apenas as chaves exclusivas de laboratório. Não há endpoint HTTP para baixar a imagem LittleFS ou o app atualmente instalado. O `esptool v5.3.1` já instalado documenta `read-flash [ADDRESS] [SIZE] [OUTPUT]`. Depois que uma porta de dados for identificada e em uma janela em que a reinicialização da placa seja aceitável, uma cópia integral somente leitura pode ser feita assim:

   ```powershell
   $esptool="$env:LOCALAPPDATA\Arduino15\packages\esp32\tools\esptool_py\5.3.1\esptool.exe"
   & $esptool --chip esp32s3 --port COMx --baud 460800 read-flash 0x0 0x1000000 .\esp32s3-n16r8-before-test.bin
   Get-FileHash .\esp32s3-n16r8-before-test.bin -Algorithm SHA256
   ```

   `COMx` é um marcador; não usar até confirmar a porta física. Guardar os 16 MiB fora de `docs/firmware`. Essa leitura não foi executada porque nenhuma porta do ESP32 foi identificada. Antes de OTA, não assumir que um binário publicado corresponde ao firmware ativo. Preservar o slot de partição e o painel antigo.

## Estado

**A validação física não está aprovada nem concluída.** Criação, A/AAAA, CNAME, wildcard, exata, NODATA, consulta normal, edição/cache, transição AAAA desativada/ativada, bloqueio prevalecendo sobre rewrite e rewrite funcionando durante pausa passaram. Falta confirmar restauração da proteção, reboot/persistência, remoção segura das regras de laboratório e heap mínimo.
