# Funcionalidades

O sistema permite:

- Cadastro de cidades;
- Cadastro de trajetos;
- Cadastro de transportes;
- Cadastro de passageiros;
- Início de viagens entre cidades;
- Busca automática de rotas com conexões quando necessário;
- Simulação do avanço do tempo;
- Controle automático de descanso dos transportes;
- Relatórios de passageiros;
- Relatórios de transportes;
- Relatórios de viagens em andamento;
- Ranking das cidades mais visitadas;
- Persistência automática dos dados em arquivos de texto.

---

# Estrutura do Projeto

As principais classes do sistema são:

### Main.cpp
Responsável pela interface de linha de comando (CLI), apresentando os menus e recebendo as entradas do usuário.

### Controlador
Classe responsável por gerenciar todo o sistema, incluindo cadastros, viagens, persistência dos dados e geração de relatórios.

### Cidade
Representa uma cidade da malha de transporte e registra a quantidade de visitas recebidas.

### Trajeto
Representa uma ligação entre duas cidades, armazenando origem, destino, distância e tipo do trajeto.

### Transporte
Representa um meio de transporte, contendo informações como capacidade, velocidade, distância máxima antes do descanso e tempo de descanso.

### Passageiro
Representa um passageiro do sistema, armazenando seu nome e localização atual.

### Viagem
Controla o estado de uma viagem, incluindo transporte utilizado, passageiros, tempo restante, conexões e atualização durante o avanço das horas.

---

# Persistência dos Dados

O sistema salva automaticamente as informações em arquivos de texto localizados na pasta de dados.

Arquivos utilizados:

- cidades.txt
- trajetos.txt
- transportes.txt
- passageiros.txt

Esses arquivos são carregados automaticamente na inicialização do programa e atualizados sempre que necessário.

---

# Como Compilar

## Utilizando g++

Abra um terminal na pasta do projeto e execute:

```bash
g++ *.cpp */*.cpp -o simulador
```

Em seguida:

### Linux / macOS

```bash
./simulador
```

### Windows

```bash
simulador.exe
```

---

## Utilizando uma IDE

O projeto pode ser aberto normalmente em IDEs como:

- Visual Studio
- Visual Studio Code
- CLion
- CodeBlocks

Basta importar a pasta do projeto e compilar normalmente.

---

# Requisitos

- Compilador compatível com C++11 (ou superior);
- Sistema operacional Windows, Linux ou macOS.

---

# Autor

Arthur Galvão

Trabalho desenvolvido para a disciplina de Linguagem de Programação I – Instituto Metrópole Digital – UFRN.