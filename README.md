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