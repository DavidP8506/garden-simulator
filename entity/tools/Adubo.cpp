#include "Adubo.h"
#include "../../utils/Settings.h"
#include "../../core/garden/Cell.h"
#include <iostream>
#include <sstream>

Adubo::Adubo() : Tool() {
    renderValue = 'a';
    capacity = Settings::Adubo::capacidade;
    toolName = "Adubo";
}

Adubo::~Adubo() {
    // destrutor vazio
}

void Adubo::use(Cell& cell) {
    // adiciona nutrientes à célula se ainda tiver capacidade
    if (capacity >= Settings::Adubo::dose) {
        int currentNutrients = cell.getNutrients();
        cell.setNutrients(currentNutrients + Settings::Adubo::dose);
        capacity -= Settings::Adubo::dose;
    }
}

bool Adubo::isEmpty() {
    // verifica se tem capacidade suficiente para uma dose
    return capacity < Settings::Adubo::dose;
}

std::string Adubo::getInfo() {
    std::ostringstream oss;
    oss << "Adubo - Capacidade: " << capacity << "/" 
        << Settings::Adubo::capacidade << " (Dose: " 
        << Settings::Adubo::dose << ")";
    return oss.str();
}

std::string Adubo::getName() {
    return toolName;
}