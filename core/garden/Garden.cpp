#include <iostream>
#include <cstdlib> // para o rand(), NAO usar os mallocs

#include "Garden.h"
#include "Cell.h"
#include "../../entity/gardener/Gardener.h"
#include "../../entity/plants/Plant.h"
#include "../../entity/tools/Tool.h"
#include "../../entity/tools/Adubo.h"
#include "../../entity/tools/Pulverizador.h"
#include "../../entity/tools/Regador.h"
#include "../../entity/tools/Tesoura.h"
#include "../../utils/auxiliary/Auxiliary.h"

// constantes para evitar magic numbers
constexpr int AMT_RANDOM_TOOLS = 3;  // quantidade de ferramentas aleatórias iniciais
constexpr int AMT_GRID_OFFSET = 3;   // offset para desenhar a grelha

// direções cardinais (Norte, Sul, Oeste, Este)
constexpr int DIRECTIONS[4][2] = {
    {-1, 0},  // Norte
    {1, 0},   // Sul
    {0, -1},  // Oeste
    {0, 1}    // Este
};

Garden::Garden() : numCols(0), numLines(0), varIsCreated(false), gardener(nullptr), cells(nullptr) {

}

Garden::~Garden() {
    if (cells != nullptr) {
        for (int i = 0; i < numLines; i++) {
            delete[] cells[i];
        }
        delete[] cells;
    }

    if (gardener != nullptr) {
        delete gardener;
    }
}

int Garden::getLines() {
    return numLines;
}

int Garden::getCols() {
    return numCols;
}

bool Garden::isCreated() {
    return this->varIsCreated;
}

void Garden::addRandomTool(int amt) {
    // lógica de colocar ferramentas aleatórias em posições aleatórias
    for (int i = 0; i < amt; i++) {
        // 1. criar uma ferramenta aleatória
        Tool* tool = createRandomTool();

        // 2. encontrar posição aleatória vazia (sem ferramenta)
        int x, y;
        do {
            getRandomCell(x, y);
        } while (getCell(x, y).getTool() != nullptr);

        // 3. colocar ferramenta na célula
        addTool(tool, x, y);
    }
}

void Garden::handleToolCheck() {
    if (gardener != nullptr && gardener->isInGarden()) {
        Cell& cell = getCell(gardener->getLine(), gardener->getCol());
        Tool* toolBefore = cell.getTool();
        
        
        gardener->tryPickupTool(cell);
        
        // spawn da tool nova
        if (toolBefore != nullptr && cell.getTool() == nullptr) {
            addRandomTool(1);
            std::cout << "Nova ferramenta apareceu no jardim!\n";
        }
    }
}

void Garden::create(int l, int c) {
    numCols = c;
    numLines = l;

    // Criar o jardineiro
    gardener = new Gardener();

    cells = new Cell*[numLines];
    for (int i = 0; i < numLines; i++) {
        cells[i] = new Cell[numCols];
    }
    
    addRandomTool(AMT_RANDOM_TOOLS);

    varIsCreated = true;
    render();
}

void Garden::render() {
    std::cout << "\n";

    //print do header

    //offset para o A da col superior nao ficar em cima do A das linhas e ficar alinhado com a grid
    for (int i=0; i < AMT_GRID_OFFSET; i++) {std::cout << ' ';}

    for (int c = 0; c < numCols; c++) {
        std::cout << columnLetter(c) << ' ';
    }
    std::cout << '\n';

    for (int l = 0; l < numLines; l++) {
        // Letra da linha à esquerda em MAIÚSCULA
        std::cout << lineLetter(l) << "  ";

        // Conteúdo de cada célula
        for (int c = 0; c < numCols; c++) {
            std::cout << getCellDisplay(l, c) << ' ';
        }

        std::cout << '\n';
    }
    std::cout << '\n';

}

char Garden::lineLetter(int line) {
    return 'A' + line;  // Maiúscula para a régua
}

char Garden::columnLetter(int column) {
    return 'A' + column;  // Maiúscula para a régua
}

char Garden::getCellDisplay(int l, int c) {
    Cell& cell = cells[l][c];

    // Prioridade: jardineiro > planta > ferramenta > espaço vazio
    if (gardener != nullptr && gardener->isInGarden() &&
        gardener->getLine() == l && gardener->getCol() == c) {
        return '*';
    }

    if (cell.getPlant() != nullptr)
        return cell.getPlant()->getRenderValue();

    if (cell.getTool() != nullptr)
        return cell.getTool()->getRenderValue();

    return '.';  // Posição vazia
}

void Garden::getRandomCell(int& x, int& y) {
    x = std::rand() % numLines;
    y = std::rand() % numCols;
}

Tool* Garden::createRandomTool() {
    int randType = Auxiliary::getRandomInt(0,3);

    switch (randType) {
        case 0:
            return new Regador();
        case 1:
            return new Adubo();
        case 2:
            return new Tesoura();
        case 3:
            return new Pulverizador();
    }

    return nullptr;
}

void Garden::addPlant(Plant* p, int x, int y) {
    this->getCell(x, y).setPlant(p);
}

void Garden::addTool(Tool* f, int x, int y) {
    this->getCell(x,y).setTool(f);
}

bool Garden::isPosValid(int x, int y) {
    return (x >= 0 && x < numLines && y >= 0 && y < numCols);
}

Cell& Garden::getCell(int x, int y) {
    if (!isPosValid(x, y)) {
        std::cerr << "ERRO FATAL: Acesso inválido a célula (" << x << ", " << y << ")\n";
        std::cerr << "Limites válidos: linhas [0-" << (numLines-1) 
                  << "], colunas [0-" << (numCols-1) << "]\n";
        exit(1);
    }
    return cells[x][y];
}

Gardener* Garden::getGardener() {
    return gardener;
}

bool Garden::findEmptyNeighbor(int x, int y, int& newX, int& newY) {
    // coletar vizinhos vazios (sem planta)
    std::vector<std::pair<int, int>> emptyNeighbors;
    
    for (int i = 0; i < 4; i++) {
        int nx = x + DIRECTIONS[i][0];
        int ny = y + DIRECTIONS[i][1];
        
        // verificar se posição é válida e não tem planta
        if (isPosValid(nx, ny) && cells[nx][ny].getPlant() == nullptr) {
            emptyNeighbors.push_back({nx, ny});
        }
    }
    
    if (emptyNeighbors.empty()) {
        return false;
    }
    
    // escolher um vizinho vazio aleatório
    int randomIndex = rand() % emptyNeighbors.size();
    newX = emptyNeighbors[randomIndex].first;
    newY = emptyNeighbors[randomIndex].second;
    
    return true;
}

bool Garden::areAllNeighborsOccupied(int x, int y) {
    for (int i = 0; i < 4; i++) {
        int nx = x + DIRECTIONS[i][0];
        int ny = y + DIRECTIONS[i][1];
        
        // se está dentro dos limites e não tem planta, retorna false
        if (isPosValid(nx, ny) && cells[nx][ny].getPlant() == nullptr) {
            return false;
        }
    }
    
    // todas as vizinhas válidas têm plantas
    return true;
}

void Garden::processPlantMultiplication(int x, int y) {
    Cell& cell = cells[x][y];
    Plant* plant = cell.getPlant();
    
    // verificar se planta existe e deve multiplicar
    if (plant == nullptr || !plant->shouldMultiply()) {
        return;
    }
    
    std::string plantType = plant->getType();
    int newX, newY;
    
    // tentar encontrar vizinho vazio
    bool foundEmpty = findEmptyNeighbor(x, y, newX, newY);
    
    // se não há vazio e planta pode matar para multiplicar
    if (!foundEmpty && plant->canKillToMultiply()) {
        // escolher qualquer vizinho válido
        std::vector<std::pair<int, int>> validNeighbors;
        
        for (int i = 0; i < 4; i++) {
            int nx = x + DIRECTIONS[i][0];
            int ny = y + DIRECTIONS[i][1];
            if (isPosValid(nx, ny)) {
                validNeighbors.push_back({nx, ny});
            }
        }
        
        if (!validNeighbors.empty()) {
            int randomIdx = rand() % validNeighbors.size();
            newX = validNeighbors[randomIdx].first;
            newY = validNeighbors[randomIdx].second;
            foundEmpty = true;
        }
    }
    
    if (foundEmpty) {
        Cell& targetCell = cells[newX][newY];
        
        // matar planta se existir (e se pode matar)
        Plant* victimPlant = targetCell.getPlant();
        if (victimPlant != nullptr && plant->canKillToMultiply()) {
            std::string victimType = victimPlant->getType();
            delete victimPlant;
            targetCell.setPlant(nullptr);
            std::cout << plantType << " matou " << victimType 
                      << " em " << (char)('A' + newX) << (char)('A' + newY) << "\n";
        }
        
        // criar descendente
        Plant* offspring = plant->createOffspring();
        if (offspring != nullptr) {
            addPlant(offspring, newX, newY);
            
            // devolver recursos ao solo
            plant->onMultiply(cell);
            
            std::cout << plantType << " em " << (char)('A' + x) << (char)('A' + y) 
                      << " multiplicou-se para " << (char)('A' + newX) << (char)('A' + newY) << "\n";
        }
    }
}