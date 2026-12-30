<p align="center">
  <img src="docs/assets/logo-full.png" alt="Logo do AdBlock-ESP32" width="320" />
</p>

<h1 align="center">AdBlock-ESP32</h1>

<p align="center">
  <strong>Servidor DNS para proteção da rede doméstica em ESP32.</strong><br>
  Bloqueio de anúncios, rastreadores e conteúdo indesejado com painel web e sincronização por Wi-Fi.
</p>

<p align="center">
  <a href="https://rc692.github.io/AdBlock-ESP32/"><strong>Abrir instalador web</strong></a> &bull;
  <a href="#instalação">Instalação</a> &bull;
  <a href="#dns-da-rede">DNS da rede</a> &bull;
  <a href="#ota">Atualização OTA</a> &bull;
  <a href="#recuperação">Recuperação</a>
</p>

---

## Visão geral

O AdBlock-ESP32 funciona como um servidor DNS local. Ele recebe consultas da rede, aplica listas e regras locais e encaminha consultas não bloqueadas para um upstream DoH.

O projeto não precisa passar pelo DNS do provedor nem pela nuvem para fazer uma consulta: o ESP32 pode usar DNS criptografado para os provedores configurados, mas continua sendo o servidor consultado pelos aparelhos da casa.

### Recursos

- Bloqueio de anúncios, malware, rastreadores e categorias de conteúdo.
- Listas AdGuard, URLHaus e outros feeds compatíveis.
- Allowlist e blocklist personalizadas.
- DNS sobre HTTPS, SafeSearch e controles parentais.
- Cache DNS, estatísticas, sincronização em segundo plano e descoberta de dispositivos.
- Painel web com login, sessão protegida e atualização OTA.
- Wi-Fi 2,4 GHz, IP fixo e modo de recuperação quando o roteador muda.

> No hardware recomendado deste fork, use o perfil **ESP32-S3-WROOM-1-N16R8**, com 16 MB de Flash e 8 MB de PSRAM.

## Compatibilidade

| Família | Exemplos | Observação |
| :--- | :--- | :--- |
| ESP32 | DevKit, WROOM-32 | pelo menos 4 MB de Flash |
| ESP32-C3 | Super Mini, DevKitM | USB nativo |
| ESP32-S2 | Mini, DevKit | USB nativo |
| ESP32-S3 | DevKitC, Super Mini, N16R8 | N16R8 usa instalador dedicado |
| ESP32-C6 | DevKitC | Wi-Fi 6 2,4 GHz |

Não compatível: ESP8266, ESP32-H2 sem Wi-Fi e módulos com apenas 2 MB de Flash.

## Instalação

### 1. Instalar pelo USB

Abra o [instalador web](https://rc692.github.io/AdBlock-ESP32/) no Chrome ou Edge.

- Para placas comuns, use o instalador geral.
- Para **ESP32-S3-N16R8**, use o botão específico do N16R8. Não use o instalador geral para esse modelo.
- Conecte a placa por cabo USB com suporte a dados.
- Selecione a porta serial correspondente e clique em instalar.

A instalação USB inicial é necessária para migrar o N16R8 para a tabela dedicada com dois slots OTA.

### 2. Conectar à rede

Após concluir o flash:

1. Ligue o ESP32.
2. Conecte o celular ao Wi-Fi `AdBlock-ESP32-Setup`.
3. Abra `http://192.168.4.1`.
4. Crie a conta administrativa.
5. Selecione a rede Wi-Fi de 2,4 GHz.
6. Informe a senha da rede.
7. Ative **IP Fixo** e reserve o mesmo endereço no DHCP do roteador.

O IP fixo evita que o ESP32 mude após reinicialização ou queda de energia.

### 3. Configurar o roteador

No DHCP/LAN do roteador, defina:

- Reserva DHCP: IP reservado para a placa.
- DNS Primário: IP do ESP32.
- DNS Secundário: deixe em branco ou repita o IP do ESP32.

Depois, renove o lease DHCP ou reinicie os aparelhos. Em DHCP centralizado, computadores cabeados também recebem o DNS do roteador.

Se o roteador bloquear a alteração do DNS, configure o servidor manualmente em cada aparelho.

---

## DNS da rede

Exemplo com reserva `192.168.1.5`:

```text
DNS Primário: 192.168.1.5
DNS Secundário: vazio
```

Substitua pelo IP efetivamente reservado à placa.

### Windows

Em **Configurações → Rede e Internet → Wi-Fi ou Ethernet → Propriedades → DNS**, use modo manual e configure `192.168.1.5` como DNS preferencial. Limpe o cache com:

```cmd
ipconfig /flushdns
```

Desative o DNS seguro do navegador se ele estiver configurado para outro provedor.

### Android

No Wi-Fi da rede, configure o DNS 1 manualmente e desative o DNS privado. Evite modos privados fixados em `dns.google` ou similares.

### iPhone e iPad

Em **Wi-Fi → Rede atual → Configurar DNS**, escolha manual e remova os servidores anteriores.

### Smart TV

Em **Rede → Configurações de IP ou DNS**, configure manualmente o IP do ESP32.

---

## OTA

O perfil N16R8 usa dois slots OTA:

- `ota_0`: 1,5 MB.
- `ota_1`: 1,5 MB.
- `otadata`: informações do slot ativo.
- `spiffs`: armazenamento LittleFS preservado.

Após uma instalação USB válida, atualize somente pelo painel:

**Configurações → Conta e Sistema → Atualização do Sistema**

Envie apenas:

```text
docs/firmware/esp32s3-n16r8/adblock-esp32.bin
```

Não envie pelo painel:

- `bootloader.bin`
- `partitions.bin`
- `boot_app0.bin`
- binário de outro modelo
- binário de outro esquema de partição
- pacote completo do instalador web

Arquivos incorretos podem interromper a atualização ou exigir reinstalação USB.

## Recuperação

### Voltar ao modo de configuração

Com o ESP32 ligado, pressione e mantenha **BOOT** por 5 segundos. Isso limpa a configuração e volta a rede `AdBlock-ESP32-Setup`.

### Recuperar um firmware N16R8

Use novamente o instalador específico N16R8 pelo USB. A reinstalação USB pode apagar dados conforme a opção escolhida no navegador e exigirá nova configuração da rede e da conta.

Mantenha o cabo de energia conectado durante a gravação e não desligue a placa durante OTA.

## Compilação

Pré-requisitos:

- Windows.
- Arduino CLI ou Arduino IDE.
- Board package `esp32 by Espressif Systems`.
- Core ESP32 3.3.12.

O build específico é:

```bat
cd /d D:\Projetos\AdBlock-ESP32
build-web-installer-n16r8.bat
```

Ele gera e publica os arquivos em `docs/firmware/esp32s3-n16r8/` e atualiza o instalador dedicado.

## Solução rápida

- **Não aparece porta serial:** use cabo USB com dados e feche Arduino IDE ou Serial Monitor.
- **Não abre `192.168.4.1`:** desative dados móveis temporariamente e acesse por `http://`.
- **DNS não bloqueia:** confirme DHCP/DNS do roteador e renove o lease do aparelho.
- **Android ainda usa outro DNS:** desative DNS privado ou configure como automático.
- **Navegador ignora o DNS local:** desative DNS seguro externo ou use a configuração do sistema.
- **Domínio não bloqueado:** execute o teste pelo painel e aguarde a sincronização da lista.
- **Fim de sessão:** faça login novamente; o painel usa cookie HttpOnly e proteção CSRF.

## Licença e origem

Este projeto é um fork derivado do [DaUmBlock](https://github.com/celobytes/DaUmBlock), originalmente desenvolvido como uma solução de bloqueio de anúncios baseada em ESP32.

A partir do projeto original, foram realizadas modificações, melhorias e adaptações para implementar o AdBlock-ESP32, incluindo funcionalidades próprias de gateway protegido, integração com os serviços e recursos adicionais desenvolvidos especificamente para esta versão.

O resultado é uma versão independente, adaptada e publicada neste repositório, mantendo os créditos e a referência ao projeto original.

- Repositório: https://github.com/Rc692/AdBlock-ESP32
- Instalador: https://rc692.github.io/AdBlock-ESP32/



