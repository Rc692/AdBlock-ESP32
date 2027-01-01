# Prévia isolada da nova interface

Esta é a primeira etapa visual do redesign. Ela não substitui `web_ui.h` e não altera o firmware. As páginas usam módulos HTML/CSS/JavaScript sem dependências externas.

Sirva esta pasta com qualquer servidor HTTP estático e abra `index.html` pela origem local. Um navegador pode bloquear módulos JavaScript ao abrir o HTML diretamente como `file://`. As telas tentam ler os endpoints existentes quando servidas na mesma origem do firmware; sem um dispositivo conectado, mostram estados vazios e “—”, sem tráfego inventado.

Nesta etapa, a navegação, responsividade, hierarquia visual, cartões e gráficos estão em revisão. A etapa seguinte deve completar a renderização das telas de configuração usando os contratos atuais e só então integrar os arquivos ao firmware.
