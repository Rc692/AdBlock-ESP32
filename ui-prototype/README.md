# Prévia do painel AdBlock-ESP32

Esta interface é uma prévia independente. Ela não altera nem substitui `web_ui.h` e não inclui os arquivos do protótipo na compilação embarcada.

## Abrir sem o ESP32

Sirva esta pasta com qualquer servidor HTTP estático e abra `index.html`. Sem o firmware, a interface mostra estados indisponíveis, não inventa métricas e informa que a API não está disponível. Os formulários e a navegação continuam visíveis para revisão visual.

## Conectar ao firmware

As chamadas usam caminhos relativos `/api/...` e credenciais `same-origin`. Para operar ao vivo, a prévia precisa ser servida pela mesma origem do painel autenticado do ESP32. Uma página hospedada em outro domínio não consegue reutilizar a sessão do dispositivo.

## Integrações implementadas

- Dashboard, proteção e telemetria via `/api/dashboard` e `/api/protection`.
- Consultas via `/api/querylog`.
- Listas, sincronização e regras via `/api/lists`, `/api/lists/toggle`, `/api/lists/add`, `/api/lists/delete`, `/api/lists/schedule`, `/api/sync/start`, `/api/sync/status`, `/api/rules`, `/api/rules/add` e `/api/rules/remove`.
- Dispositivos observados e nomes/ícones via `/api/dashboard` e `/api/clients/rename`.
- Controles parentais via `/api/rules`, `/api/parental` e `/api/filters/toggle`.
- Configuração de rede, DNS, AP, retenção e conta via `/api/settings`, `/api/settings/network`, `/api/settings/dns`, `/api/settings/ap`, `/api/settings/retention` e `/api/settings/account`.
- Cache, estatísticas, reinicialização, restauração e OTA via `/api/cache/clear`, `/api/system/reset-stats`, `/api/system/reboot`, `/api/system/factory-reset` e `/api/system/firmware`.
- Busca de redes via `/api/wifi/scan`.

Os endpoints são definidos em `web_server.h`. O protótipo não adiciona controles para backup, restauração de backup ou LEDs, pois não há API correspondente no firmware atual.
