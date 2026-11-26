#include "Cell.h"
#include "../../entity/plants/Plant.h"
#include "../../entity/tools/Tool.h"
#include "../../utils/auxiliary/Auxiliary.h"
#include "../../utils/Settings.h"


Cell::Cell() : water(Auxiliary::getRandomInt(Settings::Jardim::agua_min, Settings::Jardim::agua_max)), 
               nutrients(Auxiliary::getRandomInt(Settings::Jardim::nutrientes_min, Settings::Jardim::nutrientes_max)), 
               plant(nullptr), 
               tool(nullptr) 
{
    // inicializar água e nutrientes com valores aleatórios
    // inicializar ponteiros a nullptr para evitar segmentation faults
}

Cell::~Cell() {
    // libertar memória da planta se existir
    if (plant != nullptr) {
        delete plant;
        plant = nullptr;
    }
    
    // libertar memória da ferramenta se existir
    if (tool != nullptr) {
        delete tool;
        tool = nullptr;
    }
}

int Cell::getWater() {
    return water;
}

int Cell::getNutrients() {
    return nutrients;
}

Plant* Cell::getPlant() {
    return plant;
}

Tool* Cell::getTool() {
    return tool;
}

void Cell::setWater(int w) {
    // garantir que água nunca fica negativa
    this->water = (w < 0) ? 0 : w;
}

void Cell::setNutrients(int n) {
    // garantir que nutrientes nunca ficam negativos
    this->nutrients = (n < 0) ? 0 : n;
}

void Cell::setPlant(Plant* p) {
    // apenas apagar se o ponteiro novo for diferente do antigo
    // e se o ponteiro antigo não for nullptr
    // se p == nullptr, significa que o caller já fez delete e só quer limpar o ponteiro
    // isto impede erros de chamar um pointer null quando uma planta morre
    if (this->plant != nullptr && this->plant != p && p != nullptr) {
        delete this->plant;
    }
    this->plant = p;
}

void Cell::setTool(Tool* t) {
    // não dar delete aqui se t == nullptr, a tool pode estar a ser transferida para o jardineiro
    // a responsabilidade de dar delete passa para quem recebe a ferramenta
    // só se elimina a anterior quando substituímos por outra ferramenta
    if (this->tool != nullptr && this->tool != t && t != nullptr) {
        delete this->tool;
    }
    this->tool = t;
}
