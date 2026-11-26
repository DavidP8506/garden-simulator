#include "Gardener.h"

#include "../tools/Tool.h"
#include "../../core/garden/Cell.h"
#include "../../core/garden/Garden.h"
#include "../../utils/Settings.h"

Gardener::Gardener() : line(0), col(0), isOnGarden(false), currentTool(nullptr), 
                       turnEntrances(0), turnHarvests(0), turnMovements(0), turnPlants(0) {

}

Gardener::~Gardener() {
    // libertar memória de todas as ferramentas
    for (Tool* tool : tools) {
        delete tool;
    }
    tools.clear();
    currentTool = nullptr;
}

int Gardener::getMaxMovements() {
    return Settings::Jardineiro::max_movimentos;
}

int Gardener::getMaxEntrances() {
    return Settings::Jardineiro::max_entradas_saidas;
}

int Gardener::getMaxPlantations() {
    return Settings::Jardineiro::max_plantacoes;
}

int Gardener::getMaxHarvests() {
    return Settings::Jardineiro::max_colheitas;
}

void Gardener::addTool(Tool* tool) {
    if (tool != nullptr) {
        tools.push_back(tool);
    }
}

void Gardener::removeTool(int serialNum) {
    for (auto it = tools.begin(); it != tools.end(); ++it) {
        if ((*it)->getSerialNum() == serialNum) {
            if (currentTool == *it) {
                currentTool = nullptr;
            }
            delete *it;
            tools.erase(it);
            return;
        }
    }
}

void Gardener::setCurrentTool(int serialNum) {
    // procurar ferramenta com o número de série indicado
    for (Tool* tool : tools) {
        if (tool->getSerialNum() == serialNum) {
            currentTool = tool;
            return;
        }
    }
    // se não encontrou, deixa currentTool como está (não muda nada)
}

// overload para atribuir diretamente um pointer
void Gardener::setCurrentTool(Tool* tool) {
    currentTool = tool;
}

void Gardener::tryPickupTool(Cell& cell) {
    Tool* tool = cell.getTool();
    if (tool != nullptr) {
        // adicionar ao inventário
        this->addTool(tool);
        
        // remover da célula
        cell.setTool(nullptr);
        
        // mensagem informativa
        std::cout << "Jardineiro apanhou " << tool->getName() 
                  << " (Serial: " << tool->getSerialNum() << ")!\n";
    }
}

void Gardener::resetTurnCounters() {
    turnMovements = 0;
    turnPlants = 0;
    turnHarvests = 0;
    turnEntrances = 0;
}

void Gardener::leaveGarden() {
    this->isOnGarden = false;
    incrementEntrances();
}

bool Gardener::enter(int l, int c) {
    if (!canEnterLeave()) {
        return false;
    }
    
    this->line = l;
    this->col = c;
    this->isOnGarden = true;
    incrementEntrances();
    return true;
}



bool Gardener::move(int deltaLine, int deltaCol) {
    if (!isOnGarden) {
        return false; // nao está no jardim
    }
    
    if (!canMove()) {
        return false; // atingiu limite de movimentos
    }
    
    // Atualizar posição
    this->line += deltaLine;
    this->col += deltaCol;
    incrementMovements();
    return true;
}

bool Gardener::canMove() {
    return this->turnMovements < getMaxMovements();
}

bool Gardener::canPlant() {
    return this->turnPlants < getMaxPlantations();
}

bool Gardener::canHarvest() {
    return this->turnHarvests < getMaxHarvests();
}

bool Gardener::canEnterLeave() {
    return this->turnEntrances < getMaxEntrances();
}

bool Gardener::isInGarden() {
    return isOnGarden;
}

void Gardener::incrementMovements() {
    this->turnMovements++;
}

void Gardener::incrementEntrances() {
    this->turnEntrances++;
}

void Gardener::incrementPlantations() {
    this->turnPlants++;
}

void Gardener::incrementHarvests() {
    this->turnHarvests++;
}

int Gardener::getLine() const {
    return line;
}

int Gardener::getCol() const {
    return col;
}

Tool* Gardener::getCurrentTool() {
    return currentTool;
}

std::vector<Tool*>& Gardener::getTools() {
    return tools;
}

