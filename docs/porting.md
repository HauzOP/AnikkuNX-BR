# Guia: portar extensões do Aniyomi para o AnikkuNX-BR

O AnikkuNX-BR é escrito em C++17 para Nintendo Switch. O código do app fica em `switch/src/`. As extensões de referência do Aniyomi são escritas em Kotlin: `<clone de github.com/yuzono/aniyomi-extensions>/src/<idioma>/<extensão>/`, com temas compartilhados em `lib-multisrc/<tema>/` e bibliotecas de extratores em `lib/<nome>/`.

## Arquivos e interfaces

- `switch/src/sources/source.hpp`: interface `src::Source` e estruturas `Anime`, `Page`, `Episode`, `Details` e `Video`. Também contém utilitários como `trim`, `replaceAll`, `substringAfter/Before`, `base64Decode`, `digitsOnly` e `parseNumber`. Implemente `lang()` (por exemplo, `"pt"`, `"en"`, `"es"`, `"all"`) e `nsfw()` quando aplicável. `Video` aceita referer, user-agent, cookies, cabeçalhos HTTP, qualidade (altura em pixels), legendas e faixas de áudio externas.
- `switch/src/sources/registry.hpp`: declarações das fábricas de fontes.
- `switch/src/sources/registry.cpp`: registra as fábricas e controla quais fontes aparecem na seleção do app. Uma fonte nova deve ser validada antes de ficar visível.
- `switch/src/net/http.hpp`: cliente HTTP baseado em libcurl. `http::request(method, url, headers, body, timeout, followRedirects)` retorna status, corpo, URL final e cabeçalhos. Também há `http::getText`, `urlEncode`, `resolve`, `originOf`, `hostOf`, `pathOf`, `queryParam`, `DEFAULT_UA` e `http::Error`. Os cookies são compartilhados entre requisições.
- `switch/src/html/html.hpp`: parser HTML Gumbo com seletores CSS no estilo Jsoup. Há seletores de tag, `*`, `.classe`, `#id`, atributos, `:not`, descendentes, filhos e listas separadas por vírgula. Não há suporte para `:has`, `:contains`, `:eq`, `:nth-*`, `:first-child`, `:matches`, `+` ou `~`; filtre esses casos em C++.
- `switch/src/util/crypto.hpp`: MD5, SHA, HMAC, AES, RC4, CryptoJS, Base64 e conversão hexadecimal.
- `switch/src/util/unpacker.hpp`: identifica e desempacota scripts Dean Edwards (JsUnpacker).
- JSON: use `#include <nlohmann/json.hpp>`; o cabeçalho está em `switch/library/borealis/library/include/borealis/extern/nlohmann`.
- Consulte `animeworld.cpp`, `animeunity.cpp` e `animesaturn.cpp` como exemplos de organização.

## Regras para uma nova fonte

- Implemente cada fonte em um novo arquivo `.cpp` dentro de `switch/src/sources/`, no namespace `src`. Mantenha helpers privados como `static` ou em namespace anônimo para evitar conflitos.
- Declare a fábrica em `registry.hpp` e registre-a em `registry.cpp`. Não a torne visível antes de testar busca, detalhes, episódios e pelo menos um vídeo reproduzível no Switch ou em ambiente equivalente.
- Os métodos são síncronos e executam em threads de trabalho. Em caso de erro, lance `http::Error` com uma mensagem curta em português, como `"Nenhum vídeo encontrado"`.
- Ordene os episódios do mais recente para o mais antigo, como nas extensões do Aniyomi.
- O valor de `Anime.url` ou `Episode.url` pode ser relativo ou absoluto; o mesmo valor será devolvido posteriormente à fonte.
- Evite `std::regex` em páginas HTML ou scripts grandes: a pilha das threads do Switch é pequena e a regex da libstdc++ pode causar estouro. Prefira `find`/`substr`, seletores HTML ou regex somente em trechos curtos (menos de 2 KB).
- Respeite as preferências da extensão original para qualidade, servidor, áudio, legenda e domínio. Se houver opções dublada e legendada, retorne-as separadamente e com nomes claros.
- Não tente implementar WebView, execução de JavaScript/WASM, torrent ou solução de desafios Cloudflare. O app não executa páginas web; o mpv recebe URLs de mídia e cabeçalhos para reproduzir MP4 e HLS/m3u8.
- Preencha `Video.quality` com a altura em pixels quando conhecida (por exemplo, `1080`) e informe servidor/qualidade no título.
- Use um identificador único e estável, como `"pt.nome-da-fonte"`.
- Se a fonte permitir trocar de domínio, use `baseUrl()` para que o domínio configurado pelo usuário seja respeitado.

## Compilação e validação

Faça a verificação de sintaxe de cada arquivo C++ novo:

```sh
B=switch/library/borealis/library/include/borealis/extern
g++ -std=c++17 -fsyntax-only -Iswitch/src -I"$B" -Iswitch/library/gumbo -I<diretorio-dos-cabecalhos-libcurl> switch/src/sources/<fonte>.cpp
```

Depois compile o `AnikkuNX-BR.nro` pelo workflow do GitHub Actions ou com `switch/scripts/build_switch.sh`. O build confirma compilação, não funcionamento do site. Verifique ao vivo as páginas de busca, catálogo, detalhes, lista de episódios e extração de vídeo. Sites podem bloquear libcurl ou o Switch; nesses casos, mantenha a fonte oculta em `registry.cpp` e registre o motivo.

## Relato da alteração

Informe de forma concisa o nome, ID e domínio padrão de cada fonte, o que foi validado, o que foi simplificado ou não implementado e os riscos conhecidos.

