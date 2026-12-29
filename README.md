<p align="center">
  <img src="assets/branding/icon.jpg" width="112" height="112" alt="SwitchPlay">
</p>
<h1 align="center">Switch Play Oficial V1</h1>
<p align="center"><strong>Steam Remote Play no Nintendo Switch • Homebrew • Português (Brasil)</strong></p>
<p align="center">
  <a href="https://github.com/hollowgreen/SwitchPlay/releases"><img alt="Baixar release" src="https://img.shields.io/github/v/release/hollowgreen/SwitchPlay?include_prereleases"></a>
  <img alt="GPLv3" src="https://img.shields.io/badge/licen%C3%A7a-GPLv3-blue">
  <img alt="Homebrew" src="https://img.shields.io/badge/Nintendo%20Switch-homebrew-red">
</p>

Jogue os jogos do seu PC no Switch por meio do **Steam Remote Play**. O computador renderiza o jogo e o console recebe vídeo e áudio, enviando os comandos dos controles de volta. O SwitchPlay é uma personalização comunitária do [NSteamLink](https://github.com/kxn/nsteamlink), não um cliente oficial da Valve.

**Não é necessário Sunshine, Moonlight, Android, VPN ou um servidor próprio.** A Steam deve estar aberta no PC, com Remote Play habilitado. A conexão pode ocorrer na rede local ou pela internet, conforme a disponibilidade do Steam Remote Play e da rede.

> **Switch Play Oficial V1 — v1.0.3.** Novo fundo azul-marinho, ícone original e número de versão simplificado. A atualização 1.0.1 → 1.0.2 foi confirmada em um Switch real, preservando o pareamento. O atalho HOME integrado ainda depende de teste no console; o atalho CNX já existente funcionou. A nova versão foi compilada e validada estruturalmente. O desempenho varia conforme a rede.

## Índice

- [Baixar](#baixar)
- [Recursos](#recursos)
- [Requisitos](#requisitos)
- [Instalação](#instalação)
- [Atalho no menu HOME](#atalho-no-menu-home)
- [Parear o computador](#parear-o-computador)
- [Controles e configurações](#controles-e-configurações)
- [Atualização pelo GitHub](#atualização-pelo-github)
- [Solução de problemas](#solução-de-problemas)
- [Privacidade e segurança](#privacidade-e-segurança)
- [O que mudou](#o-que-mudou)
- [Compilar o código-fonte](#compilar-o-código-fonte)
- [Créditos e licença](#créditos-e-licença)

## Baixar

[**Baixe Switch Play Oficial V1**](https://github.com/hollowgreen/SwitchPlay/releases/tag/v1.0.3).

| Arquivo | Uso |
| --- | --- |
| `SwitchPlay.zip` | Pacote pronto para extrair no cartão microSD |
| `SwitchPlay.nro` | Executável homebrew, para copiar diretamente para a pasta correta |
| `SHA256SUMS.txt` | Verificar a integridade dos downloads |

Não é preciso instalar o NSteamLink original para usar o SwitchPlay.

## Recursos

- Descoberta de computadores na rede local e pareamento por código pela internet.
- Conexão direta com a Steam Remote Play; rotas diretas ou relay SDR da Valve, conforme negociação.
- Menu de três cartões: computador, controle e conexão.
- Interface em português brasileiro, inglês e chinês simplificado.
- Jogos recentes, navegação com controle e toque.
- Suporte a vídeo, áudio e comandos dos Joy-Con; resolução automática, 720p ou 1080p e opções de qualidade.
- Arquivos de pareamento separados do NSteamLink original.
- Diagnóstico numérico de falhas SDR, sem mostrar IP, chaves ou tickets.
- Atualização manual pelo próprio aplicativo, diretamente deste repositório GitHub.
- Criação opcional de atalho HOME, com confirmação explícita e identificador próprio.

## Requisitos

- Nintendo Switch capaz de executar homebrew e com acesso ao Homebrew Menu em modo de memória completa.
- PC com Steam instalada, aberta, conectada à conta e com Remote Play habilitado.
- Rede Wi-Fi utilizável no Switch e conexão de internet no PC, se for jogar remotamente.
- Cartão microSD. O aplicativo não inclui jogos, firmware, chaves do console nem dados de conta.

## Instalação

1. Baixe o pacote ZIP na aba **Releases**.
2. Extraia a pasta `switch` para a raiz do microSD. O caminho final deve ser:
   ```text
   sd:/switch/switchplay/SwitchPlay.nro
   ```
3. No Switch, abra o Homebrew Menu em modo de memória completa, normalmente segurando **R** enquanto inicia um jogo.
4. Abra **Switch Play Oficial V1**. Confira a versão **1.0.3**.
5. Quem já usa o Teste 2 deve substituir somente o NRO uma vez. Os arquivos de configuração e pareamento da sua própria instalação ficam no cartão. Se a V1.0.0 não localizar o NRO, substitua-o uma vez manualmente pela versão mais recente. As próximas versões poderão ser instaladas pelo aplicativo.

O modo applet do Álbum não possui memória suficiente para transmitir vídeo, mas pode oferecer a instalação opcional do atalho. Não é necessário fornecer chaves do console nem instalar um NSP separado.

## Atalho no menu HOME

A partir da 1.0.2, quem usa CFW compatível pode criar um ícone diretamente no SwitchPlay:

1. Mantenha o NRO em sd:/switch/switchplay/SwitchPlay.nro.
2. No hbmenu com memória completa, entre em **X → Configurações → Aplicativo → Adicionar atalho HOME?**. Alternativamente, abra pelo Álbum para exibir a opção de criar atalho (a tela applet está em inglês).
3. Confirme a instalação. Aguarde sem desligar o console.
4. Retorne ao HOME e abra **Switch Play Oficial V1**.

A instalação é opcional. Um atalho CNX já funcional não precisa ser reinstalado. Ícones de atalhos HOME existentes podem permanecer com a imagem antiga; atualizar o NRO não altera o atalho instalado. O programa usa um identificador distinto do NSteamLink original, não apaga outros atalhos e não substitui o NRO existente. As atualizações pelo GitHub continuarão usando o mesmo caminho. Se a instalação oferecer erro, continue pelo hbmenu; não altere as proteções do sistema. O atalho é conteúdo homebrew não oficial, exige CFW compatível e não tem garantia de compatibilidade com todos os consoles ou serviços online.

## Parear o computador

1. No PC, abra Steam e vá em **Configurações → Remote Play**. Habilite o Remote Play, se necessário.
2. No Switch, abra SwitchPlay e selecione **Adicionar PC**.
3. Na mesma rede, selecione o PC encontrado. Fora da rede, use **Parear por código**.
4. O Switch exibirá um PIN. No PC, em **Remote Play → Parear Steam Link**, insira o código mostrado no seu próprio console.
5. Quando o computador aparecer como pareado, selecione-o e pressione **A** em **Abrir Steam**.

Só autorize um dispositivo que você controla. Não compartilhe o PIN. O PC precisa continuar ligado e a Steam aberta.

## Controles e configurações

| Ação | Controle |
| --- | --- |
| Navegar / trocar jogo recente | Direcional, analógico ou toque |
| Trocar computador | L / R |
| Abrir Steam / confirmar | A |
| Menu de configurações | X |
| Voltar | B |
| Menu durante streaming | Segure **− e +** juntos por aproximadamente 0,8 s |
| Steam Guide durante streaming | Toque curto no botão Capture, se habilitado |

Em **Configurações → Aplicativo → Idioma**, escolha **Português (Brasil)**. Em **Vídeo e áudio**, ajuste a resolução e qualidade. Se a rede estiver instável, experimente 720p e qualidade rápida. Mudanças de vídeo aplicam-se na próxima conexão.

## Atualização pelo GitHub

1. Encerre a transmissão e volte ao menu principal.
2. Abra **X → Configurações → Aplicativo → Atualizar via GitHub**.
3. Se houver uma versão mais nova, confirme **Atualizar**. O aplicativo baixa somente o arquivo SwitchPlay.nro deste repositório por HTTPS.
4. Antes de substituir o NRO, verifica o SHA-256 publicado, tamanho e cabeçalho do executável. Se a verificação ou a transferência falhar, não instala o arquivo.
5. Após a instalação, feche e abra o aplicativo novamente. Os dados de pareamento e preferências permanecem no cartão.

Para versões futuras, o repositório deve publicar uma release pública normal, com tag semântica crescente no formato vX.Y.Z, os arquivos SwitchPlay.nro e SHA256SUMS.txt. Releases de teste e versões antigas não são instaladas pelo atualizador. O primeiro download da V1 deve ser manual, pois o Teste 2 ainda não tinha este botão. A V1.0.1 reconhece caminhos relativos/absolutos do hbmenu, valida o nome interno do NRO e tenta o manifesto público deste mesmo repositório quando a API do GitHub não está disponível.

## Solução de problemas

| Problema | O que verificar |
| --- | --- |
| PC não aparece | Steam aberta, Remote Play ativo e console conectado. Se fora da rede, use pareamento por código. |
| PIN expirou | Gere outro código e faça o pareamento com o seu próprio PC. |
| Falha no teste de rede / porta 0 | V1 mantém a correção do T2: inicia a transmissão diretamente para hosts somente pela internet; o teste manual continua disponível. Tente Abrir Steam. Porta 0 no SDR não é uma instrução para abrir porta no roteador. |
| Falha SDR | Confira a conexão, tente novamente e compare com o Steam Link oficial na mesma rede. Se persistir, anote o código SDR da tela, sem publicar PIN, IP ou dados pessoais. |
| Tela escura / travamento | Confirme o modo de memória completa, Steam ativa e resolução menor. |
| Sem áudio ou controle | Confira o dispositivo de áudio do host e o layout Steam Input para o jogo. |

A compatibilidade depende da rede, versão da Steam, console e jogo. Caso não funcione, não desative firewall, antivírus ou validações de segurança. Use as Issues deste fork para relatar o problema, com versão, etapas e mensagem de erro sem informações pessoais.

## Privacidade e segurança

O pacote de distribuição contém apenas o NRO limpo; nenhum computador, conta Steam, PIN, IP, segredo ou arquivo de pareamento de um usuário está pré-configurado. Cada instalação cria seus próprios dados em `sd:/switch/switchplay/`. Não publique essa pasta inteira após usar o aplicativo. Remova dispositivos que não utiliza nas configurações de Remote Play da Steam.

O cliente conversa com a Steam e seus serviços de conexão; não existe um servidor próprio do SwitchPlay. Não se fornece suporte para credenciais ou acesso a computadores sem autorização.

## O que mudou

Base: NSteamLink **v0.7.3**, commit [55e1341](https://github.com/kxn/nsteamlink/commit/55e13419d7320c1ed21432907e60c690207272d1), com alterações de 29/12/2026.

- Identidade visual, ícone e interface SwitchPlay, com tradução pt-BR.
- Tela inicial e indicadores de computador, controle e conexão.
- Pasta de dados independente e verificação de memória do homebrew.
- Atualizador direcionado exclusivamente a este fork, iniciado manualmente.
- **V1.0.2:** atalho HOME opcional no próprio app e no modo applet, com confirmação e caminho fixo.
- **V1.0.3:** fundo e ícone novos; versão exibida sem o identificador de compilação.
- **V1:** botão Atualizar via GitHub, verificação SHA-256, validação de NRO e instalação confirmada pelo usuário. Supressão de atualizações durante transmissão.
- **T2:** conexão normal para hosts acessíveis somente pela internet não exige o teste de rede automático; testes explícitos e fluxo LAN continuam disponíveis. Código SDR numérico para facilitar diagnóstico.
- Autenticação, transporte, decodificação e controles permanecem baseados no upstream. Nenhuma garantia de zero delay; esse é um resultado observado em um teste real.

## Compilar o código-fonte

O fork contém a árvore de código-fonte e os scripts do projeto-base. Use Git para obter também as dependências versionadas:

```bash
git clone --recurse-submodules --branch v1.0.3 https://github.com/hollowgreen/SwitchPlay.git
cd SwitchPlay
git submodule update --init --recursive
```

Ambiente de referência: Linux com devkitPro/devkitA64, imagem `devkitpro/devkita64:20260219`; CMake, Python 3, Git e demais dependências indicadas pelos scripts do upstream. Em um ambiente de compilação dedicado:

```bash
scripts/setup-switch-deps.sh
scripts/build-switch.sh -DNSL_DIAGNOSTICS=OFF -DNSL_BUILD_TOOLS=OFF -DNSL_TEST_FORCE_1080=OFF -DHACBREWPACK="$PWD/build/deps/hacBrewPack/hacbrewpack"
```

Resultado: `build/switch/app/nsteamlink.nro`; renomeie para `SwitchPlay.nro` para distribuir. O identificador de build pode variar conforme o commit e a ferramenta utilizada. O binário V1 foi construído antes do commit de documentação. A versão anterior Teste 2 permanece disponível como recuperação em [Releases](https://github.com/hollowgreen/SwitchPlay/releases/tag/v0.1.0-test2).

Os submódulos fixados e os scripts/patches de dependências fornecem os componentes correspondentes; veja [third_party/README.md](third_party/README.md) e o [guia técnico original](docs/TECHNICAL.md). O teste de regressão da seleção de rota está em `app/tests/switchplay_route_test.c`. Os documentos originais foram preservados em [English](README.en.md) e [中文](README.zh-CN.md).

## Créditos e licença

- Projeto original: **[kxn/NSteamLink](https://github.com/kxn/nsteamlink)** e colaboradores; toda a autoria e os créditos anteriores são preservados.
- Personalização SwitchPlay: comunidade/fork **[hollowgreen](https://github.com/hollowgreen)**.
- Bibliotecas utilizadas: IHSlib, GameNetworkingSockets, FFmpeg, SDL, Opus, libnx, devkitPro, protobuf e nx-hbloader, entre outras. Cada componente mantém seus avisos e respectivos termos.
- Este fork é distribuído sob a [GNU GPL v3](LICENSE); o código-fonte correspondente, histórico e instruções de compilação estão neste repositório. A licença das dependências segue os respectivos projetos.

SwitchPlay é um projeto independente de homebrew, sem vínculo, endosso ou suporte oficial da Valve ou Nintendo. Os nomes Steam e Nintendo Switch pertencem aos respectivos titulares.
