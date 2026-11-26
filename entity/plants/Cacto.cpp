#include "Cacto.h"
#include "../../utils/Settings.h"
#include "../../core/garden/Cell.h"

constexpr int CACTO_INIT_WATER = 50;
constexpr int CACTO_INIT_NUTRIENTS = 30;

Cacto::Cacto() : Plant("neutro") {
    renderValue = 'c';

    // cacto começa com valores moderados
    water = CACTO_INIT_WATER;
    nutrients = CACTO_INIT_NUTRIENTS;
}

Cacto::~Cacto() {
    // destrutor vazio, limpeza feita pela classe base
}

std::string Cacto::getType() {
    return "Cacto";
}

void Cacto::tick(Cell& cell) {
    // primeiro absorve recursos do solo
    grabWater(cell);
    grabNutrients(cell);
    
    // depois envelhece
    age++;
    // cactos não perdem recursos internos
}

bool Cacto::shouldDie() {
    // morre se água do solo > 100 durante 3 instantes seguidos
    // ou se nutrientes do solo = 0 durante 3+ instantes
    // nota: verificação de condições do solo é feita em grabWater e grabNutrients
    return ticksExtraWater >= Settings::Cacto::morre_agua_solo_instantes ||
           ticksWithoutNutrients > Settings::Cacto::morre_nutrientes_solo_instantes;
}

void Cacto::grabWater(Cell& cell) {
    int soilWater = cell.getWater();
    
    // absorve 25% da água do solo
    int absorbed = (soilWater * Settings::Cacto::absorcao_agua_percentagem) / 100;
    cell.setWater(soilWater - absorbed);
    water += absorbed;
    
    // atualizar contadores para condições de morte
    if (soilWater > Settings::Cacto::morre_agua_solo_maior) {
        ticksExtraWater++;
    } else {
        ticksExtraWater = 0; // reset se condição não for cumprida
    }
}

void Cacto::grabNutrients(Cell& cell) {
    int soilNutrients = cell.getNutrients();
    
    // absorve até 5 unidades de nutrientes
    int absorbed = (soilNutrients >= Settings::Cacto::absorcao_nutrientes) 
                   ? Settings::Cacto::absorcao_nutrientes 
                   : soilNutrients;
    
    cell.setNutrients(soilNutrients - absorbed);
    nutrients += absorbed;
    
    // atualizar contadores para condições de morte
    if (soilNutrients < Settings::Cacto::morre_nutrientes_solo_menor) {
        ticksWithoutNutrients++;
    } else {
        ticksWithoutNutrients = 0; // reset se condição não for cumprida
    }
}

void Cacto::giveWater(Cell& cell) {
    // cacto não devolve água ao morrer
}

void Cacto::giveNutrients(Cell& cell) {
    // devolve todos os nutrientes acumulados ao solo
    int soilNutrients = cell.getNutrients();
    cell.setNutrients(soilNutrients + nutrients);
}

bool Cacto::shouldMultiply() {
    // multiplica se nutrientes > 100 E água > 50
    return nutrients > Settings::Cacto::multiplica_nutrientes_maior && 
           water > Settings::Cacto::multiplica_agua_maior;
}

Plant* Cacto::createOffspring() {
    Cacto* newCacto = new Cacto();
    // dar ao novo cacto metade dos recursos do cacto original
    newCacto->water = this->water / 2;
    newCacto->nutrients = this->nutrients / 2;
    return newCacto;
}

void Cacto::onMultiply(Cell& cell) {
    // cacto original também fica com metade dos recursos
    water = water / 2;
    nutrients = nutrients / 2;
    // NÃO devolve nada ao solo durante a multiplicação
}