#include "Regador.h"
#include "../../utils/Settings.h"
#include "../../core/garden/Cell.h"
#include <iostream>
#include <sstream>

Regador::Regador() : Tool() {
    renderValue = 'g';
    capacity = Settings::Regador::capacidade;
    toolName = "Regador";
}

Regador::~Regador() {
    // destrutor vazio
}

void Regador::use(Cell& cell) {
    // rega a célula se ainda tiver capacidade
    if (capacity >= Settings::Regador::dose) {
        int currentWater = cell.getWater();
        cell.setWater(currentWater + Settings::Regador::dose);
        capacity -= Settings::Regador::dose;
    }
}

bool Regador::isEmpty() {
    // verifica se tem capacidade suficiente para uma dose
    return capacity < Settings::Regador::dose;
}

std::string Regador::getInfo() {
    std::ostringstream oss;
    oss << "Regador - Capacidade: " << capacity << "/" 
        << Settings::Regador::capacidade << " (Dose: " 
        << Settings::Regador::dose << ")";
    return oss.str();
}

std::string Regador::getName() {
    return toolName;
}