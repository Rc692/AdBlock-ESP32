# Etapa 6.2.4 — resultado da validação física

## Identificação e estado inicial

- Placa respondeu em `adblock-esp32.local` / `192.168.1.2`.
- `/api/status`: firmware 3.3.2, OTA habilitado, Wi-Fi configurado, hostname `adblock-esp32`.
- Firmware voltou após OTA; uptime observado 59 s na primeira leitura pós-upload. Não foi possível verificar hash do app ativo pela API.
- Snapshot autenticado inicial: rewrites 0/64, LittleFS persistente `ok`; uso 798.720/13.500.416 B; proteção `on`; SafeSearch `false`; YouTube restrict `0`.
- Heap livre inicial: 43.256/217.344 B. PSRAM livre: 8.359.732/8.388.608 B.
- Não foi identificada porta serial ESP32: `arduino-cli board list` mostrou COM1, COM10 e COM11 como desconhecidas. Nenhuma porta foi aberta; não há log serial físico.

## Resultados DNS e persistência

Seis rewrites de laboratório foram criadas por POST autenticado e persistidas: A, AAAA, CNAME local, CNAME encaminhado, wildcard e exata. As respostas reais observadas:

| Caso | Resultado |
|---|---|
| A | `a-624.lab.invalid` → `192.0.2.61`; após edição, → `192.0.2.64`. |
| AAAA | `aaaa-624.lab.invalid` → `2001:db8::61`. |
| CNAME local | `alias-624.lab.invalid` → `a-624.lab.invalid`, com consulta A resolvida para o endereço do destino. |
| CNAME upstream | `upstream-624.lab.invalid` → `example.com`; resposta A do upstream recebida. |
| Wildcard multinível | `x.y.wild-624.lab.invalid` → `192.0.2.62`. |
| Exata versus wildcard | `exact.wild-624.lab.invalid` → `192.0.2.63`. |
| NODATA | Consulta AAAA para nome com apenas A: RCODE NOERROR, zero answers. |
| Sem rewrite | `example.net` resolveu via upstream para `104.20.21.8` e `172.66.175.59`. |
| Edição/cache | Depois de alterar A de `.61` para `.64`, consulta seguinte retornou `.64`; persistência `ok`. |
| Toggle | Regra AAAA desativada respondeu NXDOMAIN; reativada por POST HTTP 200 e consulta retornou `2001:db8::61`. |
| Prioridade deny | Deny e rewrite coexistiram para domínio de laboratório; com proteção ativa, resposta foi `0.0.0.0`, não o alvo da rewrite. |
| Proteção pausada | Dashboard confirmou `pause5` e `protectionActive=false`; o mesmo domínio respondeu com o alvo da rewrite. Proteção restaurada a `on/true`; consulta voltou a `0.0.0.0`. |
| SafeSearch/YouTube | Temporariamente ativados: `www.google.com` respondeu `216.239.38.120`; `www.youtube.com` respondeu `216.239.38.119`. Depois restaurados e confirmados `safeSearch=false`, `youtubeRestrict=0`. |
| Persistência após reboot | Após reinicialização normal, `/api/rewrites` retornou `ready=true`, persistência `ok`, 7/64; todas as rewrites e a edição A `.64` estavam presentes. Consulta A pós-reboot retornou `.64`. |

As regras de laboratório e o deny exclusivo do ensaio foram removidos. GET final confirmou rewrites 0/64, persistência `ok` e ausência do deny. LittleFS continuou em 798.720/13.500.416 B.

## Memória e estabilidade

- Após CRUD/consultas: heap livre 43.264 B; PSRAM livre 8.365.784 B; cache 14/64; LittleFS sem aumento observado.
- Após reboot: uptime 1.949 s, heap livre 43.512 B, PSRAM livre 8.364.804 B, proteção `on/true`.
- Após limpeza: heap livre 43.516 B; PSRAM livre 8.364.812 B; LittleFS ainda 798.720 B.
- Valores variaram pouco durante os snapshots. Não foram observadas reinicializações inesperadas nos períodos relatados. Heap mínimo não pôde ser coletado sem serial; as medições acima são amostras de heap livre.

## Web e segurança

- Requests autenticados same-origin do painel para dashboard, settings, regras e rewrites retornaram HTTP 200.
- Mutations autenticadas com `X-Requested-With: AdBlock-ESP32` funcionaram e os estados foram relidos pela API.
- POST de teste sem esse cabeçalho retornou HTTP 403 com erro de proteção CSRF; GET posterior confirmou 0 rewrites e ausência da regra de teste.
- A interface real foi usada pela origem do ESP32. CORS entre origens distintas não foi exercitado; o fluxo suportado é same-origin.

## Limitações e conclusão

DNS UDP expirou no ambiente do agente tanto contra a placa como contra o gateway. As consultas DNS reais acima foram executadas pelo usuário em um cliente LAN e suas saídas foram registradas nesta validação. Não houve falha de LittleFS nem necessidade de recuperação de backup; nenhum cenário de falha física foi provocado.

**A persistência e os caminhos DNS ensaiados foram confirmados fisicamente. A validação não cobre heap mínimo por falta de porta serial identificada, nem CORS cross-origin, nem falhas físicas de escrita/recuperação.** Nenhuma partição foi alterada, nenhum reset de fábrica/formatação foi executado e nenhum binário foi publicado nesta etapa.
