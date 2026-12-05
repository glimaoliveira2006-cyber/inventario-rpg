# Nome do sistema

Atividade da Unidade 2 de Linguagem de Programação I. Leia `ENUNCIADO.md`
antes de começar.

Uma frase dizendo o que o sistema faz. A descrição completa está em
`DESCRICAO.md`.

## Arquivos

```text
.
├── AGENTS.md       regras que a IA lê antes de cada pedido
├── DESCRICAO.md    a descrição do sistema, escrita por você
├── ENUNCIADO.md    a atividade
├── PLANO.md        o plano feito com a IA (criado na etapa 3)
├── README.md       este arquivo
├── exemplos/       arquivos de entrada para testar
├── include/        um .hpp por classe
└── src/            um .cpp por classe, mais a interface
```

## Compilar e executar

```bash
g++ -std=c++11 -Wall -Wextra src/*.cpp -Iinclude -o sistema
./sistema
```

Se o comando mudar, atualize esta seção. Na correção eu vou usar o que
estiver escrito aqui.

## Onde uso a STL

- **`map<string, Item>`** (classe `Inventario`): guarda os itens do inventário, com o nome do item como chave. Usei `map` porque cada nome aparece uma única vez e a busca pelo nome é rápida, o que ajuda em coletar, usar, descartar e buscar. Quando o item já existe, só a quantidade é somada na mesma entrada. A classe `Item` tem construtor padrão porque o `map` precisa dele para criar uma entrada nova.
- **`list<Item>`** (método `Inventario::listar()`): devolve uma cópia dos itens numa lista. Usei `list` porque ela tem o seu próprio `sort()` e porque aqui só preciso percorrer os itens do início ao fim, sem acessar por posição.
- **`list::sort` com `Item::operator<`** (classes `Inventario` e `Item`): o `listar()` ordena a lista com `sort()`, que usa o `operator<` definido na classe `Item`. Esse operador compara pelo peso, do mais leve ao mais pesado, e, se o peso for igual, pelo nome. Como o `map` já guarda os itens em ordem de nome, o `sort` muda a ordem da listagem.

## Como usei a IA

Usei o OpenCode com o modelo Big Pickle. Trabalhei em etapas: escrevi o `DESCRICAO.md` e fiz um commit só com ele, pedi à IA que apontasse o que estava ambíguo, respondi e atualizei a descrição, e depois pedi o plano em `PLANO.md`. Li o plano e pedi correções antes de programar. Implementei uma etapa por vez, cada uma numa conversa nova (`/new`) e com um commit.

Depois de cada etapa conferi o resultado: compilei com `-Wall -Wextra`, rodei todos os cenários de `exemplos/`, olhei o `git status` e procurei `cin` e `cout` nas classes para garantir que a lógica está separada da interface.

Corrigi três coisas no caminho: troquei `double` por `int` no peso, porque a descrição diz que o peso é inteiro; pedi para simplificar o armazenamento, trocando um `map` com iteradores da `list` por `map<string, Item>`, que é mais fácil de explicar e usa só o que vimos em aula; e fiz o `operator<` comparar pelo peso, para o `sort` ter efeito sobre a ordem que o `map` já dá.



# Evolução

Modelo usado: o código que está hoje no repositório foi escrito pelo Claude. Houve mais de uma IA: comecei no OpenCode (Big Pickle), mas o Codespace ficou sem cota e esses commits nunca chegaram ao GitHub. Colei o código do Claude arquivo por arquivo.

# Arquivo

- O que pedi à IA:

  Pedi o separador `;`, carregar ao iniciar e salvar ao sair sem mexer no menu, e começar vazio quando não há arquivo. Pedi também `dados.txt` no `.gitignore`, arquivo inválido encerrando sem salvar e nome com `;` recusado.

  Pedi um plano sem editar. Depois mandei ajustes no plano e só então aprovei a implementação.

- O que encontrei ao ler o código (ela fez o que eu pedi? algo veio diferente?):

  Em parte. O OpenCode propôs espaço em vez de `;` e tratava arquivo inexistente como erro, mas corrigiu quando pedi. Ele disse que não mexeria em `Item` e `Personagem`, mas mexeu (checagem do `;` no construtor). O bloco que abre o arquivo no `carregar` veio complicado: abria duas vezes, usava `fopen` e qualquer falha virava "arquivo não existe".

  A classe `Persistencia` é a única que abre arquivo, com os métodos `salvar` e `carregar`.

  Cada linha é cortada por `;` e convertida com `istringstream` para virar objeto. Na volta, o `salvar` escreve `nome;limite` e depois `nome;peso;quantidade`.

  Se o arquivo não existe (não abre), o `carregar` devolve `false` e o programa começa vazio. Se existe mas o conteúdo é inválido, lança `runtime_error`, o programa encerra e não salva.

  Os testes de salvar e carregar deram certo no meu computador.

  Achei um problema: o arquivo carregava itens acima do limite de peso. `Espada;50;1` com limite 10 mostrava "Peso total: 50 de 10".

# Exceções

- O que pedi à IA:

  Pedi ao Claude que trocasse o `bool` por exceção. Ele propôs um plano antes de editar: `coletar`, `usar` e `descartar` passam a lançar, e o `buscar` fica com `bool`.

  Não aprovei na hora. Mandei conferir se o plano da atividade tinha algo contra e só depois autorizei.

- O que encontrei ao ler o código (onde lança, onde trata, o que o usuário vê):

  Em `Inventario.cpp` há três `throw std::invalid_argument`: "Peso acima do limite." e duas vezes "Item nao encontrado.". Do Passo 1 já existiam o `throw` para nome com `;` (`invalid_argument`) e para arquivo inválido (`runtime_error`).

  O `try/catch` fica no `main.cpp`, em `coletar`, `usar` e `descartar`, com `catch (const std::exception& e)`. Os métodos de `Inventario` viraram `void`.

  Pelo código, coletar acima do limite mostra "Peso acima do limite." e usar item que não existe mostra "Item nao encontrado.". Nos dois casos o programa volta ao menu.

  Pelo código, `lerInteiroPositivo` e `lerOpcao` limpam a entrada e pedem de novo, então o programa não cai.

  O `buscar` continuou com `bool` porque não achar um item na busca é uma resposta normal, não um erro.

# Revisão

- O que a IA apontou, e os dois problemas que corrigi:

  Pedi a revisão ao Claude na conversa, não ao OpenCode. Ele listou seis problemas: (1) laço infinito quando a entrada acaba, (2) estouro de inteiro no limite de peso, (3) limite de peso ignorado ao carregar o arquivo, (4) nomes repetidos no arquivo, (5) linha em branco no fim do arquivo e (6) nomes com espaço. Rodei o programa nos cenários e reproduzi os seis, então todos eram reais. O 6 é mais uma diferença entre o plano e o código do que um erro de verdade.

  Corrigi dois, cada um em um commit. Item 3, em `Persistencia.cpp`: o programa aceitava itens acima do limite de peso ao carregar (`Espada;50;1` com limite 10), e agora o `carregar` recusa o arquivo nesse caso. Item 1, em `main.cpp`: o programa travava num laço infinito quando a entrada acabava, e agora a leitura não trava mais nessa situação.

- Um problema que a IA apontou e eu não corrigi, e por quê (ou, se ela só acertou, uma coisa que ela errou):

  Um problema que a IA apontou e eu não corrigi foi a linha em branco no fim do `dados.txt`: o programa mostra "Arquivo invalido." e encerra. Isso só acontece se eu editar o arquivo à mão, porque o programa nunca grava linha vazia. Eu deixei assim porque o erro é seguro: o programa avisa e encerra sem sobrescrever o arquivo, então nenhum dado se perde. Nos dois que corrigi o programa fazia algo errado (aceitava peso acima do limite, travava), e aqui ele só recusa um arquivo fora do formato. Se eu tivesse mais tempo, faria o `carregar` ignorar linhas vazias, o que é uma mudança pequena.


# Evolução

Modelo usado: o código que está hoje no repositório foi escrito pelo Claude. Houve mais de uma IA: comecei no OpenCode (Big Pickle), mas o Codespace ficou sem cota e esses commits nunca chegaram ao GitHub. Colei o código do Claude arquivo por arquivo.

# Arquivo

- O que pedi à IA:

  Pedi o separador `;`, carregar ao iniciar e salvar ao sair sem mexer no menu, e começar vazio quando não há arquivo. Pedi também `dados.txt` no `.gitignore`, arquivo inválido encerrando sem salvar e nome com `;` recusado.

  Pedi um plano sem editar. Depois mandei ajustes no plano e só então aprovei a implementação.

- O que encontrei ao ler o código (ela fez o que eu pedi? algo veio diferente?):

  Em parte. O OpenCode propôs espaço em vez de `;` e tratava arquivo inexistente como erro, mas corrigiu quando pedi. Ele disse que não mexeria em `Item` e `Personagem`, mas mexeu (checagem do `;` no construtor). O bloco que abre o arquivo no `carregar` veio complicado: abria duas vezes, usava `fopen` e qualquer falha virava "arquivo não existe".

  A classe `Persistencia` é a única que abre arquivo, com os métodos `salvar` e `carregar`.

  Cada linha é cortada por `;` e convertida com `istringstream` para virar objeto. Na volta, o `salvar` escreve `nome;limite` e depois `nome;peso;quantidade`.

  Se o arquivo não existe (não abre), o `carregar` devolve `false` e o programa começa vazio. Se existe mas o conteúdo é inválido, lança `runtime_error`, o programa encerra e não salva.

  Os testes de salvar e carregar deram certo no meu computador.

  Achei um problema: o arquivo carregava itens acima do limite de peso. `Espada;50;1` com limite 10 mostrava "Peso total: 50 de 10".

# Exceções

- O que pedi à IA:

  Pedi ao Claude que trocasse o `bool` por exceção. Ele propôs um plano antes de editar: `coletar`, `usar` e `descartar` passam a lançar, e o `buscar` fica com `bool`.

  Não aprovei na hora. Mandei conferir se o plano da atividade tinha algo contra e só depois autorizei.

- O que encontrei ao ler o código (onde lança, onde trata, o que o usuário vê):

  Em `Inventario.cpp` há três `throw std::invalid_argument`: "Peso acima do limite." e duas vezes "Item nao encontrado.". Do Passo 1 já existiam o `throw` para nome com `;` (`invalid_argument`) e para arquivo inválido (`runtime_error`).

  O `try/catch` fica no `main.cpp`, em `coletar`, `usar` e `descartar`, com `catch (const std::exception& e)`. Os métodos de `Inventario` viraram `void`.

  Testei e apareceu: coletar acima do limite mostra "Peso acima do limite." e usar item que não existe mostra "Item nao encontrado.". Nos dois casos o programa volta ao menu.

  Testei digitando texto onde se espera número (limite, menu, peso e quantidade): apareceu "Entrada invalida." e o programa pediu de novo, sem cair. As funções `lerInteiroPositivo` e `lerOpcao` limpam a entrada e pedem de novo.

  O `buscar` continuou com `bool` porque não achar um item na busca é uma resposta normal, não um erro.

# Revisão

- O que a IA apontou, e os dois problemas que corrigi:

  Pedi a revisão ao opencode na conversa, não ao OpenCode. Ele listou seis problemas: (1) laço infinito quando a entrada acaba, (2) estouro de inteiro no limite de peso, (3) limite de peso ignorado ao carregar o arquivo, (4) nomes repetidos no arquivo, (5) linha em branco no fim do arquivo e (6) nomes com espaço. Rodei o programa e reproduzi os seis, então todos eram reais. O 6 é mais uma diferença entre o plano e o código do que um erro de verdade.

  Corrigi dois, cada um em um commit. Item 3, em `Persistencia.cpp`: o programa aceitava itens acima do limite de peso ao carregar (`Espada;50;1` com limite 10), e agora o `carregar` recusa o arquivo nesse caso. Item 1, em `main.cpp`: o programa travava num laço infinito quando a entrada acabava, e agora a leitura não trava mais nessa situação.

- Um problema que a IA apontou e eu não corrigi, e por quê (ou, se ela só acertou, uma coisa que ela errou):

  Um problema que a IA apontou e eu não corrigi foi a linha em branco no fim do `dados.txt`: o programa mostra "Arquivo invalido." e encerra. Isso só acontece se eu editar o arquivo à mão, porque o programa nunca grava linha vazia. Eu deixei assim porque o erro é seguro: o programa avisa e encerra sem sobrescrever o arquivo, então nenhum dado se perde. Nos dois que corrigi o programa fazia algo errado (aceitava peso acima do limite, travava), e aqui ele só recusa um arquivo fora do formato. Se eu tivesse mais tempo, faria o `carregar` ignorar linhas vazias, o que é uma mudança pequena.
