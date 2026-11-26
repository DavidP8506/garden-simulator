#include "Pulverizador.h"
#include "../../core/garden/Cell.h"
#include "../../core/garden/Garden.h"
#include <iostream>
#include <sstream>

Pulverizador::Pulverizador() : Tool() {
    renderValue = 'z';
    
    // inicializar atributos do pulverizador
    waterRegen = 0;
    nutrientRegen = 0;
    maxUses = 10;           // 10 usos totais
    usesLeft = maxUses;
    toolName = "Pulverizador";
}

Pulverizador::~Pulverizador() {
    // destrutor vazio por enquanto
}

void Pulverizador::use(Cell& cell) {
    // método standard da interface (não faz nada sozinho)
    // usar o overload use(Cell&, Garden*, int, int) 
}

void Pulverizador::use(Cell& cell, Garden* garden, int x, int y) {
    if (usesLeft <= 0 || garden == nullptr) return;
    
    // absorver 10% da água e nutrientes da célula central
    int waterAbsorbed = cell.getWater() / 10;
    int nutrientsAbsorbed = cell.getNutrients() / 10;
    
    cell.setWater(cell.getWater() - waterAbsorbed);
    cell.setNutrients(cell.getNutrients() - nutrientsAbsorbed);
    
    // dividir recursos pelas 4 células vizinhas (cima, baixo, esquerda, direita)
    int waterPerNeighbor = waterAbsorbed / 4;
    int nutrientsPerNeighbor = nutrientsAbsorbed / 4;
    
    // direções: cima, baixo, esquerda, direita
    int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    
    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i][0];
        int ny = y + directions[i][1];
        
        // verificar se posição é válida
        if (garden->isPosValid(nx, ny)) {
            Cell& neighborCell = garden->getCell(nx, ny);
            neighborCell.setWater(neighborCell.getWater() + waterPerNeighbor);
            neighborCell.setNutrients(neighborCell.getNutrients() + nutrientsPerNeighbor);
        }
    }
    
    usesLeft--;
}

bool Pulverizador::isEmpty() {
    // implementar resto dps
    return usesLeft <= 0;
}

std::string Pulverizador::getInfo() {
    std::ostringstream oss;
    oss << "Pulverizador - Usos restantes: " << usesLeft << "/" 
        << maxUses << " (Raio: " << RAIO << ")";
    return oss.str();
}


int Pulverizador::getWaterRegen() const {
    return waterRegen;
}

int Pulverizador::getNutrientRegen() const {
    return nutrientRegen;
}

int Pulverizador::getUsesLeft() const {
    return usesLeft;
}

std::string Pulverizador::getName() {
    return toolName;
}