#include "../../core/Simulator.h"
#include "../../core/garden/Garden.h"
#include "../../core/garden/Cell.h"
#include "../../entity/gardener/Gardener.h"
#include "../../entity/plants/Cacto.h"
#include "../../entity/plants/Roseira.h"
#include "../../entity/plants/Ervadaninha.h"
#include "../../entity/plants/Aurora.h"
#include "../../entity/tools/Tool.h"

#include "Auxiliary.h"

#include <sstream>
#include <vector>
#include <cctype>
#include <random>

void Auxiliary::displayPlant(Cell* cell, int lin, int col) {
    Plant* plant = cell->getPlant();
    char linhaLetra = 'A' + lin;
    char colunaLetra = 'A' + col;

    std::cout << "  Tipo: " << plant->getType() << " (" << plant->getRenderValue() << ")\n";
    std::cout << "  Posicão: " << linhaLetra << colunaLetra
                << " (linha " << lin << ", coluna " << col << ")\n";
    std::cout << "  Beleza: " << plant->getBeauty() << "\n";
    std::cout << "  Idade: " << plant->getAge() << " instantes\n";
    std::cout << "  Água interna: " << plant->getWater() << "\n";
    std::cout << "  Nutrientes internos: " << plant->getNutrients() << "\n";
    std::cout << "  --- Solo ---\n";
    std::cout << "  Água no solo: " << cell->getWater() << "\n";
    std::cout << "  Nutrientes no solo: " << cell->getNutrients() << "\n";
    std::cout << "\n";
}

void Auxiliary::displayTool(Tool* tool) {
    std::cout << "  Tipo: " << tool->getRenderValue() << "\n";
    std::cout << "  Número de série: " << tool->getSerialNum() << "\n";
    std::cout << "  Info: " << tool->getInfo() << "\n";
    std::cout << "  Estado: " << (tool->isEmpty() ? "Vazia" : "Com conteúdo") << "\n";
}

void Auxiliary::displayCell(Garden *gardenInstance, int lin, int col, bool showHeader) {
    Cell& cell = gardenInstance->getCell(lin, col);
    char linhaLetra = 'A' + lin;
    char colunaLetra = 'A' + col;

    if (showHeader) {
        std::cout << "\n=== POSIÇÃO " << linhaLetra << colunaLetra
                  << " (linha " << lin << ", coluna " << col << ") ===\n\n";
    } else {
        std::cout << "\n--- Posição " << linhaLetra << colunaLetra << " ---\n";
    }

    // propriedades do solo
    std::cout << "Propriedades do Solo:\n";
    std::cout << "  Água: " << cell.getWater() << "\n";
    std::cout << "  Nutrientes: " << cell.getNutrients() << "\n";

    // verificar se há planta
    Plant* plant = cell.getPlant();
    if (plant != nullptr) {
        std::cout << "\nPlanta presente:\n";
        std::cout << "  Tipo: " << plant->getType() << " (" << plant->getRenderValue() << ")\n";
        std::cout << "  Beleza: " << plant->getBeauty() << "\n";
        std::cout << "  Idade: " << plant->getAge() << " instantes\n";
        std::cout << "  Água interna: " << plant->getWater() << "\n";
        std::cout << "  Nutrientes internos: " << plant->getNutrients() << "\n";
    } else {
        std::cout << "\nNenhuma planta nesta posição.\n";
    }

    // verificar se há ferramenta
    Tool* tool = cell.getTool();
    if (tool != nullptr) {
        std::cout << "\nFerramenta presente:\n";
        displayTool(tool);
    } else {
        std::cout << "\nNenhuma ferramenta nesta posição.\n";
    }

    // verificar se o jardineiro está aqui
    Gardener* gardener = gardenInstance->getGardener();
    if (gardener != nullptr && gardener->isInGarden() &&
        gardener->getLine() == lin && gardener->getCol() == col) {
        std::cout << "\nJardineiro está nesta posição!\n";
    }

    std::cout << "\n";
}

int Auxiliary::getRandomInt(const int low,const int high) {
    // usamos o std::random, isto é mais morderno do que usar o srand
    static std::random_device rd;

    // algoritmo usado
    static std::mt19937 gen(rd());

    std::uniform_int_distribution<int> dist(low, high);
    return dist(gen);
}