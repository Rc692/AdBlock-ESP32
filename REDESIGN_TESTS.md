# Verificações do redesign

Branch: `redesign`  
Escopo: site GitHub Pages e acabamento visual do painel existente. Apenas o CSS de `web_ui.h` mudou no firmware; lógica, endpoints, manifests e BINs não foram editados.

## Verificações concluídas neste checkout

- [x] `docs/index.html`, `docs/assets/css/site.css` e `docs/assets/js/site.js` existem; a página referencia os assets separados.
- [x] Foram preservados os dois elementos `esp-web-install-button`, o pacote `esp-web-tools@10` e os nomes dos manifests.
- [x] `manifest.json` e `manifest-n16r8.json` parseiam como JSON.
- [x] Todas as 24 partes referenciadas pelos dois manifests existem no checkout: seis variantes, quatro arquivos por variante.
- [x] Os offsets de gravação e os caminhos dos manifests foram inventariados em `REDESIGN_INVENTORY.md`; os manifests não aparecem como alterados.
- [x] Os IDs HTML são únicos.
- [x] Todos os 8 alvos de navegação interna encontrados existem.
- [x] Os 154 IDs de tradução `t-*` têm entradas PT/EN no JavaScript.
- [x] O guia continua contendo Roteador, Windows, Android, iPhone/iPad e Smart TV; IP dinâmico, cópia, FAQ e instruções de configuração permanecem no HTML.
- [x] O endereço do painel é construído a partir do IP informado e abre a rota `/` já servida pelo firmware. Nenhum endpoint novo ou métrica real simulada foi criado.
- [x] O painel embarcado continua com suas rotas e handlers originais; o novo bloco público descreve essas funções e marca o desenho do dashboard como ilustrativo.
- [x] `web_ui.h` recebeu apenas regras CSS adicionais; `web_server.h` e os handlers não foram alterados.
- [x] CSS declara layouts para telas largas, tablet e celular e respeita `prefers-reduced-motion`.
- [x] O branch ativo é `redesign`.

## Validação pendente fora deste ambiente

- [ ] Abrir a página publicada pelo GitHub Pages e confirmar que os assets carregam por HTTPS.
- [ ] Em Chrome e Edge reais, confirmar que o ESP Web Tools busca o manifesto e lista a porta serial.
- [ ] Com cada placa física, confirmar seleção do chip, seleção de porta e gravação até a conclusão. A gravação não foi iniciada neste checkout.
- [ ] Abrir o painel usando o endereço real do ESP32 e confirmar acesso, login, dados e controles.
- [ ] Conferir visualmente screenshots em desktop, tablet e celular. A tentativa de renderização headless do Edge local terminou antes de gerar screenshot, com falha de sandbox/GPU; por isso as dimensões responsivas foram verificadas no CSS, não visualmente.
- [ ] Navegar por teclado e toque e confirmar clipboard/abas/animações em navegador real.
- [ ] Conferir links externos publicados; os links locais e âncoras foram verificados estaticamente.

## Risco/limite conhecido

O site pode ser verificado estaticamente neste ambiente, mas o handshake Web Serial, a gravação e o acesso ao ESP32 exigem browser permitido e hardware na rede. Não declarar essas etapas validadas até executá-las em ambiente real.


- [ ] Build temporário N16R8: não executado até a compilação. O sandbox bloqueou acesso ao pacote Arduino ESP32 em `Arduino15\packages` e negou a instalação das ferramentas internas em `Arduino15\tmp`; a validação não informa erro de código. Repetir em ambiente Arduino IDE local autorizado antes de gravar.
