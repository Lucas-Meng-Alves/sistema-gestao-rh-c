# Sistema de Gestão de Recursos Humanos em C

Sistema de Gestão de Recursos Humanos desenvolvido em **linguagem C**, criado com o objetivo de aplicar na prática conceitos fundamentais de programação, estruturas de dados, manipulação de memória e persistência de informações em arquivos.

O sistema permite realizar o gerenciamento de funcionários, incluindo **cadastro, edição, exclusão e consulta de dados**, além da persistência das informações.

---

## Sobre o Projeto

Este projeto foi desenvolvido como parte do meu processo de aprendizado em programação e representa um dos meus primeiros projetos completos utilizando a linguagem **C**.

A aplicação foi estruturada para simular um sistema básico de gerenciamento de funcionários, permitindo armazenar informações como:

* ID do funcionário
* Nome
* Endereço
* CPF
* Cargo
* Salário
* Data de admissão

O projeto também utiliza arquivos para permitir que os dados sejam preservados mesmo após o encerramento do programa.

---

## Funcionalidades

### Cadastro de Funcionários

Permite cadastrar novos funcionários no sistema, armazenando suas principais informações profissionais e pessoais.

### Edição de Funcionários

Permite localizar um funcionário através do seu identificador e atualizar seus dados.

### Exclusão de Funcionários

Permite remover um funcionário cadastrado no sistema.

### Consulta de Funcionários

Permite visualizar os funcionários cadastrados e suas respectivas informações.

### Persistência de Dados

Os dados são armazenados em arquivo utilizando as funções de manipulação de arquivos da linguagem C.

Dessa forma, as informações podem ser recuperadas posteriormente mesmo depois que o programa for encerrado.

---

## Tecnologias e Ferramentas

### Linguagem

* **C**

### Ferramentas

* **GCC** — compilador utilizado para compilar o programa
* **Visual Studio Code** — ambiente de desenvolvimento
* **Git** — controle de versão
* **GitHub** — hospedagem e versionamento remoto do projeto
* **MSYS2** — ambiente utilizado para disponibilizar o GCC no Windows

---

## Conceitos de C Aplicados

Durante o desenvolvimento do projeto foram utilizados diversos conceitos fundamentais da linguagem C.

### `struct`

Utilização de estruturas para representar os dados de cada funcionário.

```c
typedef struct {
    int ID;
    char Nome[30];
    char Endereco[100];
    char CPF[15];
    char Cargo[20];
    float Salario;
    char DataAdmissao[11];
} Funcionario;
```

### Ponteiros

Utilização de ponteiros para trabalhar diretamente com posições de memória e permitir a manipulação dos dados da lista.

### Alocação dinâmica de memória

Utilização de `calloc()` para reservar espaço dinamicamente para os funcionários.

```c
Funcionario *funcionarios = calloc(100, sizeof(Funcionario));
```

### Funções

O sistema foi dividido em funções específicas para organizar melhor a lógica da aplicação e facilitar sua manutenção.

### Vetores

Utilização de arrays para armazenar informações como nomes, endereços, CPF, cargos e datas.

### Manipulação de strings

Utilização de funções da biblioteca `string.h`, como `strcpy()`, para trabalhar com textos.

### Manipulação de arquivos

Utilização de funções como:

* `fopen()`
* `fwrite()`
* `fread()`
* `fclose()`

para realizar a persistência dos dados.

---

## Persistência de Dados

Uma das principais características do projeto é a utilização de arquivos para armazenamento dos funcionários.

O sistema utiliza operações de leitura e escrita para salvar os registros e posteriormente recuperá-los.

Exemplo das operações utilizadas:

```c
fopen()
fwrite()
fread()
fclose()
```

Os arquivos gerados durante a execução são armazenados na pasta `output/`.

Essa pasta está configurada no `.gitignore` para não ser enviada ao repositório do GitHub.

---

## Estrutura do Projeto

```text
sistema-gestao-rh-c/
│
├── .gitignore
├── main.c
├── output/
│   └── arquivos gerados durante a execução
│
└── README.md
```

### Arquivos principais

**`main.c`**

Contém a implementação principal do sistema, incluindo as estruturas, funções, menu e lógica de gerenciamento dos funcionários.

**`.gitignore`**

Define arquivos e diretórios que não devem ser enviados para o controle de versão.

**`output/`**

Diretório utilizado para arquivos gerados durante a execução do programa.

---

## Como Executar

### 1. Clone o repositório

```bash
git clone https://github.com/Lucas-Meng-Alves/sistema-gestao-rh-c.git
```

### 2. Entre na pasta do projeto

```bash
cd sistema-gestao-rh-c
```

### 3. Compile o programa

Utilizando o GCC:

```bash
gcc main.c -o main
```

### 4. Execute

No Windows:

```bash
.\main.exe
```

No Linux/macOS:

```bash
./main
```

---

## Exemplo do Menu

O sistema possui um menu para facilitar a interação com o usuário:

```text
========================================
       SISTEMA DE GESTÃO DE RH
========================================

1 - Cadastrar funcionário
2 - Editar funcionário
3 - Excluir funcionário
4 - Exibir funcionários
0 - Sair

Escolha uma opção:
```

---

## Objetivos de Aprendizado

O principal objetivo deste projeto foi transformar conceitos teóricos de programação em uma aplicação funcional.

Durante seu desenvolvimento, foram praticados conceitos como:

* Lógica de programação
* Linguagem C
* Estruturas (`struct`)
* Ponteiros
* Arrays
* Alocação dinâmica
* Manipulação de strings
* Funções
* Validação de dados
* Manipulação de arquivos
* Persistência de dados
* Organização de código
* Controle de versão com Git
* Publicação de projetos no GitHub

---

## Próximos Passos

Este projeto representa uma primeira versão do sistema e pode continuar evoluindo.

Possíveis melhorias futuras:

* [ ] Implementar autenticação de usuários
* [ ] Criar diferentes níveis de acesso
* [ ] Melhorar o sistema de validação
* [ ] Criar relatórios de funcionários
* [ ] Implementar busca por diferentes critérios
* [ ] Melhorar a interface do terminal
* [ ] Separar o projeto em múltiplos arquivos `.c` e `.h`
* [ ] Implementar tratamento de erros mais robusto
* [ ] Migrar o sistema para **C#**
* [ ] Integrar o sistema com **SQL**
* [ ] Criar uma API para gerenciamento dos dados
* [ ] Desenvolver uma interface gráfica ou aplicação web

---

## Evolução do Projeto

Este projeto faz parte da minha evolução no desenvolvimento de software.

A ideia é utilizar a base construída em C para posteriormente desenvolver uma versão mais completa utilizando tecnologias voltadas ao desenvolvimento profissional de sistemas.

### Roadmap de aprendizado

```text
C
 ↓
C#
 ↓
.NET
 ↓
SQL
 ↓
APIs
 ↓
Desenvolvimento Full Stack
```

A migração futura para **C# + .NET + SQL** permitirá aplicar os conceitos aprendidos neste projeto em uma arquitetura mais próxima de aplicações utilizadas no mercado.

---

## Autor

**Lucas Alves**

Estudante de Engenharia de Software e desenvolvedor em formação, atualmente aprofundando conhecimentos em programação, desenvolvimento de sistemas, estruturas de dados, banco de dados e desenvolvimento Full Stack.

### Links

* GitHub: [Lucas-Meng-Alves](https://github.com/Lucas-Meng-Alves)
* Repositório: [Sistema de Gestão de RH em C](https://github.com/Lucas-Meng-Alves/sistema-gestao-rh-c)

---

## Licença

Este projeto foi desenvolvido para fins **educacionais e de portfólio**.

Sinta-se à vontade para estudar o código e utilizar o projeto como referência para aprendizado.
