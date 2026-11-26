#include "Ervadaninha.h"
#include "../../utils/Settings.h"
#include "../../core/garden/Cell.h"

ErvaDaninha::ErvaDaninha() : Plant("feio") {
    renderValue = 'e';

    // valores iniciais específicos do enunciado:
    // "inicialmente tem 5 nutrientes acumulados dentro de si e 5 de água"
    water = Settings::ErvaDaninha::inicial_agua;        // 5
    nutrients = Settings::ErvaDaninha::inicial_nutrientes;  // 5

    ticksSinceSpread = 0;
}

ErvaDaninha::~ErvaDaninha() {
    // destrutor vazio, limpeza feita pela classe base
}

std::string ErvaDaninha::getType() {
    return "Erva Daninha";
}

void ErvaDaninha::tick(Cell& cell) {
    // primeiro absorve recursos do solo
    grabWater(cell);
    grabNutrients(cell);
    
    // depois envelhece
    age++;
    ticksSinceSpread++;
    // ervas não perdem recursos internos
}

bool ErvaDaninha::shouldDie() {
    // morre passados 60 instantes
    return age >= Settings::ErvaDaninha::morre_instantes;
}

void ErvaDaninha::grabWater(Cell& cell) {
    int soilWater = cell.getWater();
    
    // absorve 1 unidade de água
    int absorbed = (soilWater >= Settings::ErvaDaninha::absorcao_agua) 
                   ? Settings::ErvaDaninha::absorcao_agua 
                   : soilWater;
    
    cell.setWater(soilWater - absorbed);
    water += absorbed;
}

void ErvaDaninha::grabNutrients(Cell& cell) {
    int soilNutrients = cell.getNutrients();
    
    // absorve 1 unidade de nutrientes
    int absorbed = (soilNutrients >= Settings::ErvaDaninha::absorcao_nutrientes) 
                   ? Settings::ErvaDaninha::absorcao_nutrientes 
                   : soilNutrients;
    
    cell.setNutrients(soilNutrients - absorbed);
    nutrients += absorbed;
}

void ErvaDaninha::giveWater(Cell& cell) {
    // erva daninha não devolve água ao morrer
}

void ErvaDaninha::giveNutrients(Cell& cell) {
    // erva daninha não devolve nutrientes ao morrer
}

int ErvaDaninha::getTicksSinceSpread() {
    return ticksSinceSpread;
}

void ErvaDaninha::resetTicksSinceSpread() {
    ticksSinceSpread = 0;
}

bool ErvaDaninha::shouldMultiply() {
    // multiplica se nutrientes > 30 e passaram 5 instantes
    return nutrients > Settings::ErvaDaninha::multiplica_nutrientes_maior && 
           ticksSinceSpread >= Settings::ErvaDaninha::multiplica_instantes;
}

Plant* ErvaDaninha::createOffspring() {
    return new ErvaDaninha();
}

void ErvaDaninha::onMultiply(Cell& cell) {
    // erva daninha não perde recursos ao multiplicar
    resetTicksSinceSpread();
}