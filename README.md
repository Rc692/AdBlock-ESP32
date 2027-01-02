<p align="center">
  <img src="docs/assets/logo-full.png" alt="AdBlock-ESP32" width="300" />
</p>

<h1 align="center">AdBlock-ESP32</h1>

<p align="center"><strong>Servidor DNS local para filtrar anúncios, rastreadores e domínios maliciosos na rede doméstica.</strong></p>

<p align="center">
  <a href="https://rc692.github.io/AdBlock-ESP32/"><strong>Portal oficial</strong></a> ·
  <a href="https://rc692.github.io/AdBlock-ESP32/#installer"><strong>Instalar pelo navegador</strong></a> ·
  <a href="https://rc692.github.io/AdBlock-ESP32/documentacao.html">Documentação</a> ·
  <a href="https://rc692.github.io/AdBlock-ESP32/ajuda.html">Ajuda</a>
</p>

## O projeto

O AdBlock-ESP32 transforma uma placa ESP32 compatível em um resolvedor DNS para a rede local. Os aparelhos consultam o ESP32; ele aplica listas e regras configuradas, responde pelo cache ou encaminha consultas permitidas ao provedor DNS escolhido, inclusive por DNS sobre HTTPS (DoH).

O filtro atua nas consultas DNS. O tráfego normal dos sites continua passando pelo roteador.

## Recursos

- Listas de anúncios, rastreadores e domínios maliciosos, com regras pessoais de permissão e bloqueio.
- Provedores DoH configuráveis e cache DNS em RAM.
- Controles parentais, SafeSearch e restrições disponíveis no firmware.
- Dashboard local com estatísticas, atividade DNS, latência, estado do DoH e recursos do ESP32.
- Gerenciamento de dispositivos, atualização de listas e, em placas compatíveis, atualização OTA.

![Captura ilustrativa do dashboard AdBlock-ESP32; os dados mostram N/D porque a captura foi feita sem uma placa conectada](docs/assets/dashboard-preview.png)

## Requisitos básicos

- Placa ESP32 com Wi-Fi e pelo menos 4 MB de Flash. O ESP32-S3 N16R8 usa o instalador dedicado.
- Computador com Chrome ou Edge e cabo USB com suporte a dados para a gravação inicial.
- Celular e rede Wi-Fi de 2,4 GHz para concluir a configuração.

## Comece

1. Abra o [portal oficial](https://rc692.github.io/AdBlock-ESP32/).
2. Confira a [compatibilidade de hardware](https://rc692.github.io/AdBlock-ESP32/hardware.html).
3. Use o [instalador Web USB](https://rc692.github.io/AdBlock-ESP32/#installer) adequado à placa.
4. Siga o [guia de instalação e configuração DNS](https://rc692.github.io/AdBlock-ESP32/instalacao.html).

Os guias de roteadores, Windows, Android, iPhone e Smart TV, além de DoH, filtros, controle parental, estatísticas, OTA e recuperação, ficam centralizados na [documentação](https://rc692.github.io/AdBlock-ESP32/documentacao.html) e na [ajuda](https://rc692.github.io/AdBlock-ESP32/ajuda.html).

## Origem

Este repositório é um fork do [DaUmBlock](https://github.com/celobytes/DaUmBlock), adaptado e ampliado para esta versão do AdBlock-ESP32. Consulte o [histórico e contribua pelo GitHub](https://github.com/Rc692/AdBlock-ESP32).
## DNS Rewrites (Etapa 6)

The independent `ui-prototype` now has a DNS Rewrites page. It calls the authenticated firmware API at the same origin; mutating requests require the existing `X-Requested-With: AdBlock-ESP32` CSRF header. The page remains separate from the embedded interface.

DNS precedence is: captive portal and ESP32 hostname; existing protection, allowlist and block policy; SafeSearch/YouTube redirects; DNS Rewrites; DNS cache; configured upstream. A block still wins. Rewrites remain active while general protection is paused. Queries with no matching rewrite continue through the existing cache/upstream path.

`/rewrites.txt` stores individual records in a versioned `DR1` line format. A/AAAA records count separately toward the fixed limit of 64. A mutation is staged in RAM and atomically written, verified and swapped through `FsPersistence`; the active table changes only after the replacement succeeds. Startup validates the complete bounded file and uses the existing temporary/backup recovery path. It never formats LittleFS. This does not change `AppConfig` or `CONFIG_VERSION`.

Names are exact by default. A wildcard such as `*.example.test` matches one or more labels recursively, including `a.b.example.test`, and does not match `example.test`. Exact records win; otherwise the matching wildcard with the longest suffix wins. The selected name pattern is exclusive: it can contain A, AAAA, or one CNAME, but a CNAME cannot coexist with A/AAAA for that same pattern. A corresponding rewrite with no record for the requested family returns local NODATA. CNAME chains are limited to eight links and checked for loops. A chain ending at a name without a local rewrite is resolved through the configured upstream.

The API is `GET /api/rewrites` and authenticated CSRF-protected POSTs to `/api/rewrites/add`, `/edit`, `/toggle`, and `/delete`. The preview does not report an operation as successful when the device cannot be reached. Since the preview is not embedded, live requests require it to be served from the ESP32 origin or through a same-origin development proxy; direct cross-origin requests are blocked by the firmware's same-origin/CORS behavior.

`.local` is accepted for compatibility, but ordinary DNS rewrites do not provide mDNS behavior. `home.arpa` is the better suffix for private home-network names.
