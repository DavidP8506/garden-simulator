# 🌱 Garden Simulator

Simulador de jardim em consola, desenvolvido em **C++20** no âmbito da unidade curricular de **Programação Orientada a Objetos** da Licenciatura em Engenharia Informática do ISEC.

O utilizador cria um jardim em grelha, controla um jardineiro que se desloca, planta, colhe e usa ferramentas, e faz avançar o tempo enquanto as plantas absorvem água e nutrientes do solo, crescem, se multiplicam ou morrem.

## Funcionalidades

- **Jardim em grelha** de dimensão configurável. Cada célula tem os seus níveis de água e nutrientes.
- **Plantas com comportamentos distintos:**
  - **Cacto**, **Roseira** e **Erva Daninha**, cada uma com regras próprias de absorção, multiplicação e morte;
  - **Aurora**, uma planta exótica que acelera o crescimento das plantas vizinhas e lhes dá hipótese de se multiplicarem.
- **Ferramentas:** Regador, Adubo, Tesoura e **Pulverizador**, que recupera água e nutrientes numa área à volta.
- **Jardineiro** com movimento, inventário de ferramentas e limites de ações por instante.
- **Snapshots do jardim:** guardar, recuperar e apagar estados completos da simulação.
- **Execução de comandos a partir de ficheiro**, para correr cenários de teste.
- **Interpretador de comandos** com validação de input.

## Conceitos de POO aplicados

- **Herança e polimorfismo:** as classes abstratas `Plant` e `Tool` têm métodos virtuais puros, e cada planta e ferramenta concreta implementa o seu próprio comportamento.
- **Encapsulamento:** o estado interno das plantas, das células e do jardineiro só é acedido através da interface pública de cada classe.
- **Gestão de memória dinâmica:** alocação e libertação manual de recursos, e cópia profunda do estado nos snapshots.
- **Configuração centralizada:** todos os parâmetros da simulação estão em `utils/Settings.h`.

## Estrutura do projeto

```
core/            Simulador, jardim, células e snapshots
entity/plants/   Plant (abstrata), Cacto, Roseira, ErvaDaninha, Aurora
entity/tools/    Tool (abstrata), Regador, Adubo, Tesoura, Pulverizador
entity/gardener/ Jardineiro
utils/           Interpretação e validação de comandos, configurações
```

## Como executar

Requisitos: **CMake 4.0+** e um compilador com suporte a **C++20**. O projeto usa `windows.h` para suportar UTF-8 na consola, por isso corre em **Windows**.

```bash
cmake -B build
cmake --build build
./build/TrabalhoPOO.exe
```

Também se pode abrir a pasta diretamente no **CLion**.

## Exemplo de utilização

```
jardim 10 10      # cria um jardim 10x10
planta aa c       # planta um cacto na posição aa
planta ab r       # planta uma roseira em ab
avanca 3          # avança 3 instantes
lplantas          # lista as plantas
grava teste1      # guarda o estado
avanca 5
recupera teste1   # volta ao estado guardado
```

Para ver todos os comandos, escreve `help` no simulador.

## Autores

- David Pancas – [@DavidP8506](https://github.com/DavidP8506)
