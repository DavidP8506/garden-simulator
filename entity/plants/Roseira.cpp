#include "Roseira.h"
#include "../../utils/Settings.h"
#include "../../core/garden/Cell.h"

constexpr int ROSEIRA_OFFSPRING_NUTRIENTS = 25;

Roseira::Roseira() : Plant("bonito") {
    renderValue = 'r';

    water = Settings::Roseira::inicial_agua;        // 25
    nutrients = Settings::Roseira::inicial_nutrientes;  // 25
}

Roseira::~Roseira() {
    // destrutor vazio, limpeza feita pela classe base
}

std::string Roseira::getType() {
    return "Roseira";
}

void Roseira::tick(Cell& cell) {
    // primeiro absorve recursos do solo
    grabWater(cell);
    grabNutrients(cell);
    
    // depois envelhece
    age++;
    
    // perde 4 unidades de água e 4 de nutrientes
    water -= Settings::Roseira::perda_agua;
    nutrients -= Settings::Roseira::perda_nutrientes;
    
    // garantir que não fiquem negativos
    if (water < 0) water = 0;
    if (nutrients < 0) nutrients = 0;
}

bool Roseira::shouldDie() {
    // morre se água = 0 ou nutrients = 0 ou nutrients atingir 200
    // ou todas vizinhas têm plantas (verificado externamente)
    return water <= 0 || 
           nutrients <= 0 || 
           nutrients > Settings::Roseira::morre_nutrientes_maior;
}

void Roseira::grabWater(Cell& cell) {
    int soilWater = cell.getWater();
    
    // absorve até 5 unidades de água
    int absorbed = (soilWater >= Settings::Roseira::absorcao_agua) 
                   ? Settings::Roseira::absorcao_agua 
                   : soilWater;
    
    cell.setWater(soilWater - absorbed);
    water += absorbed;
}

void Roseira::grabNutrients(Cell& cell) {
    int soilNutrients = cell.getNutrients();
    
    // absorve até 8 unidades de nutrientes
    int absorbed = (soilNutrients >= Settings::Roseira::absorcao_nutrientes) 
                   ? Settings::Roseira::absorcao_nutrientes 
                   : soilNutrients;
    
    cell.setNutrients(soilNutrients - absorbed);
    nutrients += absorbed;
}

void Roseira::giveWater(Cell& cell) {
    // devolve metade da água ao solo
    int waterToGive = water / 2;
    int soilWater = cell.getWater();
    cell.setWater(soilWater + waterToGive);
}

void Roseira::giveNutrients(Cell& cell) {
    // devolve metade dos nutrientes ao solo
    int nutrientsToGive = nutrients / 2;
    int soilNutrients = cell.getNutrients();
    cell.setNutrients(soilNutrients + nutrientsToGive);
}

bool Roseira::shouldMultiply() {
    // multiplica se nutrientes > 100
    return nutrients > Settings::Roseira::multiplica_nutrientes_maior;
}

Plant* Roseira::createOffspring() {
    Roseira* newRoseira = new Roseira();
    newRoseira->water = this->water/2;
    newRoseira->nutrients = ROSEIRA_OFFSPRING_NUTRIENTS;

    return newRoseira;
}

void Roseira::onMultiply(Cell& cell) {
    water = water / 2;
    nutrients = 100;
    // NÃO devolve nada ao solo durante a multiplicação 
}