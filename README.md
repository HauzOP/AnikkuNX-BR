# AnikkuNX-BR

**Homebrew para assistir animes no Nintendo Switch, com foco em fontes e conteúdo em português do Brasil.** O AnikkuNX-BR acessa os sites diretamente pelo console: não precisa de computador ou servidor intermediário. O projeto é inspirado no [Anikku](https://github.com/komikku-app/anikku) e no [Aniyomi](https://github.com/aniyomiorg/aniyomi), cujas extensões foram portadas de Kotlin para C++.

Este fork é mantido pela comunidade e tem como objetivo oferecer uma interface em PT-BR, fontes de anime em português, busca e organização de episódios e reprodução pelo mpv no Nintendo Switch.

<p align="center">
  <img src="docs/screenshots/home.png" width="32%" alt="Continuar assistindo no AnikkuNX-BR">
  <img src="docs/screenshots/episodi.png" width="32%" alt="Lista de episódios no AnikkuNX-BR">
  <img src="docs/screenshots/player.png" width="32%" alt="Reprodutor do AnikkuNX-BR">
</p>

## Recursos

- **Fontes**: fontes em português do Brasil e fontes internacionais mantidas pelo projeto de origem. Na primeira execução, escolha quais fontes ativar; a seleção pode ser alterada em *Configurações → Escolher fontes*.
- **Reprodutor**: mpv com decodificação por hardware, suporte a MP4 e HLS/m3u8, legendas e faixas de áudio externas, retomada da reprodução e avanço automático para o próximo episódio.
- **Controles por toque**: controles na tela, toque ou arraste na barra de reprodução, toque duplo para avançar ou voltar e gestos verticais para ajustar volume e brilho.
- **Downloads offline**: fila de downloads e seção para assistir sem conexão, quando a fonte disponibiliza um arquivo compatível.
- **Biblioteca e histórico**: salvos no cartão SD; o app pode avisar quando há novos episódios.
- **Atualizações pelo app**: busca versões publicadas no GitHub.
- **Economia de energia**: evita o modo de espera durante a reprodução.
- **Interface traduzida**: inclui português, italiano, inglês, espanhol, francês, alemão e outros idiomas do projeto de origem.

## Fontes em português

Estas quatro fontes estão disponíveis na seleção do AnikkuNX-BR:

| Fonte | Situação conhecida |
|---|---|
| Aniture | Populares e busca funcionam. A rota de últimos lançamentos foi corrigida; a reprodução funcionou no teste informado pelo usuário. |
| Animes Digital | A fonte aparece no app; a reprodução ainda depende de resolver o acesso ao player externo. |
| Animes Orion | Catálogo disponível; extração do player precisa de teste no Switch após a correção. |
| Assistir Animes Online | Catálogo disponível; o player atual depende de um iframe externo e precisa de validação. |

Há outras implementações em português no código, mas elas permanecem ocultas até serem verificadas. Incluem Anime Fire, Anitube, Goyabu, Animes Online VIP, AnimeCore, Sushi Animes, Dattebayo BR, Meus Animes, Animes CX, Fun Anime TV, Donghua no Sekai, Doramogo, Animes Games, Muito Hentai, Anime Play, AnimePlayer, AnimeQ, Animes Drive, Q1N, Animes Online CC, Animes Online Cloud, Animes ROLL, BetterAnimeIo e Pi Fansubs. Algumas foram desativadas por indisponibilidade, proteção contra requisições diretas ou falta de reprodução confirmada. Elas não aparecem na seleção até passarem por validação ao vivo.

Os sites podem mudar de endereço. Quando uma fonte oferecer essa opção, altere o domínio em *Configurações* sem recompilar o AnikkuNX-BR.

## Instalação

1. Baixe **AnikkuNX-BR.nro** na página de [Actions](https://github.com/HauzOP/AnikkuNX-BR/actions) ou nas [releases](../../releases), quando houver uma publicação.
2. Copie o arquivo para `SD:/switch/AnikkuNX/AnikkuNX-BR.nro`.
3. Abra o Homebrew Menu segurando **R** ao iniciar um jogo, para executar em modo de título e liberar mais memória. O modo applet, aberto pelo Álbum, pode ter memória insuficiente para reproduzir vídeos.

O diretório de dados continua sendo `sdmc:/switch/AnikkuNX` para preservar a biblioteca e as configurações existentes.

## Controles

| Tela | Botão | Ação |
|---|---|---|
| Em qualquer tela | A / B | Abrir / voltar |
| Catálogo | Y | Buscar na fonte |
| Episódios | A / X / R3 | Reproduzir / escolher qualidade / inverter ordem |
| Reprodutor | A | Pausar / continuar |
| Reprodutor | ◀ ▶ / L R | Voltar ou avançar 10 s / 85 s |
| Reprodutor | X / ZL | Alternar legendas / faixa de áudio |
| Reprodutor | − / + | Episódio anterior / próximo |
| Reprodutor | B | Sair e salvar o progresso |

## Compilação

- **GitHub Actions**: cada envio para o fork executa o build do `AnikkuNX-BR.nro`. O artefato fica disponível na execução do workflow; tags `v*` publicam uma release.
- **Docker/devkitPro**: `docker run --rm -v "$PWD":/data devkitpro/devkita64 bash /data/switch/scripts/build_switch.sh`. O arquivo gerado fica em `dist/AnikkuNX-BR.nro`.
- **Windows**: execute `compila-switch.bat` em um ambiente configurado com devkitPro.

O script `testa-fonti.bat` compila `switch/tools/sourcetest.cpp`, que verifica as fontes habilitadas contra os sites. Uma compilação bem-sucedida não confirma que um site ou stream funciona no console; a validação de reprodução deve ser feita separadamente.

## Estrutura do projeto

```text
switch/src/sources/    fontes C++ que implementam src::Source
switch/src/net/        cliente HTTP com libcurl e cookies compartilhados
switch/src/html/       parser HTML Gumbo e seletores CSS
switch/src/util/       criptografia, desempacotador JavaScript e i18n
switch/src/app/        biblioteca, histórico e progresso no cartão SD
switch/src/activity/   telas da interface Borealis
switch/resources/lang/ traduções da interface
```

Para implementar uma fonte, crie uma classe derivada de `src::Source` em `switch/src/sources/` e registre-a em `registry.cpp`. Consulte [docs/porting.md](docs/porting.md).

## Aviso

O AnikkuNX-BR não hospeda, armazena nem distribui vídeos. O app acessa páginas de terceiros diretamente; cada fonte depende da disponibilidade e das regras do respectivo site. O projeto não é afiliado aos sites citados nem à Nintendo. O usuário é responsável pelo uso do software e por cumprir as leis aplicáveis.

## Licenças e créditos

O AnikkuNX-BR é distribuído sob a licença **GNU GPL v3** (consulte [LICENSE](LICENSE)). As extensões de origem são do projeto [Aniyomi](https://github.com/yuzono/aniyomi-extensions) (Apache-2.0). O projeto também utiliza [Borealis](https://github.com/xfangfang/borealis), Gumbo, nlohmann/json, mpv, FFmpeg, libnx/devkitPro e outros componentes de código aberto; consulte as respectivas licenças.

