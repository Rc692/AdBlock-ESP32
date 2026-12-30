let curLang = 'pt';
let curState = 'wait';

const STATES = {
  pt: {
    wait:   { cls:'st-wait',   step:1, badge:'Aguardando conexão:',          desc:'Conecte o cabo USB de dados no computador e clique no botão verde acima.' },
    detect: { cls:'st-detect', step:2, badge:'Placa detectada:',             desc:'Escolha a porta USB da placa (USB JTAG/serial, CP210x ou CH340) na janela e clique em Conectar.' },
    flash:  { cls:'st-flash',  step:3, badge:'Gravando firmware...',         desc:'Mantenha o cabo firme e aguarde ~15 segundos sem fechar esta aba.' },
    done:   { cls:'st-done',   step:4, badge:'Instalação concluída!',        desc:'Conecte seu celular no Wi-Fi "AdBlock-ESP32-Setup", abra http://192.168.4.1 e ative o IP Fixo.' },
    err:    { cls:'st-err',    step:2, badge:'Não foi possível abrir a porta:', desc:'Feche Arduino IDE / Monitor Serial, troque para outro cabo USB de dados e confira o Gerenciador de Dispositivos.' }
  },
  en: {
    wait:   { cls:'st-wait',   step:1, badge:'Waiting for connection:',      desc:'Plug a USB data cable into your computer and click the green button above.' },
    detect: { cls:'st-detect', step:2, badge:'Board detected:',              desc:'Select your board USB port (USB JTAG/serial, CP210x, or CH340) in the popup and click Connect.' },
    flash:  { cls:'st-flash',  step:3, badge:'Flashing firmware...',         desc:'Keep the USB cable steady and wait ~15 seconds without closing this tab.' },
    done:   { cls:'st-done',   step:4, badge:'Installation complete!',       desc:'Join "AdBlock-ESP32-Setup" Wi-Fi on your phone, open http://192.168.4.1, and enable Static IP.' },
    err:    { cls:'st-err',    step:2, badge:'Could not open serial port:',  desc:'Close Arduino IDE / Serial Monitor, try a different USB data cable, and check Device Manager.' }
  }
};

const I18N = {
  pt: {
    't-gh-btn':'Ver no GitHub',
    't-nav-overview':'O projeto','t-nav-features':'Recursos','t-nav-install':'Instalar','t-nav-contribute':'Contribuir',
    't-nav-dashboard':'Painel',
    't-features-kicker':'Recursos principais','t-features-title':'Proteção DNS simples de ajustar','t-features-desc':'Ative somente os filtros e controles que fazem sentido para sua rede.',
    't-dashboard-kicker':'Painel do dispositivo','t-dashboard-title':'Acompanhe a proteção pela interface do ESP32','t-dashboard-desc':'O painel é servido pela própria placa. Informe o endereço usado na sua rede para abrir a interface real e consultar os dados e controles do firmware.',
    't-dashboard-local':'Executado localmente na rede','t-dashboard-private':'Interface do dispositivo','t-dashboard-open':'Abrir painel neste endereço',
    't-dashboard-stat-title':'Estado e consultas DNS','t-dashboard-stat-desc':'Consulte proteção, totais de consultas e bloqueios, além de estatísticas e histórico.',
    't-dashboard-latency-title':'Latência, DoH e cache','t-dashboard-latency-desc':'Veja as medições reais do DNS e o diagnóstico dos provedores configurados.',
    't-dashboard-controls-title':'Listas e controles','t-dashboard-controls-desc':'Gerencie filtros, regras, categorias, proteção parental, dispositivos e sincronização.',
    't-dashboard-logs-title':'Logs e sistema','t-dashboard-logs-desc':'Inspecione consultas, saúde da placa, rede e configurações disponíveis no firmware.',
    't-dashboard-note':'O preview é ilustrativo. Métricas e controles aparecem somente no painel real da sua placa.',
    't-footer-summary':'Servidor DNS local para filtragem e privacidade da rede doméstica.','t-footer-github':'Código no GitHub','t-footer-docs':'Documentação técnica','t-footer-install':'Instalador Web USB',
    't-overview-kicker':'Proteção DNS na sua rede','t-overview-title':'Você escolhe o que o AdBlock-ESP32 filtra','t-overview-desc':'O ESP32 recebe as consultas DNS dos aparelhos, aplica as listas e regras que você ativou e resolve as consultas permitidas. O tráfego normal da internet continua seguindo pelo roteador.',
    't-flow-home':'Celulares, TVs e computadores','t-flow-esp':'ESP32: filtro, regras e cache DNS','t-flow-blocked':'Bloqueado: resposta local','t-flow-allowed':'Permitido: consulta DoH','t-flow-note':'Somente consultas DNS passam pelo ESP32; o tráfego dos sites continua pelo roteador.',
    't-pf1-title':'Filtros ajustáveis','t-pf1-desc':'Ative listas contra anúncios, rastreadores e domínios maliciosos; inclua regras próprias quando precisar.',
    't-pf2-title':'DNS criptografado','t-pf2-desc':'Encaminhe consultas permitidas por provedores DoH configuráveis, com opção de servidor secundário.',
    't-pf3-title':'Cache e atualização','t-pf3-desc':'Respostas frequentes podem vir do cache, enquanto a sincronização das listas roda em segundo plano.',
    't-pf4-title':'Painel de controle','t-pf4-desc':'Acompanhe consultas e latência, ajuste a proteção e veja o estado do ESP32 pelo navegador.',
    't-overview-note':'O bloqueio acontece no nível DNS. Serviços que entregam anúncios pelo mesmo domínio do conteúdo podem não ser filtrados sem afetar o próprio serviço.',
    't-contribute-kicker':'Feito em comunidade','t-contribute-title':'Ajude o projeto a melhorar','t-contribute-desc':'Relate um problema, sugira uma melhoria, contribua com código ou documentação pelo GitHub.','t-contribute-issue':'Sugerir ou relatar','t-contribute-github':'Contribuir no GitHub',
    't-hero-title':'Bloqueie anúncios na casa toda com 1 clique',
    't-hero-sub':'Instale em qualquer placa da família ESP32 (com Wi-Fi e 4 MB+ de Flash) direto pelo navegador em menos de 1 minuto — grava no computador via USB e configura o Wi-Fi pelo celular.',
    't-f1-step':'Conecte a placa','t-f1-next':'Cabo USB no PC',
    't-f2-step':'Selecione a porta','t-f2-next':'USB / CP210x / CH340',
    't-f3-step':'Grave o firmware','t-f3-next':'~15 segundos',
    't-f4-step':'Configure o Wi-Fi','t-f4-next':'Pelo celular',
    't-install-label':'Instalar AdBlock-ESP32 agora (via USB no PC)',
    't-n16r8-note':'ESP32-S3 N16R8: use o instalador específico abaixo, não o instalador geral.',
    't-n16r8-label':'Instalar para ESP32-S3 N16R8 (16 MB Flash / 8 MB PSRAM)',
    't-mob-t':'Você está no celular — perfeito para o Passo 4!',
    't-mob-d':'A gravação na placa (Passos 1 a 3) precisa ser feita no Chrome ou Edge em um computador com cabo USB. Depois de gravar, você volta aqui no celular para configurar o Wi-Fi.',
    't-mob-copy':'Copiar link para abrir no PC','t-mob-go':'Já gravei → Ir para o Passo 4',
    't-notall-t':'Página precisa estar em HTTPS',
    't-notall':'Abra este instalador pelo link seguro HTTPS (GitHub Pages) para liberar a porta USB do navegador.',
    't-port-hint':'Selecione a porta USB da sua placa — ex.: <span class="code">USB JTAG/serial</span>, <span class="code">CP210x</span> ou <span class="code">CH340 (COMx)</span> (o chip é detectado automaticamente!)',
    't-help-link':'Não sabe qual porta escolher ou deu erro?',
    't-st-err-link':'Deu erro na porta?',
    't-tr-1':'100% Gratuito','t-tr-2':'Open Source','t-tr-3':'Roda local na sua casa','t-tr-4':'Sem mensalidade',
    't-comp-title':'Placas compatíveis: Família ESP32 com Wi-Fi (4 MB+ Flash)',
    't-comp-sub':'O instalador detecta automaticamente o chip conectado e grava o firmware certo. Compatível com qualquer placa ESP32 com Wi-Fi e pelo menos 4 MB de Flash:',
    't-leg-1':'Porta USB-C ou Micro-USB (ligar no PC)','t-leg-2':'Antena Wi-Fi 2.4 GHz integrada','t-leg-3':'Botão BOOT (segurar 5s = Reset de fábrica)','t-leg-4':'Botão RST / EN (reiniciar placa)','t-leg-5':'Chip ESP32 / C3 / S2 / S3 / C6 (4 MB+ Flash)','t-leg-6':'LED de status (pisca em bloqueios/setup)',
    't-flash-chk-t':'Requisitos mínimos de hardware',
    't-flash-chk-d':'Funciona em qualquer placa da família <strong>ESP32 com Wi-Fi e 4 MB ou mais de Flash</strong> (4 MB, 8 MB ou 16 MB). <em>Não compatível com ESP8266, ESP32-H2 (sem Wi-Fi) ou módulos de 2 MB.</em> O exemplo acima mostra a <strong>ESP32-C3 Super Mini</strong>, mas você pode usar DevKit padrão, S3, S2 ou C6 sem mudar nada.',
    't-port-acc-sum':'Como identificar a porta certa no Windows (e o que fazer se der erro)',
    't-port-g1':'Quando clicar em instalar, o navegador pode listar portas Bluetooth ou de sistema. Escolha a porta da sua placa — geralmente <span class="code">USB JTAG/serial debug unit</span> (ESP32-C3/S3/C6) ou <span class="code">CP210x / CH340</span> (ESP32 DevKit padrão) e clique em <strong>Conectar</strong>.',
    't-port-g2':'<strong>Truque infalível:</strong> na dúvida, desconecte o cabo, clique em Instalar para ver as portas existentes, feche, plugue o cabo de novo e escolha a <strong>porta nova que apareceu</strong>.',
    't-port-g3':'<strong>Gerenciador de Dispositivos:</strong> aperte Windows + X → <em>Gerenciador de Dispositivos</em> → abra <strong>Portas (COM e LPT)</strong> e confira se aparece <em>USB JTAG/serial</em>, <em>CP210x</em> ou <em>CH340</em>.',
    't-port-g4':'<strong>Se não abrir a porta:</strong> feche Arduino IDE ou Monitor Serial, troque para outro cabo USB de dados (cabos só de carga não funcionam) ou teste outra porta USB.',
    't-step4-title':'Passo 4: Configure o Wi-Fi pelo celular',
    't-step4-sub':'Terminou de gravar no computador? Agora você pode até ligar o ESP32 em uma tomada USB comum e terminar tudo pelo celular:',
    't-m1-t':'4.1 Conecte no Wi-Fi da placa',
    't-m1-d':'Abra o Wi-Fi do celular e entre na rede <span class="copy-wrap"><span class="code">AdBlock-ESP32-Setup</span><button type="button" class="copy-btn" onclick="copyText(\'AdBlock-ESP32-Setup\')" data-copy-lbl>Copiar</button></span>. Ela não pede senha inicial.',
    't-m2-t':'4.2 Abra o endereço no navegador',
    't-m2-d':'No Chrome ou Safari, abra <span class="copy-wrap"><span class="code">http://192.168.4.1</span><button type="button" class="copy-btn" onclick="copyText(\'http://192.168.4.1\')" data-copy-lbl>Copiar</button></span> (porta HTTP padrão <strong>80</strong>) e crie seu usuário e senha.',
    't-m3-t':'4.3 Escolha o Wi-Fi da casa + IP Fixo',
    't-m3-d':'Escolha seu Wi-Fi <strong>2.4 GHz</strong> (ESP32 não enxerga 5 GHz), digite a senha e ative <strong>Usar IP Fixo (Estático)</strong> — ex.: <span class="copy-wrap"><span class="code">192.168.1.53</span><button type="button" class="copy-btn" onclick="copyText(\'192.168.1.53\')" data-copy-lbl>Copiar</button></span>.',
    't-m4-t':'4.4 Ative na casa inteira (DNS Porta 53)',
    't-m4-d':'Anote o IP final do AdBlock-ESP32 e coloque esse número como <strong>DNS Primário (Porta 53)</strong> no seu roteador (ou direto no Wi-Fi do celular/PC/TV).',
    't-ipf-t':'Por que é muito importante ativar o IP Fixo (Estático)?',
    't-ipf-d':'No modo automático (DHCP), se faltar luz ou o roteador reiniciar ele pode entregar outro IP para o ESP32 — e os aparelhos da casa perdem o DNS até você reconfigurar tudo. Com o <strong>IP Fixo ativado</strong>, o AdBlock-ESP32 mantém sempre o mesmo endereço (como <span class="code">192.168.1.53</span>) rodando 24/7 sem falhas.',
    't-dg-title':'Passo 5: Ative o bloqueio nos aparelhos (Guia Interativo)',
    't-dg-sub':'Digite o IP que apareceu no painel do AdBlock-ESP32 e escolha onde você quer configurar (se colocar no Roteador, já protege a casa inteira de uma vez):',
    't-dg-iplbl':'Seu IP do AdBlock-ESP32 (Porta 53):',
    't-dg-copy':'Copiar IP',
    'dt-router':'Roteador (Casa Toda)','dt-windows':'Windows 10 / 11','dt-android':'Android','dt-ios':'iPhone / iPad','dt-tv':'Smart TV',
    't-dr-h':'Configurar no Roteador (protege todos os celulares, PCs e TVs automaticamente)',
    't-dr-1':'Abra o painel do seu roteador no navegador — geralmente <span class="code">http://192.168.1.1</span> ou <span class="code">http://192.168.0.1</span> (o endereço e a senha ficam na etiqueta embaixo do roteador).',
    't-dr-2':'Entre em <strong>Rede / LAN → Servidor DHCP</strong> (em alguns roteadores aparece como <em>Configurações de LAN</em> ou <em>DHCP</em>).',
    't-dr-3':'No campo <strong>DNS Primário</strong>, coloque <span class="code dyn-ip">192.168.1.53</span> (Porta 53). Deixe o <strong>DNS Secundário em branco</strong> (ou repita <span class="code dyn-ip">192.168.1.53</span>) para nenhum anúncio vazar.',
    't-dr-4':'Clique em <strong>Salvar</strong> e desconecte/reconecte o Wi-Fi dos aparelhos (ou reinicie o roteador). Pronto!',
    't-dr-tip':'<strong>Dica para leigos:</strong> alguns roteadores de operadora bloqueiam a troca do DNS. Se o seu não deixar alterar, use as abas ao lado para colocar direto no Windows, Android, iPhone ou Smart TV!',
    't-dw-h':'Configurar no Windows 10 / 11',
    't-dw-1':'Aperte a tecla Windows, abra <strong>Configurações → Rede e Internet → Wi-Fi</strong> (ou <strong>Ethernet</strong> se usar cabo) e clique em <strong>Propriedades</strong> da sua rede.',
    't-dw-2':'Em <strong>Atribuição de servidor DNS</strong>, clique em <strong>Editar</strong>, mude de <em>Automático</em> para <strong>Manual</strong> e ligue a chave <strong>IPv4</strong>.',
    't-dw-3':'Em <strong>DNS preferencial</strong>, digite <span class="code dyn-ip">192.168.1.53</span>, deixe o DNS alternativo vazio e clique em <strong>Salvar</strong>.',
    't-dw-tip':'<strong>Dica do navegador:</strong> no Chrome/Edge, abra <em>Configurações → Privacidade e segurança → Segurança</em> e confira se "Usar DNS seguro" está usando o provedor do sistema (ou desligado), senão o navegador pula o bloqueador.',
    't-da-h':'Configurar no Celular Android',
    't-da-1':'Abra <strong>Configurações → Wi-Fi</strong>, toque na engrenagem ao lado da sua rede Wi-Fi e depois no ícone de <strong>lápis (Editar)</strong>.',
    't-da-2':'Toque em <strong>Opções avançadas</strong> e mude <strong>Configurações de IP</strong> de <em>DHCP</em> para <strong>Estático</strong>.',
    't-da-3':'Role até <strong>DNS 1</strong>, apague o número antigo e digite <span class="code dyn-ip">192.168.1.53</span>. Apague o <strong>DNS 2</strong> (ou repita <span class="code dyn-ip">192.168.1.53</span>) e toque em <strong>Salvar</strong>.',
    't-da-tip':'<strong>Importante no Android:</strong> vá em <em>Configurações → Rede e Internet → DNS Privado</em> e deixe em <strong>Desativado</strong> (ou Automático). Se estiver configurado para outro provedor (ex.: dns.google), o celular ignora o AdBlock-ESP32.',
    't-di-h':'Configurar no iPhone / iPad (iOS)',
    't-di-1':'Abra <strong>Ajustes → Wi-Fi</strong> e toque no ícone azul <strong>(i)</strong> ao lado da rede da sua casa.',
    't-di-2':'Role até <strong>Configurar DNS</strong> e mude de <em>Automático</em> para <strong>Manual</strong>.',
    't-di-3':'Toque no botão vermelho <strong>−</strong> para apagar os IPs antigos, toque em <strong>Adicionar Servidor</strong>, digite <span class="code dyn-ip">192.168.1.53</span> e toque em <strong>Salvar</strong>.',
    't-di-tip':'<strong>Tudo certo no iPhone!</strong> Se tiver iCloud Private Relay ativado no Safari, alguns anúncios dentro do Safari podem passar por ele; nos apps e demais sites o bloqueio já funciona na hora.',
    't-dt-h':'Configurar na Smart TV (Samsung / LG / Android TV)',
    't-dt-1':'Abra <strong>Configurações → Geral → Rede → Status da Rede → Configurações IP</strong> (o nome varia pouco entre marcas).',
    't-dt-2':'Mude <strong>Configuração DNS</strong> de <em>Obter automaticamente</em> para <strong>Digitar manualmente</strong>.',
    't-dt-3':'Digite <span class="code dyn-ip">192.168.1.53</span> e confirme em <strong>OK / Salvar</strong>.',
    't-dt-tip':'<strong>Dica:</strong> na aba <em>Privacidade &amp; Listas</em> do painel do AdBlock-ESP32, você também pode ligar o filtro <strong>Smart TVs (LG / Roku / Samsung)</strong> para bloquear anúncios da tela inicial da TV!',
    't-dg-test':'Acesse o painel de controle do AdBlock-ESP32 pelo navegador para ver os bloqueios ao vivo:',
    't-faq-sum':'Solução de problemas (BOOT / RST, cabo USB e reset de fábrica)',
    't-q1':'A porta não aparece ou falha na hora de conectar (Modo BOOT/RST)','t-a1':'1) Use um cabo USB de dados (cabos só de carga não transferem dados). 2) Feche o Arduino IDE ou qualquer Monitor Serial aberto. 3) Se ainda falhar ao conectar, segure o botão <strong>BOOT</strong>, dê um toque rápido em <strong>RST</strong>, solte <strong>RST</strong> e depois solte <strong>BOOT</strong> — e clique em Instalar novamente.',
    't-q2':'Não consigo abrir http://192.168.4.1 pelo celular','t-a2':'Desative o 4G/5G temporariamente enquanto estiver no Wi-Fi <span class="code">AdBlock-ESP32-Setup</span> e confira se digitou <span class="code">http://</span> (sem "s") antes de <span class="code">192.168.4.1</span>.',
    't-q3':'Esqueci a senha, errei o IP fixo ou troquei de roteador (Reset)','t-a3':'Com o ESP32 ligado na energia, segure o botão físico <strong>BOOT</strong> por <strong>5 segundos</strong> até o LED piscar rápido. Ele apaga tudo e volta limpo para o Wi-Fi <span class="code">AdBlock-ESP32-Setup</span>.',
    't-feat-sum':'O que vem no AdBlock-ESP32 &amp; detalhes técnicos',
    't-f1-t':'Motor de Hash 64-bit','t-f1-d':'Converte listas oficiais do AdGuard Home e GitHub em hashes de 8 bytes com Bloom Filter de 16 KB na RAM — bloqueio instantâneo com atualização incremental em segundo plano.',
    't-f2-t':'DNS Privado (DoH)','t-f2-d':'Consultas criptografadas via HTTPS usando provedores compatíveis ou servidor personalizado, protegendo a privacidade da rede doméstica.',
    't-f3-t':'Controle Parental','t-f3-d':'YouTube Modo Restrito (Estrito/Moderado), SafeSearch forçado, Horário de Dormir, categorias (Adulto, Apostas, Namoro) e bloqueio de 20 Apps/Jogos em 1 clique.',
    't-f4-t':'Rastreamento Nativo','t-f4-d':'Bloqueia telemetria embutida em Xiaomi, Samsung, Apple, Windows e Smart TVs usando listas oficiais HaGeZi.',
    't-f5-t':'Nomes dos Aparelhos','t-f5-d':'Descobre automaticamente os nomes dos celulares, PCs e TVs da casa na rede local, com ícones e painel de estatísticas.',
    't-f6-t':'Feito para rodar 24/7','t-f6-d':'Cache rápido na RAM (32 entradas LRU), watchdog de hardware de 30s, reconexão automática e segurança anti-vizinhos no Wi-Fi.'
  },
  en: {
    't-gh-btn':'View on GitHub',
    't-nav-overview':'Project','t-nav-features':'Features','t-nav-install':'Install','t-nav-contribute':'Contribute',
    't-nav-dashboard':'Dashboard',
    't-features-kicker':'Core features','t-features-title':'DNS protection you can tailor','t-features-desc':'Enable only the filters and controls that make sense for your network.',
    't-dashboard-kicker':'Device dashboard','t-dashboard-title':'Monitor protection in the ESP32 interface','t-dashboard-desc':'The dashboard is served by the board itself. Enter the address used on your network to open the real interface and inspect firmware data and controls.',
    't-dashboard-local':'Runs locally on your network','t-dashboard-private':'Device interface','t-dashboard-open':'Open the dashboard at this address',
    't-dashboard-stat-title':'Status and DNS queries','t-dashboard-stat-desc':'Check protection, query and block totals, statistics, and history.',
    't-dashboard-latency-title':'Latency, DoH, and cache','t-dashboard-latency-desc':'View real DNS measurements and diagnostics for configured providers.',
    't-dashboard-controls-title':'Lists and controls','t-dashboard-controls-desc':'Manage filters, rules, categories, parental controls, devices, and synchronization.',
    't-dashboard-logs-title':'Logs and system','t-dashboard-logs-desc':'Inspect queries, board health, network, and settings available in the firmware.',
    't-dashboard-note':'This preview is illustrative. Metrics and controls appear only in the real dashboard served by your board.',
    't-footer-summary':'A local DNS server for filtering and privacy on your home network.','t-footer-github':'Source on GitHub','t-footer-docs':'Technical documentation','t-footer-install':'Web USB installer',
    't-overview-kicker':'DNS protection for your network','t-overview-title':'You choose what AdBlock-ESP32 filters','t-overview-desc':'The ESP32 receives DNS queries from your devices, applies the lists and rules you enabled, and resolves allowed queries. Normal internet traffic continues through your router.',
    't-flow-home':'Phones, TVs, and computers','t-flow-esp':'ESP32: DNS filter, rules, and cache','t-flow-blocked':'Blocked: local response','t-flow-allowed':'Allowed: DoH lookup','t-flow-note':'Only DNS queries pass through the ESP32; site traffic continues through your router.',
    't-pf1-title':'Flexible filters','t-pf1-desc':'Enable lists for ads, trackers, and malicious domains; add your own rules when needed.',
    't-pf2-title':'Encrypted DNS','t-pf2-desc':'Forward allowed queries through configurable DoH providers, with an optional secondary server.',
    't-pf3-title':'Cache and updates','t-pf3-desc':'Frequent answers can come from cache while list synchronization runs in the background.',
    't-pf4-title':'Control panel','t-pf4-desc':'Monitor queries and latency, adjust protection, and check ESP32 status in your browser.',
    't-overview-note':'Filtering happens at the DNS level. Ads served from the same domain as content may not be blocked without affecting the service itself.',
    't-contribute-kicker':'Built with the community','t-contribute-title':'Help improve the project','t-contribute-desc':'Report an issue, suggest an improvement, or contribute code and documentation on GitHub.','t-contribute-issue':'Suggest or report','t-contribute-github':'Contribute on GitHub',
    't-hero-title':'Block ads across your entire home in 1 click',
    't-hero-sub':'Install AdBlock-ESP32 on any ESP32 family board (with Wi-Fi and 4 MB+ Flash) right from your browser in under 1 minute — flashes via PC USB and configures Wi-Fi from your phone.',
    't-f1-step':'Connect board','t-f1-next':'USB cable to PC',
    't-f2-step':'Select port','t-f2-next':'USB / CP210x / CH340',
    't-f3-step':'Flash firmware','t-f3-next':'~15 seconds',
    't-f4-step':'Setup Wi-Fi','t-f4-next':'From phone',
    't-install-label':'Install AdBlock-ESP32 now (via PC USB)',
    't-n16r8-note':'ESP32-S3 N16R8: use the dedicated installer below, not the general installer.',
    't-n16r8-label':'Install for ESP32-S3 N16R8 (16 MB Flash / 8 MB PSRAM)',
    't-mob-t':'You are on a phone — great for Step 4!',
    't-mob-d':'Flashing the board (Steps 1–3) requires Chrome or Edge on a computer with a USB data cable. Once flashed, return here on your phone to finish Wi-Fi setup.',
    't-mob-copy':'Copy link to open on PC','t-mob-go':'Already flashed → Go to Step 4',
    't-notall-t':'HTTPS is required',
    't-notall':'Open this installer over HTTPS (GitHub Pages) so your browser can access USB serial ports.',
    't-port-hint':'Select your board USB port — e.g. <span class="code">USB JTAG/serial</span>, <span class="code">CP210x</span> or <span class="code">CH340 (COMx)</span> (chip is auto-detected!)',
    't-help-link':'Not sure which port to pick or got an error?',
    't-st-err-link':'Port error?',
    't-tr-1':'100% Free','t-tr-2':'Open Source','t-tr-3':'Runs locally at home','t-tr-4':'No subscription',
    't-comp-title':'Compatible boards: ESP32 Family with Wi-Fi (4 MB+ Flash)',
    't-comp-sub':'The installer automatically detects your connected chip and flashes the right firmware. Compatible with any ESP32 board with Wi-Fi and at least 4 MB Flash:',
    't-leg-1':'USB-C or Micro-USB port (plug into PC)','t-leg-2':'Built-in 2.4 GHz Wi-Fi antenna','t-leg-3':'BOOT button (hold 5s = Factory Reset)','t-leg-4':'RST / EN button (reboot board)','t-leg-5':'ESP32 / C3 / S2 / S3 / C6 chip (4 MB+ Flash)','t-leg-6':'Status LED (blinks on blocks/setup)',
    't-flash-chk-t':'Minimum hardware requirements',
    't-flash-chk-d':'Works on any <strong>ESP32 family board with Wi-Fi and 4 MB+ Flash</strong> (4 MB, 8 MB, or 16 MB). <em>Not compatible with ESP8266, ESP32-H2 (no Wi-Fi), or 2 MB modules.</em> The diagram above shows an <strong>ESP32-C3 Super Mini</strong> as an example, but standard ESP32 DevKit, S3, S2, and C6 work out of the box.',
    't-port-acc-sum':'How to pick the right port on Windows (and fix errors)',
    't-port-g1':'When you click Install, your browser may list Bluetooth or system ports. Choose your board port — usually <span class="code">USB JTAG/serial debug unit</span> (ESP32-C3/S3/C6) or <span class="code">CP210x / CH340</span> (standard ESP32 DevKit) and click <strong>Connect</strong>.',
    't-port-g2':'<strong>Foolproof trick:</strong> if unsure, unplug the cable, click Install to see existing ports, close it, plug the cable back in, and pick the <strong>newly added port</strong>.',
    't-port-g3':'<strong>Device Manager:</strong> press Win + X → <em>Device Manager</em> → expand <strong>Ports (COM &amp; LPT)</strong> and verify <em>USB JTAG/serial</em>, <em>CP210x</em>, or <em>CH340</em>.',
    't-port-g4':'<strong>If port fails to open:</strong> close Arduino IDE or any Serial Monitor, try a verified USB data cable (charge-only cables do not work), or switch USB ports.',
    't-step4-title':'Step 4: Set up Wi-Fi from your phone',
    't-step4-sub':'Finished flashing on your computer? You can now plug the ESP32 into any USB wall adapter and complete setup from your phone:',
    't-m1-t':'4.1 Join the ESP32 Wi-Fi',
    't-m1-d':'Open Wi-Fi on your phone and connect to <span class="copy-wrap"><span class="code">AdBlock-ESP32-Setup</span><button type="button" class="copy-btn" onclick="copyText(\'AdBlock-ESP32-Setup\')" data-copy-lbl>Copy</button></span> (no initial password).',
    't-m2-t':'4.2 Open the setup address',
    't-m2-d':'In Chrome or Safari, go to <span class="copy-wrap"><span class="code">http://192.168.4.1</span><button type="button" class="copy-btn" onclick="copyText(\'http://192.168.4.1\')" data-copy-lbl>Copy</button></span> (standard HTTP port <strong>80</strong>) and create your username &amp; password.',
    't-m3-t':'4.3 Pick Home Wi-Fi + Static IP',
    't-m3-d':'Select your <strong>2.4 GHz</strong> Wi-Fi (ESP32 does not see 5 GHz), enter the password, and toggle <strong>Enable Static IP</strong> — e.g. <span class="copy-wrap"><span class="code">192.168.1.53</span><button type="button" class="copy-btn" onclick="copyText(\'192.168.1.53\')" data-copy-lbl>Copy</button></span>.',
    't-m4-t':'4.4 Enable whole-home DNS (Port 53)',
    't-m4-d':'Note AdBlock-ESP32\'s LAN IP and set it as <strong>Primary DNS (Port 53)</strong> in your router (or directly on your phone/PC/TV Wi-Fi).',
    't-ipf-t':'Why is enabling Static IP so important?',
    't-ipf-d':'With automatic DHCP, a power outage or router reboot can assign a different IP to the ESP32 — breaking DNS across your home until reconfigured. With <strong>Static IP enabled</strong>, AdBlock-ESP32 always keeps the same address (such as <span class="code">192.168.1.53</span>) 24/7.',
    't-dg-title':'Step 5: Enable ad blocking on your devices (Interactive Guide)',
    't-dg-sub':'Enter your AdBlock-ESP32 IP below and choose your device (setting it on your Router protects the entire home at once):',
    't-dg-iplbl':'Your AdBlock-ESP32 IP (Port 53):',
    't-dg-copy':'Copy IP',
    'dt-router':'Router (Whole Home)','dt-windows':'Windows 10 / 11','dt-android':'Android','dt-ios':'iPhone / iPad','dt-tv':'Smart TV',
    't-dr-h':'Router Setup (protects every phone, PC &amp; TV automatically)',
    't-dr-1':'Open your router admin page in a browser — usually <span class="code">http://192.168.1.1</span> or <span class="code">http://192.168.0.1</span> (address &amp; password are on the sticker under the router).',
    't-dr-2':'Go to <strong>Network / LAN → DHCP Server</strong> (sometimes called <em>LAN Settings</em> or <em>DHCP</em>).',
    't-dr-3':'Set <strong>Primary DNS</strong> to <span class="code dyn-ip">192.168.1.53</span> (Port 53). Leave <strong>Secondary DNS blank</strong> (or repeat <span class="code dyn-ip">192.168.1.53</span>) so ads cannot bypass it.',
    't-dr-4':'Click <strong>Save</strong> and reconnect Wi-Fi on your devices (or reboot the router). Done!',
    't-dr-tip':'<strong>Beginner tip:</strong> some ISP-locked routers do not let you change DNS. If yours locks DHCP DNS, use the tabs above to set it directly on Windows, Android, iPhone, or Smart TV!',
    't-dw-h':'Windows 10 / 11 Setup',
    't-dw-1':'Press the Windows key, open <strong>Settings → Network &amp; internet → Wi-Fi</strong> (or <strong>Ethernet</strong>) and click your network <strong>Properties</strong>.',
    't-dw-2':'Next to <strong>DNS server assignment</strong>, click <strong>Edit</strong>, switch from <em>Automatic</em> to <strong>Manual</strong>, and turn on <strong>IPv4</strong>.',
    't-dw-3':'In <strong>Preferred DNS</strong>, enter <span class="code dyn-ip">192.168.1.53</span>, leave Alternate DNS blank, and click <strong>Save</strong>.',
    't-dw-tip':'<strong>Browser tip:</strong> in Chrome/Edge, check <em>Settings → Privacy and security → Security</em> and ensure "Use secure DNS" uses your OS default (or is off), otherwise the browser bypasses local DNS.',
    't-da-h':'Android Phone Setup',
    't-da-1':'Open <strong>Settings → Wi-Fi</strong>, tap the gear icon next to your Wi-Fi, then tap the <strong>pencil (Edit)</strong> icon.',
    't-da-2':'Tap <strong>Advanced options</strong> and switch <strong>IP settings</strong> from <em>DHCP</em> to <strong>Static</strong>.',
    't-da-3':'Scroll to <strong>DNS 1</strong>, enter <span class="code dyn-ip">192.168.1.53</span>, clear <strong>DNS 2</strong> (or repeat <span class="code dyn-ip">192.168.1.53</span>), and tap <strong>Save</strong>.',
    't-da-tip':'<strong>Important on Android:</strong> go to <em>Settings → Network &amp; internet → Private DNS</em> and set it to <strong>Off</strong> (or Automatic). If locked to another DNS provider, Android ignores AdBlock-ESP32.',
    't-di-h':'iPhone / iPad (iOS) Setup',
    't-di-1':'Open <strong>Settings → Wi-Fi</strong> and tap the blue <strong>(i)</strong> icon next to your home network.',
    't-di-2':'Scroll down to <strong>Configure DNS</strong> and switch from <em>Automatic</em> to <strong>Manual</strong>.',
    't-di-3':'Tap the red <strong>−</strong> button to remove old DNS servers, tap <strong>Add Server</strong>, type <span class="code dyn-ip">192.168.1.53</span>, and tap <strong>Save</strong>.',
    't-di-tip':'<strong>Ready on iPhone!</strong> Apps and browsers now filter ads through AdBlock-ESP32 automatically.',
    't-dt-h':'Smart TV Setup (Samsung / LG / Android TV)',
    't-dt-1':'Open <strong>Settings → General → Network → Network Status → IP Settings</strong> (exact wording varies slightly by brand).',
    't-dt-2':'Switch <strong>DNS Setting</strong> from <em>Get automatically</em> to <strong>Enter manually</strong>.',
    't-dt-3':'Enter <span class="code dyn-ip">192.168.1.53</span> and press <strong>OK / Save</strong>.',
    't-dt-tip':'<strong>Tip:</strong> inside AdBlock-ESP32\'s <em>Privacy &amp; Lists</em> tab, enable the <strong>Smart TVs (LG / Roku / Samsung)</strong> tracker filter to also block TV home-screen ads!',
    't-dg-test':'Open the AdBlock-ESP32 dashboard in your browser to watch blocked requests live:',
    't-faq-sum':'Troubleshooting (BOOT / RST, USB data cable & factory reset)',
    't-q1':'Port does not appear or fails to connect (BOOT/RST mode)','t-a1':'1) Use a USB data cable (charge-only cables cannot transfer data). 2) Close Arduino IDE or any Serial Monitor. 3) If it still fails, hold <strong>BOOT</strong>, tap <strong>RST</strong> once, release <strong>RST</strong>, then release <strong>BOOT</strong>, and click Install again.',
    't-q2':'Cannot open http://192.168.4.1 on my phone','t-a2':'Temporarily disable mobile data (4G/5G) while connected to <span class="code">AdBlock-ESP32-Setup</span> and make sure the address starts with <span class="code">http://</span> (no "s").',
    't-q3':'Forgot password, wrong Static IP, or changed router (Reset)','t-a3':'While the ESP32 is powered on, hold the physical <strong>BOOT</strong> button for <strong>5 seconds</strong> until the LED blinks fast. It resets cleanly back to <span class="code">AdBlock-ESP32-Setup</span>.',
    't-feat-sum':'Inside AdBlock-ESP32 &amp; technical specs',
    't-f1-t':'64-bit Hash Engine','t-f1-d':'Converts official AdGuard Home and GitHub lists into 8-byte sorted hashes with a 16 KB RAM Bloom Filter — sub-millisecond lookups with automatic incremental background sync.',
    't-f2-t':'Encrypted DNS (DoH)','t-f2-d':'Encrypts upstream queries over HTTPS using compatible providers or a custom server to protect your home network privacy.',
    't-f3-t':'Parental Controls','t-f3-d':'YouTube Restricted Mode (Moderate/Strict), forced SafeSearch, Bedtime schedule, categories (Adult, Gambling, Dating) and 20 1-click Apps &amp; Games.',
    't-f4-t':'Native OS Trackers','t-f4-d':'Blocks built-in telemetry from Xiaomi, Samsung, Apple, Windows, and Smart TVs using official HaGeZi feeds.',
    't-f5-t':'Home Device Names','t-f5-d':'Automatically discovers device names on your LAN with custom icons and per-device statistics.',
    't-f6-t':'Built for 24/7 Uptime','t-f6-d':'Fast 32-entry RAM LRU cache, 30s hardware watchdog, auto-reconnect, and anti-neighbor Wi-Fi AP security.'
  }
};

function showToast(msg){
  const t = document.getElementById('toast');
  t.textContent = msg;
  t.classList.add('show');
  clearTimeout(t._tm);
  t._tm = setTimeout(()=>t.classList.remove('show'), 2600);
}

function copyText(txt){
  const okMsg = (curLang === 'pt' ? 'Copiado: ' : 'Copied: ') + txt;
  if(navigator.clipboard && navigator.clipboard.writeText){
    navigator.clipboard.writeText(txt).then(()=>showToast(okMsg)).catch(()=>fallbackCopy(txt, okMsg));
  } else fallbackCopy(txt, okMsg);
}
function fallbackCopy(txt, msg){
  const ta = document.createElement('textarea');
  ta.value = txt; document.body.appendChild(ta); ta.select();
  document.execCommand('copy'); document.body.removeChild(ta);
  showToast(msg);
}

function openAccordion(id){
  const el = document.getElementById(id);
  if(el) el.open = true;
}

function setInstallState(st){
  curState = st;
  if(!document.getElementById('status-box')) return;
  const info = STATES[curLang][st] || STATES.pt.wait;
  const box = document.getElementById('status-box');
  box.className = 'status-strip ' + info.cls;
  document.getElementById('st-badge').textContent = info.badge;
  document.getElementById('st-desc').textContent = info.desc;

  [1,2,3,4].forEach(n=>{
    const el = document.getElementById('fs-' + n);
    if(!el) return;
    el.classList.remove('active','done');
    if(n < info.step) el.classList.add('done');
    else if(n === info.step) el.classList.add('active');
  });
}

function onInstallClicked(){
  setInstallState('detect');
}

if('serial' in navigator){
  navigator.serial.addEventListener('connect', ()=> setInstallState('detect'));
  navigator.serial.addEventListener('disconnect', ()=> { if(curState === 'detect') setInstallState('wait'); });
}

const obs = new MutationObserver(()=>{
  const dlg = document.querySelector('ewt-install-dialog');
  if(!dlg || !dlg.shadowRoot) return;
  const txt = (dlg.shadowRoot.textContent || '').toLowerCase();
  if(txt.includes('failed') || txt.includes('error') || txt.includes('could not open')){
    setInstallState('err');
  } else if(txt.includes('installation complete') || txt.includes('installed!')){
    setInstallState('done');
  } else if(txt.includes('installing') || txt.includes('erasing') || txt.includes('writing') || txt.includes('%')){
    setInstallState('flash');
  }
});
obs.observe(document.body, { childList:true, subtree:true });

function getCurIp(){
  const inp = document.getElementById('dns-ip-input');
  const raw = inp ? inp.value.trim() : '192.168.1.53';
  return raw || '192.168.1.53';
}
function updateDynIp(){
  const ip = getCurIp();
  document.querySelectorAll('.dyn-ip').forEach(el=>{ el.textContent = ip; });
  const url = 'http://' + ip;
  const guideChip = document.getElementById('guide-url-chip');
  const dashboardUrl = document.getElementById('dashboard-url');
  const dashboardLink = document.getElementById('dashboard-link');
  if(guideChip) guideChip.textContent = url;
  if(dashboardUrl) dashboardUrl.textContent = url;
  if(dashboardLink) dashboardLink.href = url;
}
function copyDynIp(){ copyText(getCurIp()); }
function setDnsTab(tab){
  ['router','windows','android','ios','tv'].forEach(k=>{
    const button = document.getElementById('dt-' + k);
    const panel = document.getElementById('dp-' + k);
    if(!button || !panel) return;
    button.classList.toggle('active', k === tab);
    button.setAttribute('aria-selected', k === tab ? 'true' : 'false');
    panel.classList.toggle('active', k === tab);
  });
}

const PAGE_I18N = {
  pt: {
    't-skip':'Pular para o conteúdo','t-nav-home':'Início','t-nav-install':'Instalar','t-nav-docs':'Documentação','t-nav-dashboard':'Dashboard','t-nav-help':'Ajuda',
    't-footer-summary':'Servidor DNS local para filtragem e privacidade da rede doméstica.','t-footer-hardware':'Hardware','t-footer-setup':'Instalação','t-footer-docs':'Documentação','t-footer-help':'Ajuda','t-footer-github':'GitHub',
    't-home-kicker':'DNS local para sua rede','t-hero-title':'Proteção DNS simples, na sua casa.','t-hero-sub':'Filtre anúncios, rastreadores e domínios maliciosos pela sua rede com um ESP32. Instale pelo navegador e configure pelo celular.','t-hero-cta':'Instalar agora','t-hero-docs':'Conhecer o projeto','t-installer-title':'Instalador Web USB','t-installer-desc':'Use Chrome ou Edge em um computador e conecte a placa com um cabo USB de dados.',
    't-how-kicker':'Como funciona','t-how-title':'Só o DNS passa pelo ESP32','t-how-desc':'O roteador continua encaminhando o tráfego normal da internet.','t-how-devices':'Seus dispositivos','t-how-devices-desc':'Celulares, TVs e computadores consultam DNS.','t-how-esp':'AdBlock-ESP32','t-how-esp-desc':'Aplica filtros, regras e cache.','t-how-result':'Resposta DNS','t-how-result-desc':'Bloqueia ou consulta o servidor configurado.',
    't-features-kicker':'Recursos principais','t-features-title':'O essencial para proteger e acompanhar','t-pf1-title':'Filtros ajustáveis','t-pf1-desc':'Ative listas contra anúncios, rastreadores e domínios maliciosos.','t-pf2-title':'DNS criptografado','t-pf2-desc':'Encaminhe consultas permitidas por provedores DoH configuráveis.','t-pf3-title':'Cache e atualização','t-pf3-desc':'Respostas frequentes podem vir do cache e listas sincronizam em segundo plano.','t-pf4-title':'Painel local','t-pf4-desc':'Acompanhe consultas, latência e configurações disponíveis no firmware.',
    't-panel-kicker':'Painel do dispositivo','t-panel-title':'Abra o painel real do seu ESP32','t-panel-desc':'Disponível na rede local após configurar o Wi-Fi.','t-panel-open':'Abrir painel','t-quick-hardware':'Ver hardware compatível →','t-quick-setup':'Configurar Wi-Fi →','t-quick-devices':'Configurar dispositivos →','t-quick-help':'Ajuda e solução de problemas →',
    't-req-kicker':'Antes de começar','t-req-title':'O que você precisa','t-req-board-title':'Uma placa ESP32','t-req-board-desc':'Com Wi-Fi e pelo menos 4 MB de Flash.','t-req-usb-title':'Computador e USB de dados','t-req-usb-desc':'Chrome ou Edge para gravar o firmware.','t-req-phone-title':'Celular e Wi-Fi 2,4 GHz','t-req-phone-desc':'Para concluir a conexão e configurar o DNS.','t-req-link':'Ver compatibilidade e detalhes →',
    't-showcase-kicker':'Painel local','t-showcase-title':'Acompanhe o que acontece na sua rede','t-showcase-desc':'O painel é servido pelo ESP32 e apresenta estado, consultas DNS, filtros e recursos do dispositivo.','t-showcase-caption-main':'Captura da interface. Os valores aparecem como N/D nesta imagem porque não há um ESP32 conectado à captura.','t-showcase-caption-detail':'Detalhe do gráfico, indicadores circulares e estado do DoH; os dados ao vivo vêm da placa.',
    't-contribute-kicker':'Feito em comunidade','t-contribute-title':'Ajude o projeto a melhorar','t-contribute-desc':'Relate um problema, sugira uma melhoria ou contribua com código e documentação.','t-contribute-issue':'Sugerir ou relatar','t-contribute-github':'Contribuir no GitHub',
    't-page-hardware-kicker':'Compatibilidade','t-page-hardware-title':'Hardware compatível','t-page-hardware-desc':'Confira os chips ESP32 suportados e os requisitos mínimos antes de instalar.',
    't-page-install-kicker':'Primeira configuração','t-page-install-title':'Conecte o ESP32 à sua rede','t-page-install-desc':'Depois de gravar o firmware, use o celular para concluir a configuração Wi-Fi.',
    't-page-devices-kicker':'Configuração DNS','t-page-devices-title':'Escolha onde ativar o filtro','t-page-devices-desc':'Informe o IP local do ESP32 e siga os passos do seu dispositivo.',
    't-page-help-kicker':'Ajuda','t-page-help-title':'Solução de problemas','t-page-help-desc':'Respostas para conexão USB, acesso à configuração e recuperação da placa.','t-q4':'O filtro não bloqueia em todos os aparelhos','t-a4':'Confirme que o aparelho recebeu o IP do ESP32 como DNS. No roteador, deixe o DNS secundário vazio ou igual ao IP do ESP32. Desative DNS privado ou DNS seguro configurado para outro provedor e verifique IPv6.','t-q5':'Alguns sites ou aplicativos demoram para abrir','t-a5':'Confira o estado do DoH e a latência no dashboard. Compare com outro provedor configurado, verifique se há listas muito amplas ativas e consulte os registros antes de criar uma exceção para um domínio.','t-q6':'Como investigar falhas do DoH?','t-a6':'Abra Saúde do DoH no dashboard, confira primário, backup e fallback UDP e use Baixar log DoH quando disponível. O CSV registra resultado, código de erro e duração por tentativa.','t-q7':'A atualização OTA falhou ou não aparece','t-a7':'A opção depende do modelo e da partição instalada. Use o binário de aplicação correto para a placa; se a placa não iniciar normalmente, recupere pelo instalador Web USB correspondente.',
    't-doc-hardware-title':'Hardware compatível','t-doc-hardware-desc':'Chips, Flash e requisitos da placa.','t-doc-network-title':'Instalação e Wi-Fi','t-doc-network-desc':'Primeiro acesso, rede local e IP fixo.','t-doc-router-title':'Roteadores e dispositivos','t-doc-router-desc':'Aplicar DNS no roteador, computadores, celulares e TVs.','t-doc-dns-title':'DNS, DoH e filtros','t-doc-dns-desc':'Como as consultas são tratadas e protegidas.','t-doc-dashboard-title':'Dashboard e registros','t-doc-dashboard-desc':'Estatísticas, latência e dispositivos observados.','t-doc-parental-title':'Controle parental','t-doc-parental-desc':'Busca segura, categorias e horários.','t-doc-system-title':'OTA e recuperação','t-doc-system-desc':'Atualização, diagnóstico e retorno à configuração inicial.','t-doc-help-title':'Ajuda e diagnóstico','t-doc-help-desc':'Erros comuns e passos para resolvê-los.',
    't-doc-dns-heading':'DNS, privacidade e filtros','t-doc-dns-body':'Os aparelhos enviam consultas DNS ao IP local do ESP32. O firmware verifica cache, regras manuais e listas ativas. Domínios permitidos seguem para o provedor selecionado; em modo DoH, a consulta upstream usa HTTPS. O tráfego dos sites continua passando pelo roteador.','t-doc-dns-settings':'Em Configurações → DNS & Privacidade do painel, você pode selecionar o modo DNS, provedores primário e secundário, URLs personalizadas, cache, tratamento de IPv6 e resposta para domínios bloqueados.','t-doc-dns-lists':'As listas podem ser ativadas ou desativadas no painel; regras pessoais de permissão e bloqueio são gerenciadas separadamente.','t-doc-dns-ipv6':'Para evitar que um aparelho contorne o filtro, configure seu DNS IPv6 compatível ou desative o uso de outro resolvedor no aparelho quando necessário.','t-doc-dns-note':'Aplicativos que entregam anúncios pelo mesmo domínio do conteúdo podem não ser filtráveis sem afetar o serviço.','t-doc-dns-link':'Abrir guia de configuração DNS →',
    't-doc-dashboard-heading':'Dashboard, dispositivos e registros','t-doc-dashboard-body':'A interface de controle é hospedada no ESP32 e mostra os dados fornecidos pelo firmware. Histórico DNS, totais, latência, estado DoH e recursos da placa dependem das consultas e da telemetria disponíveis.','t-doc-dashboard-stats':'A aba Dashboard reúne atividade DNS, resumo de bloqueios, cache, latência, memória, armazenamento e rede.','t-doc-dashboard-devices':'Dispositivos são identificados a partir das consultas recebidas e podem ser renomeados no painel.','t-doc-dashboard-logs':'Registros e estatísticas são consultados no próprio painel; o diagnóstico DoH pode ser baixado na seção Saúde do DoH quando disponível.','t-doc-dashboard-link':'Abrir painel local do ESP32 →',
    't-doc-parental-heading':'Controle parental','t-doc-parental-body':'As opções disponíveis no painel podem aplicar Modo Restrito do YouTube, SafeSearch, horários de pausa e categorias ou grupos de domínios. O resultado é aplicado no DNS e depende do domínio utilizado por cada aplicativo.','t-doc-parental-link':'Abrir controles parentais no painel →','t-doc-system-heading':'Atualização OTA e recuperação','t-doc-ota-body':'Quando disponível, atualize em Configurações → Conta e Sistema → Atualização do Sistema. Envie apenas o binário de aplicação correspondente à placa e à partição instalada; arquivos de bootloader ou partições pertencem à gravação USB inicial.','t-doc-recovery-body':'Para voltar à configuração inicial, mantenha BOOT pressionado por 5 segundos com a placa ligada. Isso limpa a configuração e reabre a rede AdBlock-ESP32-Setup. A reinstalação USB pode apagar dados conforme a opção do instalador.','t-doc-n16r8-body':'No ESP32-S3 N16R8 (16 MB de Flash e 8 MB de PSRAM), o perfil de partição usa dois slots OTA de 1,5 MB e armazenamento LittleFS. Instale primeiro pelo USB com o manifesto dedicado; depois envie pelo painel apenas o binário de aplicação N16R8.','t-doc-build-body':'Para compilar no Windows, use Arduino CLI ou Arduino IDE com o pacote ESP32 3.3.12 instalado. O script build-web-installer-n16r8.bat prepara o firmware e os arquivos do instalador para essa placa.','t-doc-system-link':'Ver recuperação e diagnóstico →',
    't-page-docs-kicker':'Projeto','t-page-docs-title':'Documentação técnica','t-page-docs-desc':'Consulte detalhes do funcionamento, requisitos e recursos disponíveis no firmware.','t-readme-link':'Abrir README no GitHub'
  },
  en: {
    't-skip':'Skip to content','t-nav-home':'Home','t-nav-install':'Install','t-nav-docs':'Documentation','t-nav-dashboard':'Dashboard','t-nav-help':'Help',
    't-footer-summary':'A local DNS server for filtering and privacy on your home network.','t-footer-hardware':'Hardware','t-footer-setup':'Installation','t-footer-docs':'Documentation','t-footer-help':'Help','t-footer-github':'GitHub',
    't-home-kicker':'Local DNS for your network','t-hero-title':'Simple DNS protection for your home.','t-hero-sub':'Filter ads, trackers, and malicious domains across your network with an ESP32. Install in your browser and finish setup from your phone.','t-hero-cta':'Install now','t-hero-docs':'Explore the project','t-installer-title':'Web USB installer','t-installer-desc':'Use Chrome or Edge on a computer and connect the board with a USB data cable.',
    't-how-kicker':'How it works','t-how-title':'Only DNS goes through the ESP32','t-how-desc':'Your router continues to carry normal internet traffic.','t-how-devices':'Your devices','t-how-devices-desc':'Phones, TVs, and computers make DNS queries.','t-how-esp':'AdBlock-ESP32','t-how-esp-desc':'Applies filters, rules, and cache.','t-how-result':'DNS response','t-how-result-desc':'Blocks or queries the configured server.',
    't-features-kicker':'Core features','t-features-title':'The essentials for protection and insight','t-pf1-title':'Flexible filters','t-pf1-desc':'Enable lists for ads, trackers, and malicious domains.','t-pf2-title':'Encrypted DNS','t-pf2-desc':'Forward allowed queries through configurable DoH providers.','t-pf3-title':'Cache and updates','t-pf3-desc':'Frequent answers can come from cache while lists sync in the background.','t-pf4-title':'Local dashboard','t-pf4-desc':'Monitor queries, latency, and settings available in the firmware.',
    't-panel-kicker':'Device dashboard','t-panel-title':'Open your ESP32 dashboard','t-panel-desc':'Available on your local network after Wi-Fi setup.','t-panel-open':'Open dashboard','t-quick-hardware':'View compatible hardware →','t-quick-setup':'Set up Wi-Fi →','t-quick-devices':'Configure devices →','t-quick-help':'Help and troubleshooting →',
    't-req-kicker':'Before you start','t-req-title':'What you need','t-req-board-title':'An ESP32 board','t-req-board-desc':'With Wi-Fi and at least 4 MB of Flash.','t-req-usb-title':'Computer and USB data cable','t-req-usb-desc':'Chrome or Edge to flash the firmware.','t-req-phone-title':'Phone and 2.4 GHz Wi-Fi','t-req-phone-desc':'To finish network setup and configure DNS.','t-req-link':'View compatibility and details →',
    't-showcase-kicker':'Local dashboard','t-showcase-title':'See what is happening on your network','t-showcase-desc':'The ESP32 serves the dashboard with device status, DNS queries, filters, and system resources.','t-showcase-caption-main':'Interface capture. Values show N/D because no ESP32 was connected when this image was captured.','t-showcase-caption-detail':'A closer look at the chart, circular indicators, and DoH status; live data comes from the board.',
    't-contribute-kicker':'Community project','t-contribute-title':'Help improve the project','t-contribute-desc':'Report an issue, suggest an improvement, or contribute code and documentation.','t-contribute-issue':'Suggest or report','t-contribute-github':'Contribute on GitHub',
    't-page-hardware-kicker':'Compatibility','t-page-hardware-title':'Compatible hardware','t-page-hardware-desc':'Check supported ESP32 chips and minimum requirements before installing.',
    't-page-install-kicker':'First-time setup','t-page-install-title':'Connect the ESP32 to your network','t-page-install-desc':'After flashing the firmware, use your phone to finish Wi-Fi setup.',
    't-page-devices-kicker':'DNS setup','t-page-devices-title':'Choose where to enable filtering','t-page-devices-desc':'Enter the ESP32 local IP and follow the steps for your device.',
    't-page-help-kicker':'Help','t-page-help-title':'Troubleshooting','t-page-help-desc':'Answers for USB connection, setup access, and board recovery.','t-q4':'Filtering does not work on every device','t-a4':'Confirm the device received the ESP32 IP as DNS. On the router, leave secondary DNS blank or set it to the ESP32 IP. Disable private DNS or secure DNS pointed at another provider, and check IPv6.','t-q5':'Some websites or apps take longer to open','t-a5':'Check DoH status and latency in the dashboard. Compare another configured provider, review whether broad lists are enabled, and inspect query logs before adding a domain exception.','t-q6':'How can I investigate DoH failures?','t-a6':'Open DoH Health in the dashboard, review primary, backup, and UDP fallback, and download the DoH log when available. The CSV records result, error code, and duration per attempt.','t-q7':'OTA update failed or is unavailable','t-a7':'Availability depends on the board and installed partition. Use the application binary for that board; if it does not boot normally, recover with the matching Web USB installer.',
    't-doc-hardware-title':'Compatible hardware','t-doc-hardware-desc':'Chips, Flash, and board requirements.','t-doc-network-title':'Installation and Wi-Fi','t-doc-network-desc':'First access, local network, and static IP.','t-doc-router-title':'Routers and devices','t-doc-router-desc':'Set DNS on routers, computers, phones, and TVs.','t-doc-dns-title':'DNS, DoH, and filters','t-doc-dns-desc':'How queries are handled and protected.','t-doc-dashboard-title':'Dashboard and logs','t-doc-dashboard-desc':'Statistics, latency, and observed devices.','t-doc-parental-title':'Parental controls','t-doc-parental-desc':'Safe search, categories, and schedules.','t-doc-system-title':'OTA and recovery','t-doc-system-desc':'Updates, diagnostics, and returning to setup.','t-doc-help-title':'Help and diagnostics','t-doc-help-desc':'Common errors and steps to solve them.',
    't-doc-dns-heading':'DNS, privacy, and filters','t-doc-dns-body':'Devices send DNS queries to the ESP32 local IP. Firmware checks cache, manual rules, and enabled lists. Allowed domains go to the selected provider; in DoH mode, upstream queries use HTTPS. Website traffic continues through the router.','t-doc-dns-settings':'Under Settings → DNS & Privacy in the dashboard, you can choose DNS mode, primary and secondary providers, custom URLs, cache, IPv6 handling, and the response for blocked domains.','t-doc-dns-lists':'Lists can be enabled or disabled in the dashboard; custom allow and block rules are managed separately.','t-doc-dns-ipv6':'To prevent a device from bypassing the filter, configure a compatible IPv6 DNS server or disable another resolver on that device when needed.','t-doc-dns-note':'Apps that serve ads from the same domain as their content may not be filterable without affecting the service.','t-doc-dns-link':'Open the DNS setup guide →',
    't-doc-dashboard-heading':'Dashboard, devices, and logs','t-doc-dashboard-body':'The ESP32 hosts the control interface and shows data provided by firmware. DNS history, totals, latency, DoH status, and board resources depend on available queries and telemetry.','t-doc-dashboard-stats':'The Dashboard tab brings together DNS activity, block summary, cache, latency, memory, storage, and network.','t-doc-dashboard-devices':'Devices are identified from received queries and can be renamed in the dashboard.','t-doc-dashboard-logs':'Logs and statistics are available in the dashboard; DoH diagnostics can be downloaded from DoH Health when available.','t-doc-dashboard-link':'Open the ESP32 local dashboard →',
    't-doc-parental-heading':'Parental controls','t-doc-parental-body':'Dashboard options can apply YouTube Restricted Mode, SafeSearch, pause schedules, and domain categories or groups. These controls work at DNS level and depend on the domains used by each app.','t-doc-parental-link':'Open parental controls in the dashboard →','t-doc-system-heading':'OTA updates and recovery','t-doc-ota-body':'When available, update under Settings → Account and System → System Update. Upload only the application binary matching the board and installed partition; bootloader and partition files are for initial USB flashing.','t-doc-recovery-body':'To return to initial setup, hold BOOT for 5 seconds while the board is powered. This clears settings and opens the AdBlock-ESP32-Setup network again. USB reinstall may erase data depending on the installer option.','t-doc-n16r8-body':'On the ESP32-S3 N16R8 (16 MB Flash and 8 MB PSRAM), the partition profile uses two 1.5 MB OTA slots and LittleFS storage. Flash first over USB with the dedicated manifest; then upload only the N16R8 application binary through the dashboard.','t-doc-build-body':'To build on Windows, use Arduino CLI or Arduino IDE with ESP32 package 3.3.12 installed. The build-web-installer-n16r8.bat script prepares firmware and installer files for that board.','t-doc-system-link':'View recovery and diagnostics →',
    't-page-docs-kicker':'Project','t-page-docs-title':'Technical documentation','t-page-docs-desc':'Learn about operation, requirements, and firmware features.','t-readme-link':'Open README on GitHub'
  }
};

function setLang(lang){
  if(lang !== 'en') lang = 'pt';
  curLang = lang;
  document.documentElement.lang = (lang === 'pt') ? 'pt-BR' : 'en';
  const pageTitles = {
    'index.html': ['AdBlock-ESP32 — Instalador e proteção DNS','AdBlock-ESP32 — Installer and DNS protection'],
    'hardware.html': ['Hardware compatível | AdBlock-ESP32','Compatible hardware | AdBlock-ESP32'],
    'instalacao.html': ['Guia de instalação | AdBlock-ESP32','Installation guide | AdBlock-ESP32'],
    'dispositivos.html': ['Configuração por dispositivo | AdBlock-ESP32','Device setup | AdBlock-ESP32'],
    'ajuda.html': ['Ajuda e solução de problemas | AdBlock-ESP32','Help and troubleshooting | AdBlock-ESP32'],
    'documentacao.html': ['Documentação e contribuição | AdBlock-ESP32','Documentation and contribution | AdBlock-ESP32']
  };
  const titles = pageTitles[window.location.pathname.split('/').pop() || 'index.html'];
  if(titles) document.title = titles[lang === 'pt' ? 0 : 1];
  document.getElementById('site-nav')?.setAttribute('aria-label', lang === 'pt' ? 'Navegação principal' : 'Main navigation');
  document.getElementById('back-to-top')?.setAttribute('aria-label', lang === 'pt' ? 'Voltar ao topo' : 'Back to top');
  document.getElementById('btn-pt')?.classList.toggle('active', lang === 'pt');
  document.getElementById('btn-en')?.classList.toggle('active', lang === 'en');
  document.getElementById('btn-pt')?.setAttribute('aria-pressed', lang === 'pt' ? 'true' : 'false');
  document.getElementById('btn-en')?.setAttribute('aria-pressed', lang === 'en' ? 'true' : 'false');
  const dict = I18N[lang];
  Object.keys(dict).forEach(id=>{
    const el = document.getElementById(id);
    if(el) el.innerHTML = dict[id];
  });
  Object.keys(PAGE_I18N[lang]).forEach(id=>{
    const el = document.getElementById(id);
    if(el) el.innerHTML = PAGE_I18N[lang][id];
  });
  const copyLbl = (lang === 'pt') ? 'Copiar' : 'Copy';
  document.querySelectorAll('[data-copy-lbl]').forEach(b=>{ b.textContent = copyLbl; });
  updateDynIp();
  setInstallState(curState);
  try { localStorage.setItem('adblock-site-lang', lang); } catch (_) {}
  document.querySelectorAll('a[href]').forEach(link=>{
    const href = link.getAttribute('href');
    if(!href || /^(https?:|mailto:|#|javascript:)/i.test(href)) return;
    const url = new URL(href, window.location.href);
    if(lang === 'en') url.searchParams.set('lang','en'); else url.searchParams.delete('lang');
    link.setAttribute('href', url.pathname.split('/').pop() + (url.search ? url.search : '') + url.hash);
  });
}

function toggleMenu(force){
  const nav = document.getElementById('site-nav');
  const button = document.getElementById('menu-toggle');
  if(!nav || !button) return;
  const open = typeof force === 'boolean' ? force : !nav.classList.contains('open');
  nav.classList.toggle('open', open);
  button.setAttribute('aria-expanded', open ? 'true' : 'false');
  button.setAttribute('aria-label', open ? (curLang === 'pt' ? 'Fechar menu' : 'Close menu') : (curLang === 'pt' ? 'Abrir menu' : 'Open menu'));
}

function updateBackToTop(){
  const button = document.getElementById('back-to-top');
  if(button) button.classList.toggle('visible', window.scrollY > 480);
}

document.getElementById('site-nav')?.addEventListener('click', event=>{
  if(event.target.closest('a')) toggleMenu(false);
});
document.addEventListener('keydown', event=>{
  if(event.key === 'Escape') toggleMenu(false);
});
window.addEventListener('scroll', updateBackToTop, {passive:true});
updateDynIp();
updateBackToTop();
let requestedLang = new URLSearchParams(window.location.search).get('lang');
if(requestedLang !== 'en' && requestedLang !== 'pt') { try { requestedLang = localStorage.getItem('adblock-site-lang'); } catch (_) {} }
if(requestedLang === 'en' || requestedLang === 'pt') setLang(requestedLang);
if('IntersectionObserver' in window && !window.matchMedia('(prefers-reduced-motion: reduce)').matches){
  const revealObserver = new IntersectionObserver(entries=>{
    entries.forEach(entry=>{
      if(entry.isIntersecting){ entry.target.classList.add('reveal-in'); revealObserver.unobserve(entry.target); }
    });
  }, {threshold:0.12});
  document.querySelectorAll('.project-feature,.dashboard-card,.dashboard-detail,.card,.contribute-card').forEach(element=>{
    element.classList.add('reveal-ready');
    revealObserver.observe(element);
  });
}
