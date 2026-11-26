#include "Commands.h"
#include "../../core/Simulator.h"
#include "../../core/garden/Garden.h"
#include "../../core/garden/Cell.h"
#include "../../core/garden/GardenSnapshot.h"
#include "../../entity/gardener/Gardener.h"
#include "../../entity/plants/Plant.h"
#include "../../entity/plants/Cacto.h"
#include "../../entity/plants/Roseira.h"
#include "../../entity/plants/Ervadaninha.h"
#include "../../entity/plants/Aurora.h"
#include "../../entity/tools/Tool.h"
#include "../../entity/tools/Adubo.h"
#include "../../entity/tools/Pulverizador.h"
#include "../../entity/tools/Regador.h"
#include "../../entity/tools/Tesoura.h"
#include "Validator.h"
#include "../auxiliary/Auxiliary.h"
#include "../Settings.h"
#include <sstream>
#include <vector>
#include <cctype>
#include <fstream>

// variável estática para guardar referência ao jardim
static Garden* gardenInstance = nullptr;

void Commands::setGarden(Garden* garden) {
    gardenInstance = garden;
}

void Commands::cleanup() {
    // libertar memória dos snapshots
    GardenSnapshot::cleanup();
    
    // libertar memória do jardim ao sair
    if (gardenInstance != nullptr) {
        delete gardenInstance;
        gardenInstance = nullptr;
    }
}

void Commands::parse(std::string& userInput) {
    // remover espaços extras e extrair comando
    std::istringstream ss(userInput);
    std::string command;

    ss >> command;

    // se comando vazio, ignorar
    if (command.empty()) return;

    // criar array para guardar todos os parâmetros
    std::vector<std::string> tokens;
    std::string token;

    while (ss >> token) {
        tokens.push_back(token);
    }

    // ========== COMANDO: help ==========
    if (command == "help") {
        if (!tokens.empty()) {
            std::cout << "ERRO: Comando 'help' não aceita parâmetros.\n";
            return;
        }
        std::cout << "\n=== COMANDOS DISPONÍVEIS ===\n";
        std::cout << "jardim <linhas> <colunas> - Criar jardim (max 26x26)\n";
        std::cout << "avanca [n] - Avancar n instantes (padrão: 1)\n";
        std::cout << "lplantas - Listar todas as plantas\n";
        std::cout << "lplanta <pos> - Listar planta na posicão (ex: lplanta ab)\n";
        std::cout << "larea - Listar todas as posicões não vazias\n";
        std::cout << "lsolo <pos> [raio] - Listar solo na posicão\n";
        std::cout << "lferr - Listar ferramentas do jardineiro\n";
        std::cout << "colhe <pos> - Colher planta (ex: colhe fb)\n";
        std::cout << "planta <pos> <tipo> - Plantar (tipo: c/r/e/x)\n";
        std::cout << "larga - Largar ferramenta da mão\n";
        std::cout << "pega <num> - Pegar ferramenta por número de série\n";
        std::cout << "compra <tipo> - Comprar ferramenta (tipo: g/a/t/z)\n";
        std::cout << "e/d/c/b - Mover jardineiro (esquerda/direita/cima/baixo)\n";
        std::cout << "entra <pos> - Jardineiro entra no jardim\n";
        std::cout << "sai - Jardineiro sai do jardim\n";
        std::cout << "grava <nome> - Gravar estado do jardim\n";
        std::cout << "recupera <nome> - Recuperar estado gravado\n";
        std::cout << "apaga <nome> - Apagar estado gravado\n";
        std::cout << "executa <ficheiro> - Executar comandos de ficheiro\n";
        std::cout << "render - Mostrar o jardim novamente\n";
        std::cout << "clear - Limpar terminal\n";
        std::cout << "fim - Terminar simulacão\n\n";
        return;
    }

    // ========== COMANDO: clear ==========
    if (command == "clear") {
        if (!tokens.empty()) {
            std::cout << "ERRO: Comando 'clear' não aceita parâmetros.\n";
            return;
        }
        // usa ANSI escape codes para limpar o terminal
        // \033[2J - limpa o ecrã
        // \033[H - move o cursor para o topo
        std::cout << "\033[2J\033[H";
        return;
    }

    // ========== COMANDO: fim ==========
    if (command == "fim") {
        if (!tokens.empty()) {
            std::cout << "ERRO: Comando 'fim' não aceita parâmetros.\n";
            return;
        }
        std::cout << "A terminar simulacão...\n";
        Simulator::exit();
        return;
    }

    // ========== COMANDO: jardim ==========
    if (command == "jardim") {
        // validar: deve ser o primeiro comando (exceto executa)
        if (gardenInstance != nullptr && gardenInstance->isCreated()) {
            std::cout << "ERRO: Jardim já foi criado. Não pode criar novamente.\n";
            return;
        }

        // validar número de parâmetros
        if (tokens.size() != 2) {
            std::cout << "ERRO: Comando 'jardim' requer exatamente 2 parâmetros: <linhas> <colunas>\n";
            std::cout << "Exemplo: jardim 10 12\n";
            return;
        }

        // validar se são inteiros positivos
        if (!Validator::isPositiveInteger(tokens[0]) || !Validator::isPositiveInteger(tokens[1])) {
            std::cout << "ERRO: Linhas e colunas devem ser números inteiros positivos.\n";
            std::cout << "Exemplo: jardim 10 12\n";
            return;
        }

        int linhas = std::stoi(tokens[0]);
        int colunas = std::stoi(tokens[1]); // string to int

        // validar dimensões (máximo 26x26, mínimo 1x1)
        if (linhas < 1 || linhas > 26 || colunas < 1 || colunas > 26) {
            std::cout << "ERRO: Dimensões devem estar entre 1 e 26 (máximo 26x26).\n";
            std::cout << "Valores recebidos: " << linhas << "x" << colunas << "\n";
            return;
        }

        // vriar jardim
        if (gardenInstance == nullptr) {
            gardenInstance = new Garden();
        }
        gardenInstance->create(linhas, colunas);
        std::cout << "Jardim criado com sucesso (" << linhas << "x" << colunas << ").\n";
        return;
    }

    // ========== VERIFICAR SE JARDIM FOI CRIADO (para comandos que precisam) ==========
    // aqui para baixo fica apenas comandos que precisam do jardim criado (exceto o exec)
    if (command != "executa") {


        if (gardenInstance == nullptr || !gardenInstance->isCreated()) {
            std::cout << "ERRO: Deve criar o jardim primeiro com o comando: jardim <linhas> <colunas>\n";
            std::cout << "Exemplo: jardim 10 12\n";
            return;
        }
    }

    // ========== COMANDO: render ==========
    if (command == "render") {
        if (!tokens.empty()) {
            std::cout << "ERRO: Comando 'render' não aceita parâmetros.\n";
            return;
        }
        // usa ANSI escape codes para limpar o terminal
        // \033[2J - limpa o ecrã
        // \033[H - move o cursor para o topo
        gardenInstance->render();
        return;
    }

    // ========== COMANDO: avanca ==========
    if (command == "avanca") {
        int n = 1; // valor padrão

        if (tokens.size() > 1) {
            std::cout << "ERRO: Comando 'avanca' aceita no máximo 1 parâmetro opcional.\n";
            std::cout << "Uso: avanca [n] onde n é o número de instantes (padrão: 1)\n";
            std::cout << "Exemplo: avanca 10\n";
            return;
        }

        if (tokens.size() == 1) {
            if (!Validator::isPositiveInteger(tokens[0])) {
                std::cout << "ERRO: O parâmetro deve ser um número inteiro positivo.\n";
                std::cout << "Exemplo: avanca 5\n";
                return;
            }
            n = std::stoi(tokens[0]);
            if (n < 1) {
                std::cout << "ERRO: Número de instantes deve ser maior que 0.\n";
                return;
            }
        }

        // executar simulação para n instantes
        for (int instant = 1; instant <= n; instant++) {
            std::cout << "\n=== INSTANTE " << instant << " ==="<< std::endl;
            
            // processar todas as plantas (absorção, tick, morte)
            handlePlants(gardenInstance);
            
            // processar efeito de aura das Auroras
            handleAurora(gardenInstance);
            
            // multiplicação das plantas (agora usando polimorfismo)
            handleMultiplication(gardenInstance);
            
            // usar ferramenta automática se o jardineiro estiver no jardim
            handleTool(gardenInstance);
            
            // reset contadores de turno
            Gardener* gardener = gardenInstance->getGardener();
            if (gardener != nullptr) {
                gardener->resetTurnCounters();
            }
            
            // renderizar jardim após cada instante
            gardenInstance->render();
        }
        
        std::cout << "\nSimulação avançou " << n << " instante(s).\n";
        return;
    }

    // ========== COMANDO: lplantas ==========
    if (command == "lplantas") {
        if (!tokens.empty()) {
            std::cout << "ERRO: Comando 'lplantas' não aceita parâmetros.\n";
            std::cout << "Uso: lplantas\n";
            return;
        }

        // percorrer todas as células e listar plantas
        int plantCount = 0;
        std::cout << "\n=== LISTA DE PLANTAS NO JARDIM ===\n\n";

        for (int l = 0; l < gardenInstance->getLines(); l++) {
            for (int c = 0; c < gardenInstance->getCols(); c++) {
                Cell& cell = gardenInstance->getCell(l, c);
                Plant* plant = cell.getPlant();

                if (plant != nullptr) {
                    plantCount++;
                    std::cout << "Planta #" << plantCount << "\n";
                    Auxiliary::displayPlant(&cell, l, c);
                }
            }
        }

        if (plantCount == 0) {
            std::cout << "Nenhuma planta encontrada no jardim.\n";
        } else {
            std::cout << "Total: " << plantCount << " planta(s) no jardim.\n";
        }
        std::cout << "\n";

        return;
    }

    // ========== COMANDO: lplanta ==========
    if (command == "lplanta") {
        if (tokens.size() != 1) {
            std::cout << "ERRO: Comando 'lplanta' requer exatamente 1 parâmetro: <posicão>\n";
            std::cout << "Exemplo: lplanta ab (linha 'a', coluna 'b')\n";
            return;
        }

        if (!Validator::isValidPosition(tokens[0])) {
            std::cout << "ERRO: Posicão inválida. Use formato: <letra><letra> (duas letras minúsculas).\n";
            std::cout << "Exemplo: lplanta ab, lplanta ka\n";
            return;
        }

        // validar se posição está dentro dos limites do jardim
        int linha = tokens[0][0] - 'a';
        int coluna = tokens[0][1] - 'a';

        if (linha >= gardenInstance->getLines() || coluna >= gardenInstance->getCols()) {
            std::cout << "ERRO: Posicão '" << tokens[0] << "' está fora dos limites do jardim.\n";
            std::cout << "Jardim atual: " << gardenInstance->getLines() << " linhas x "
                      << gardenInstance->getCols() << " colunas\n";
            return;
        }

        // obter célula e planta
        Cell& cell = gardenInstance->getCell(linha, coluna);
        Plant* plant = cell.getPlant();

        if (plant == nullptr) {
            std::cout << "Não há nenhuma planta na posicão " << tokens[0] << ".\n";
            return;
        }

        // mostrar informações detalhadas da planta
        std::cout << "=== INFO PLANTA ===" << "\n";
        Auxiliary::displayPlant(&cell, linha, coluna);
    }

    // ========== COMANDO: larea ==========
    if (command == "larea") {
        if (!tokens.empty()) {
            std::cout << "ERRO: Comando 'larea' não aceita parâmetros.\n";
            std::cout << "Uso: larea\n";
            return;
        }

        std::cout << "\n=== POSIÇÕES NÃO VAZIAS NO JARDIM ===\n";

        int nonEmptyCount = 0;
        Gardener* gardener = gardenInstance->getGardener();

        // percorrer todas as células do jardim
        for (int l = 0; l < gardenInstance->getLines(); l++) {
            for (int c = 0; c < gardenInstance->getCols(); c++) {
                Cell& cell = gardenInstance->getCell(l, c);
                
                // verificar se célula não está vazia
                bool hasPlant = (cell.getPlant() != nullptr);
                bool hasTool = (cell.getTool() != nullptr);
                bool hasGardener = (gardener != nullptr && gardener->isInGarden() &&
                                   gardener->getLine() == l && gardener->getCol() == c);

                // se tiver qualquer conteúdo, listar
                if (hasPlant || hasTool || hasGardener) {
                    nonEmptyCount++;
                    Auxiliary::displayCell(gardenInstance,l, c, false);
                }
            }
        }

        if (nonEmptyCount == 0) {
            std::cout << "\nNenhuma posição não vazia encontrada no jardim.\n";
        } else {
            std::cout << "\nTotal: " << nonEmptyCount << " posição(ões) não vazia(s).\n";
        }
        std::cout << "\n";

        return;
    }

    // ========== COMANDO: lsolo ==========
    if (command == "lsolo") {
        if (tokens.empty() || tokens.size() > 2) {
            std::cout << "ERRO: Comando 'lsolo' requer 1 ou 2 parâmetros: <posicão> [raio]\n";
            std::cout << "Exemplos: lsolo df\n";
            std::cout << "          lsolo df 2\n";
            return;
        }

        if (!Validator::isValidPosition(tokens[0])) {
            std::cout << "ERRO: Posicão inválida. Use formato: <letra><letra> (duas letras minúsculas).\n";
            std::cout << "Exemplo: lsolo df ou lsolo df 2\n";
            return;
        }

        // validar se posição está dentro dos limites do jardim
        int linha = tokens[0][0] - 'a';
        int coluna = tokens[0][1] - 'a';

        if (linha >= gardenInstance->getLines() || coluna >= gardenInstance->getCols()) {
            std::cout << "ERRO: Posicão '" << tokens[0] << "' está fora dos limites do jardim.\n";
            std::cout << "Jardim atual: " << gardenInstance->getLines() << " linhas x "
                      << gardenInstance->getCols() << " colunas\n";
            return;
        }

        int raio = 0; // 0 significa apenas a posição central
        if (tokens.size() == 2) {
            if (!Validator::isPositiveInteger(tokens[1])) {
                std::cout << "ERRO: Raio deve ser um número inteiro positivo.\n";
                std::cout << "Exemplo: lsolo df 2\n";
                return;
            }

            raio = std::stoi(tokens[1]);
            if (raio < 1) {
                std::cout << "ERRO: Raio deve ser maior que 0.\n";
                return;
            }
        }

        // se raio = 0, mostrar apenas a posição central
        if (raio == 0) {
            Auxiliary::displayCell(gardenInstance,linha, coluna, true);
        } else {
            // mostrar area ao redor
            std::cout << "\n=== ÁREA DE RAIO " << raio << " CENTRADA EM " 
                      << (char)('A' + linha) << (char)('A' + coluna) << " ===\n";

            int cellCount = 0;
            // iterar sobre o quadrado de raio n
            for (int l = linha - raio; l <= linha + raio; l++) {
                for (int c = coluna - raio; c <= coluna + raio; c++) {
                    // verificar se está dentro dos limites do jardim
                    if (l >= 0 && l < gardenInstance->getLines() && 
                        c >= 0 && c < gardenInstance->getCols()) {
                        
                        cellCount++;
                        Auxiliary::displayCell(gardenInstance,l, c, false);
                    }
                }
            }

            std::cout << "\nTotal: " << cellCount << " posição(ões) listada(s).\n\n";
        }

        return;
    }

    // ========== COMANDO: lferr ==========
    if (command == "lferr") {
        if (!tokens.empty()) {
            std::cout << "ERRO: Comando 'lferr' não aceita parâmetros.\n";
            std::cout << "Uso: lferr\n";
            return;
        }

        Gardener* gardener = gardenInstance->getGardener();
        if (gardener == nullptr) {
            std::cout << "ERRO: Jardineiro não encontrado.\n";
            return;
        }

        std::cout << "\n=== FERRAMENTAS DO JARDINEIRO ===\n\n";

        // listar ferramenta na mão (se existir)
        Tool* currentTool = gardener->getCurrentTool();
        if (currentTool != nullptr) {
            std::cout << "⭐ FERRAMENTA NA MÃO:\n";
            Auxiliary::displayTool(currentTool);
            std::cout << "\n";
        } else {
            std::cout << "Nenhuma ferramenta na mão.\n\n";
        }

        // listar ferramentas no inventário
        std::vector<Tool*>& tools = gardener->getTools();
        
        if (tools.empty()) {
            std::cout << "Inventário vazio - não há ferramentas guardadas.\n";
        } else {
            std::cout << "FERRAMENTAS NO INVENTÁRIO: (" << tools.size() << " total)\n\n";
            
            int count = 1;
            for (Tool* tool : tools) {
                std::cout << "Ferramenta #" << count << ":\n";
                Auxiliary::displayTool(tool);
                std::cout << "\n";
                count++;
            }
        }

        std::cout << "\n";
        return;
    }

    // ========== COMANDO: colhe ==========
    if (command == "colhe") {
        if (tokens.size() != 1) {
            std::cout << "ERRO: Comando 'colhe' requer exatamente 1 parâmetro: <posicão>\n";
            std::cout << "Exemplo: colhe fb\n";
            return;
        }

        if (!Validator::isValidPosition(tokens[0])) {
            std::cout << "ERRO: Posicão inválida. Use formato: <letra><letra> (duas letras minúsculas).\n";
            std::cout << "Exemplo: colhe fb\n";
            return;
        }

        // validar se posição está dentro dos limites do jardim
        int linha = tokens[0][0] - 'a';
        int coluna = tokens[0][1] - 'a';

        if (linha >= gardenInstance->getLines() || coluna >= gardenInstance->getCols()) {
            std::cout << "ERRO: Posicão '" << tokens[0] << "' está fora dos limites do jardim.\n";
            std::cout << "Jardim atual: " << gardenInstance->getLines() << " linhas x "
                      << gardenInstance->getCols() << " colunas\n";
            return;
        }

        // verificar se jardineiro pode colher
        Gardener* gardener = gardenInstance->getGardener();
        if (gardener == nullptr) {
            std::cout << "ERRO: Jardineiro não encontrado.\n";
            return;
        }
        
        if (!gardener->canHarvest()) {
            std::cout << "ERRO: Limite de colheitas atingido (" 
                      << gardener->getMaxHarvests() << " máximo por turno).\n";
            std::cout << "Use 'avanca' para passar ao próximo instante.\n";
            return;
        }
        
        // verificar se há planta na posição
        Cell& cell = gardenInstance->getCell(linha, coluna);
        Plant* plant = cell.getPlant();
        
        if (plant == nullptr) {
            std::cout << "ERRO: Não há nenhuma planta na posição " << tokens[0] << ".\n";
            return;
        }
        
        // colher planta (apagar sem devolver recursos ao solo)
        std::cout << "Planta " << plant->getType() << " colhida na posição " << tokens[0] << ".\n";
        delete plant;
        cell.setPlant(nullptr);
        gardener->incrementHarvests();
        
        gardenInstance->render();
        return;
    }

    // ========== COMANDO: planta ==========
    if (command == "planta") {
        if (tokens.size() != 2) {
            std::cout << "ERRO: Comando 'planta' requer exatamente 2 parâmetros: <posicão> <tipo>\n";
            std::cout << "Exemplo: planta fb c (planta cacto na posicão fb)\n";
            return;
        }

        if (!Validator::isValidPosition(tokens[0])) {
            std::cout << "ERRO: Posicão inválida. Use formato: <letra><letra> (duas letras minúsculas).\n";
            std::cout << "Exemplo: planta fb c\n";
            return;
        }

        // validar se posição está dentro dos limites do jardim
        int linha = tokens[0][0] - 'a';
        int coluna = tokens[0][1] - 'a';

        if (linha >= gardenInstance->getLines() || coluna >= gardenInstance->getCols()) {
            std::cout << "ERRO: Posicão '" << tokens[0] << "' está fora dos limites do jardim.\n";
            std::cout << "Jardim atual: " << gardenInstance->getLines() << " linhas x "
                      << gardenInstance->getCols() << " colunas\n";
            return;
        }

        if (tokens[1].length() != 1 || !Validator::isValidPlantType(tokens[1][0])) {
            std::cout << "ERRO: Tipo de planta inválido.\n";
            std::cout << "Tipos válidos:\n";
            std::cout << "  c - Cacto\n";
            std::cout << "  r - Roseira\n";
            std::cout << "  e - Erva daninha\n";
            std::cout << "  x - Planta exótica\n";
            std::cout << "Exemplo: planta fb c\n";
            return;
        }

        // verificar se posição já tem planta
        Cell& cell = gardenInstance->getCell(linha, coluna);
        if (cell.getPlant() != nullptr) {
            std::cout << "ERRO: Já existe uma planta na posicão " << tokens[0] << ".\n";
            return;
        }

        // verificar limite de plantações por turno (2)
        Gardener* gardener = gardenInstance->getGardener();
        if (!gardener->canPlant()) {
            std::cout << "ERRO: Limite de plantações por turno atingido (" 
                      << gardener->getMaxPlantations() << " máximo).\n";
            std::cout << "Use 'avanca' para passar ao próximo instante.\n";
            return;
        }

        // criar planta do tipo especificado
        Plant* newPlant = nullptr;
        char tipo = tokens[1][0];
        
        switch(tipo) {
            case 'c':
                newPlant = new Cacto();
                break;
            case 'r':
                newPlant = new Roseira();
                break;
            case 'e':
                newPlant = new ErvaDaninha();
                break;
            case 'x':
                newPlant = new Aurora();
                break;
        }

        // adicionar planta ao jardim
        gardenInstance->addPlant(newPlant, linha, coluna);
        gardener->incrementPlantations();

        std::cout << "Planta do tipo '" << tokens[1] << "' plantada na posicão " << tokens[0] << ".\n";
        gardenInstance->render();

        
        return;
    }

    // ========== COMANDO: larga ==========
    if (command == "larga") {
        if (!tokens.empty()) {
            std::cout << "ERRO: Comando 'larga' não aceita parâmetros.\n";
            std::cout << "Uso: larga (larga a ferramenta que está na mão)\n";
            return;
        }

        Gardener* gardener = gardenInstance->getGardener();
        if (gardener == nullptr) {
            std::cout << "ERRO: Jardineiro não encontrado.\n";
            return;
        }

        Tool* currentTool = gardener->getCurrentTool();
        if (currentTool == nullptr) {
            std::cout << "ERRO: Não há nenhuma ferramenta na mão.\n";
            return;
        }

        // largar ferramenta (remover da mão, mas continua no inventário)
        std::cout << "Jardineiro largou " << currentTool->getName() 
                  << " (Serial: " << currentTool->getSerialNum() << ").\n";
        gardener->setCurrentTool(nullptr); // usa o overload da fx
        return;
    }

    // ========== COMANDO: pega ==========
    if (command == "pega") {
        if (tokens.size() != 1) {
            std::cout << "ERRO: Comando 'pega' requer exatamente 1 parâmetro: <número de série>\n";
            std::cout << "Exemplo: pega 7 (pega a ferramenta com número de série 7)\n";
            return;
        }

        if (!Validator::isPositiveInteger(tokens[0])) {
            std::cout << "ERRO: Número de série deve ser um número inteiro positivo.\n";
            std::cout << "Exemplo: pega 7\n";
            return;
        }

        int serialNum = std::stoi(tokens[0]);
        if (serialNum < 1) {
            std::cout << "ERRO: Número de série deve ser maior que 0.\n";
            return;
        }

        Gardener* gardener = gardenInstance->getGardener();
        if (gardener == nullptr) {
            std::cout << "ERRO: Jardineiro não encontrado.\n";
            return;
        }

        // verificar se ferramenta existe no inventário
        bool found = false;
        Tool* targetTool = nullptr;
        for (Tool* tool : gardener->getTools()) {
            if (tool->getSerialNum() == serialNum) {
                found = true;
                targetTool = tool;
                break;
            }
        }

        if (!found) {
            std::cout << "ERRO: Ferramenta com número de série " << serialNum 
                      << " não encontrada no inventário.\n";
            std::cout << "Use 'lferr' para ver as ferramentas disponíveis.\n";
            return;
        }

        // colocar ferramenta na mão
        gardener->setCurrentTool(serialNum);
        std::cout << "Jardineiro pegou " << targetTool->getName() 
                  << " (Serial: " << serialNum << ").\n";
        return;
    }

    // ========== COMANDO: compra ==========
    if (command == "compra") {
        if (tokens.size() != 1) {
            std::cout << "ERRO: Comando 'compra' requer exatamente 1 parâmetro: <tipo>\n";
            std::cout << "Exemplo: compra a (compra um pacote de adubo)\n";
            return;
        }

        if (tokens[0].length() != 1 || !Validator::isValidToolType(tokens[0][0])) {
            std::cout << "ERRO: Tipo de ferramenta inválido.\n";
            std::cout << "Tipos válidos:\n";
            std::cout << "  g - Regador\n";
            std::cout << "  a - Adubo (pacote)\n";
            std::cout << "  t - Tesoura de poda\n";
            std::cout << "  z - Pulverizador\n";
            std::cout << "Exemplo: compra a\n";
            return;
        }

        Gardener* gardener = gardenInstance->getGardener();
        if (gardener == nullptr) {
            std::cout << "ERRO: Jardineiro não encontrado.\n";
            return;
        }

        // criar ferramenta do tipo especificado
        Tool* newTool = nullptr;
        char toolType = tokens[0][0];
        
        switch (toolType) {
            case 'g':
                newTool = new Regador();
                break;
            case 'a':
                newTool = new Adubo();
                break;
            case 't':
                newTool = new Tesoura();
                break;
            case 'z':
                newTool = new Pulverizador();
                break;
            default:
                std::cout << "ERRO: Tipo de ferramenta não reconhecido.\n";
                return;
        }

        if (newTool == nullptr) {
            std::cout << "ERRO: Falha ao criar ferramenta.\n";
            return;
        }

        // adicionar ao inventário do jardineiro
        gardener->addTool(newTool);
        
        std::cout << "Jardineiro comprou " << newTool->getName() 
                  << " (Serial: " << newTool->getSerialNum() << ").\n";
        return;
    }

    // ========== COMANDOS DE MOVIMENTO ==========
    if (command == "e" || command == "d" || command == "c" || command == "b") {
        if (!tokens.empty()) {
            std::cout << "ERRO: Comandos de movimento não aceitam parâmetros.\n";
            std::cout << "Uso: e (esquerda), d (direita), c (cima), b (baixo)\n";
            return;
        }

        Gardener* gardener = gardenInstance->getGardener();
        if (gardener == nullptr) {
            std::cout << "ERRO: Jardineiro não encontrado.\n";
            return;
        }

        // verificar se jardineiro está no jardim
        if (!gardener->isInGarden()) {
            std::cout << "ERRO: Jardineiro não está no jardim. Use 'entra <pos>' primeiro.\n";
            return;
        }

        // verificar se pode mover
        if (!gardener->canMove()) {
            std::cout << "ERRO: Limite de movimentos atingido (" 
                      << gardener->getMaxMovements() << " máximo por turno).\n";
            std::cout << "Use 'avanca' para passar ao próximo instante.\n";
            return;
        }

        // determinar direção e calcular nova posição
        int deltaLine = 0, deltaCol = 0;
        std::string direction;
        
        if (command == "e") {
            direction = "esquerda";
            deltaCol = -1;
        } else if (command == "d") {
            direction = "direita";
            deltaCol = 1;
        } else if (command == "c") {
            direction = "cima";
            deltaLine = -1;
        } else if (command == "b") {
            direction = "baixo";
            deltaLine = 1;
        }

        // calcular nova posição
        int newLine = gardener->getLine() + deltaLine;
        int newCol = gardener->getCol() + deltaCol;

        // verificar limites do jardim
        if (newLine < 0 || newLine >= gardenInstance->getLines() || 
            newCol < 0 || newCol >= gardenInstance->getCols()) {
            std::cout << "ERRO: Movimento para " << direction 
                      << " sairia dos limites do jardim.\n";
            std::cout << "Posição atual: " << (char)('A' + gardener->getLine()) 
                      << (char)('A' + gardener->getCol()) << "\n";
            return;
        }

        // executar movimento
        if (gardener->move(deltaLine, deltaCol)) {
            std::cout << "Jardineiro moveu-se para " << direction << ". ";
            std::cout << "Nova posição: " << (char)('A' + gardener->getLine()) 
                      << (char)('A' + gardener->getCol()) << "\n";
                      
            gardenInstance->handleToolCheck();
            gardenInstance->render();
        } else {
            std::cout << "ERRO: Não foi possível mover o jardineiro.\n";
        }
        
        return;
    }

    // ========== COMANDO: entra ==========
    if (command == "entra") {
        if (tokens.size() != 1) {
            std::cout << "ERRO: Comando 'entra' requer exatamente 1 parâmetro: <posicão>\n";
            std::cout << "Exemplo: entra fg (jardineiro entra na posicão fg)\n";
            return;
        }

        if (!Validator::isValidPosition(tokens[0])) {
            std::cout << "ERRO: Posicão inválida. Use formato: <letra><letra> (duas letras minúsculas).\n";
            std::cout << "Exemplo: entra fg\n";
            return;
        }

        // validar se posição está dentro dos limites do jardim
        int linha = tokens[0][0] - 'a';
        int coluna = tokens[0][1] - 'a';

        if (linha >= gardenInstance->getLines() || coluna >= gardenInstance->getCols()) {
            std::cout << "ERRO: Posicão '" << tokens[0] << "' está fora dos limites do jardim.\n";
            std::cout << "Jardim atual: " << gardenInstance->getLines() << " linhas x "
                      << gardenInstance->getCols() << " colunas\n";
            return;
        }

        Gardener* gardener = gardenInstance->getGardener();
        if (gardener == nullptr) {
            std::cout << "ERRO: Jardineiro não encontrado.\n";
            return;
        }

        // verificar se pode entrar/teletransportar
        if (gardener->isInGarden()) {
            // Já está no jardim - teletransportar
            if (!gardener->canEnterLeave()) {
                std::cout << "ERRO: Limite de entradas/saídas atingido (" 
                          << gardener->getMaxEntrances() << " máximo por turno).\n";
                std::cout << "Use 'avanca' para passar ao próximo instante.\n";
                return;
            }
            
            // teletransportar (conta como entrada)
            if (gardener->enter(linha, coluna)) {
                std::cout << "Jardineiro teletransportou-se para a posicão " 
                          << tokens[0] << ".\n";
                
            }
        } else {
            // não está no jardim - entrar
            if (!gardener->canEnterLeave()) {
                std::cout << "ERRO: Limite de entradas/saídas atingido (" 
                          << gardener->getMaxEntrances() << " máximo por turno).\n";
                std::cout << "Use 'avanca' para passar ao próximo instante.\n";
                return;
            }
            
            if (gardener->enter(linha, coluna)) {
                std::cout << "Jardineiro entrou no jardim na posicão " 
                          << tokens[0] << ".\n";
                
            } else {
                std::cout << "ERRO: Não foi possível entrar no jardim.\n";
            }
        }
        gardenInstance->handleToolCheck();
        gardenInstance->render();
        return;
    }

    // ========== COMANDO: sai ==========
    if (command == "sai") {
        if (!tokens.empty()) {
            std::cout << "ERRO: Comando 'sai' não aceita parâmetros.\n";
            std::cout << "Uso: sai (jardineiro sai do jardim)\n";
            return;
        }

        Gardener* gardener = gardenInstance->getGardener();
        if (gardener == nullptr) {
            std::cout << "ERRO: Jardineiro não encontrado.\n";
            return;
        }

        // verificar se jardineiro está no jardim
        if (!gardener->isInGarden()) {
            std::cout << "ERRO: Jardineiro já está fora do jardim.\n";
            return;
        }

        // verificar limite de entradas/saídas
        if (!gardener->canEnterLeave()) {
            std::cout << "ERRO: Limite de entradas/saídas atingido (" 
                      << gardener->getMaxEntrances() << " máximo por turno).\n";
            std::cout << "Use 'avanca' para passar ao próximo instante.\n";
            return;
        }

        gardener->leaveGarden();
        std::cout << "Jardineiro saiu do jardim.\n";
        gardenInstance->render();
        
        return;
    }

    // ========== COMANDO: grava ==========
    if (command == "grava") {
        if (tokens.size() != 1) {
            std::cout << "ERRO: Comando 'grava' requer exatamente 1 parâmetro: <nome>\n";
            std::cout << "Exemplo: grava teste (grava o estado com o nome 'teste')\n";
            return;
        }

        // validar se nome não está vazio
        if (tokens[0].empty()) {
            std::cout << "ERRO: Nome do save não pode estar vazio.\n";
            return;
        }

        if (GardenSnapshot::create(tokens[0], gardenInstance)) {
            std::cout << "Estado do jardim gravado com o nome '" << tokens[0] << "'.\n";
        } else {
            std::cout << "ERRO: Não foi possível gravar o estado do jardim.\n";
        }
        return;
    }

    // ========== COMANDO: recupera ==========
    if (command == "recupera") {
        if (tokens.size() != 1) {
            std::cout << "ERRO: Comando 'recupera' requer exatamente 1 parâmetro: <nome>\n";
            std::cout << "Exemplo: recupera teste (recupera o save com nome 'teste')\n";
            return;
        }

        // validar se nome não está vazio
        if (tokens[0].empty()) {
            std::cout << "ERRO: Nome do save não pode estar vazio.\n";
            return;
        }

        if (GardenSnapshot::restore(tokens[0], gardenInstance)) {
            std::cout << "Estado do jardim recuperado do save '" << tokens[0] << "'.\n";

            gardenInstance->render();
        } else {
            std::cout << "ERRO: Não foi possível recuperar o estado.\n";
        }
        return;
    }

    // ========== COMANDO: apaga ==========
    if (command == "apaga") {
        if (tokens.size() != 1) {
            std::cout << "ERRO: Comando 'apaga' requer exatamente 1 parâmetro: <nome>\n";
            std::cout << "Exemplo: apaga teste (apaga o save com nome 'teste')\n";
            return;
        }

        // validar se nome não está vazio
        if (tokens[0].empty()) {
            std::cout << "ERRO: Nome do save não pode estar vazio.\n";
            return;
        }

        if (GardenSnapshot::remove(tokens[0])) {
            std::cout << "Save '" << tokens[0] << "' apagado com sucesso.\n";
        } else {
            std::cout << "ERRO: Save '" << tokens[0] << "' não existe.\n";
        }
        return;
    }

    // ========== COMANDO: executa ==========
    if (command == "executa") {
        if (tokens.size() != 1) {
            std::cout << "ERRO: Comando 'executa' requer exatamente 1 parâmetro: <nome-do-ficheiro>\n";
            std::cout << "Exemplo: executa cmdteste.txt\n";
            return;
        }

        // validar se nome do ficheiro não está vazio
        if (tokens[0].empty()) {
            std::cout << "ERRO: Nome do ficheiro não pode estar vazio.\n";
            return;
        }

        // abrir ficheiro
        std::ifstream file(tokens[0]);
        if (!file.is_open()) {
            std::cout << "ERRO: Não foi possível abrir o ficheiro '" << tokens[0] << "'.\n";
            return;
        }

        std::cout << "A executar comandos do ficheiro '" << tokens[0] << "'...\n\n";
        
        std::string line;
        int lineNum = 0;
        while (std::getline(file, line)) {
            lineNum++;
            
            // ignorar linhas vazias
            if (line.empty()) {
                continue;
            }
            
            std::cout << "[Linha " << lineNum << "] " << line << "\n";
            
            // executar comando
            parse(line);
            std::cout << "\n";
        }
        
        file.close();
        std::cout << "Execução do ficheiro concluída.\n";
        return;
    }

    // ========== COMANDO DESCONHECIDO ==========
    std::cout << "ERRO: Comando '" << command << "' não reconhecido.\n";
    std::cout << "Use 'help' para ver a lista de comandos disponíveis.\n";
}

// ==================== FUNÇÕES AUXILIARES DO COMANDO AVANCA ====================

void Commands::handlePlants(Garden* garden) {
    // processar todas as plantas (cada planta é responsável pelo seu ciclo)
    for (int l = 0; l < garden->getLines(); l++) {
        for (int c = 0; c < garden->getCols(); c++) {
            Cell& cell = garden->getCell(l, c);
            Plant* plant = cell.getPlant();
            
            if (plant != nullptr) {
                // tick da planta (absorção, envelhecimento, perdas)
                plant->tick(cell);
                
                // verificar se deve morrer
                bool shouldDie = plant->shouldDie();
                
                // roseira: verificar condição adicional de morte (todas vizinhas ocupadas)
                if (plant->getType() == "Roseira") {
                    if (garden->areAllNeighborsOccupied(l, c)) {
                        shouldDie = true;
                    }
                }
                
                if (shouldDie) {
                    std::string plantType = plant->getType();
                    std::string pos = std::string(1, (char)('A' + l)) + (char)('A' + c);
                    
                    std::cout << "Planta " << plantType << " em " << pos << " morreu.\n";
                    
                    // devolver recursos ao solo
                    plant->giveWater(cell);
                    plant->giveNutrients(cell);
                    
                    delete plant;
                    cell.setPlant(nullptr);
                }
            }
        }
    }
}

void Commands::handleAurora(Garden* garden) {
    // processar efeito de aura das Auroras
    for (int l = 0; l < garden->getLines(); l++) {
        for (int c = 0; c < garden->getCols(); c++) {
            Cell& cell = garden->getCell(l, c);
            Plant* plant = cell.getPlant();
            
            if (plant != nullptr && plant->getType() == "Aurora (Planta Exótica)") {
                Aurora* aurora = dynamic_cast<Aurora*>(plant);
                if (aurora != nullptr) {
                    // aplicar efeito a cada 5 instantes
                    if (aurora->getAge() % 5 == 0 && aurora->getAge() > 0) {
                        aurora->applyAuraEffect(*garden, l, c);
                    }
                }
            }
        }
    }
}

void Commands::handleMultiplication(Garden* garden) {
    // processar multiplicação
    for (int l = 0; l < garden->getLines(); l++) {
        for (int c = 0; c < garden->getCols(); c++) {
            garden->processPlantMultiplication(l, c);
        }
    }
}

void Commands::handleTool(Garden* garden) {
    // usar ferramenta automática se jardineiro estiver no jardim
    Gardener* gardener = garden->getGardener();
    if (gardener != nullptr && gardener->isInGarden()) {
        Tool* currentTool = gardener->getCurrentTool();
        if (currentTool != nullptr) {
            Cell& gardenerCell = garden->getCell(gardener->getLine(), gardener->getCol());
            
            // verificar se é Pulverizador para usar overload específico
            Pulverizador* pulv = dynamic_cast<Pulverizador*>(currentTool);
            if (pulv != nullptr) {
                pulv->use(gardenerCell, garden, gardener->getLine(), gardener->getCol());
            } else {
                currentTool->use(gardenerCell);
            }
            
            // verificar se ferramenta ficou vazia
            if (currentTool->isEmpty()) {
                std::cout << "Ferramenta " << currentTool->getName() 
                          << " esgotada e removida do inventário.\n";
                gardener->removeTool(currentTool->getSerialNum());
                gardener->setCurrentTool(nullptr);
            }
        }
    }
}