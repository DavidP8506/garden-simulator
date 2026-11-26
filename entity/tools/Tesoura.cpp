#include "Tesoura.h"
#include "../../entity/plants/Plant.h"
#include "../../core/garden/Cell.h"

Tesoura::Tesoura() : Tool() {
    renderValue = 't';
    toolName= "tesoura";
}

Tesoura::~Tesoura() {}

void Tesoura::use(Cell& cell) {
    Plant* plant = cell.getPlant();
    if (plant != nullptr && plant->getBeauty() == "feio") {
        delete plant;
        cell.setPlant(nullptr);
    }
}

bool Tesoura::isEmpty() {
    return false; // Tesoura nunca se gasta
}

std::string Tesoura::getInfo() {
    return "Tesoura de Poda - Uso infinito";
}

std::string Tesoura::getName() {
    return toolName;
}