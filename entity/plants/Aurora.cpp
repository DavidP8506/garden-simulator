#include "aurora.h"
#include "../../core/garden/garden.h"
#include "../../core/garden/cell.h"

// constantes para valores iniciais da Aurora
constexpr int INITIAL_WATER = 20;         // água inicial
constexpr int INITIAL_NUTRIENTS = 25;     // nutrientes iniciais
constexpr int WATER_LOSS = 3;             // perda de água por instante
constexpr int NUTRIENT_LOSS = 2;          // perda de nutrientes por instante
constexpr int WATER_ABSORPTION = 4;       // água absorvida do solo
constexpr int NUTRIENT_ABSORPTION = 5;    // nutrientes absorvidos do solo


Aurora::Aurora() : Plant("bonita") {
    renderValue = 'x';

    // valores iniciais da Aurora
    water = INITIAL_WATER;
    nutrients = INITIAL_NUTRIENTS;
    
    // atributos específicos da Aurora
    auraRadius = AURA_RAIO;        // raio de 1 (3x3 ao redor)
    growthMultiplier = 2.0f;       // plantas ao redor crescem 2x mais rápido
    multiplicationChance = 0.3f;   // 30% chance de multiplicação para vizinhos
    auraTickCounter = 0;           // inicializar contador
}

Aurora::~Aurora() {
    // destrutor vazio, limpeza feita pela classe base
}

std::string Aurora::getType() {
    return "Aurora (Planta Exótica)";
}

void Aurora::tick(Cell& cell) {
    // primeiro absorve recursos do solo
    grabWater(cell);
    grabNutrients(cell);
    
    // depois envelhece
    age++;
    auraTickCounter++;
    
    // aurora perde água e nutrientes por instante
    water -= WATER_LOSS;
    nutrients -= NUTRIENT_LOSS;
    
    if (water < 0) water = 0;
    if (nutrients < 0) nutrients = 0;
}

bool Aurora::shouldDie() {
    // morre se água ou nutrientes chegarem a 0
    return water <= 0 || nutrients <= 0;
}

void Aurora::grabWater(Cell& cell) {
    int soilWater = cell.getWater();
    
    // absorve 4 unidades de água
    int absorbed = (soilWater >= WATER_ABSORPTION) ? WATER_ABSORPTION : soilWater;
    
    cell.setWater(soilWater - absorbed);
    water += absorbed;
}

void Aurora::grabNutrients(Cell& cell) {
    int soilNutrients = cell.getNutrients();
    
    // absorve 5 unidades de nutrientes
    int absorbed = (soilNutrients >= NUTRIENT_ABSORPTION) ? NUTRIENT_ABSORPTION : soilNutrients;
    
    cell.setNutrients(soilNutrients - absorbed);
    nutrients += absorbed;
}

void Aurora::giveWater(Cell& cell) {
    // devolve metade da água ao solo
    int waterToGive = water / 2;
    int soilWater = cell.getWater();
    cell.setWater(soilWater + waterToGive);
}

void Aurora::giveNutrients(Cell& cell) {
    // devolve todos os nutrientes ao solo
    int soilNutrients = cell.getNutrients();
    cell.setNutrients(soilNutrients + nutrients);
}

void Aurora::applyAuraEffect(Garden& garden, int centerX, int centerY) {
    // aplicar efeito de aura às plantas vizinhas num raio de 1 (3x3)
    for (int dx = -auraRadius; dx <= auraRadius; dx++) {
        for (int dy = -auraRadius; dy <= auraRadius; dy++) {
            // pular a própria Aurora
            if (dx == 0 && dy == 0) continue;
            
            int nx = centerX + dx;
            int ny = centerY + dy;
            
            // verificar se posição é válida
            if (!garden.isPosValid(nx, ny)) continue;
            
            Cell& cell = garden.getCell(nx, ny);
            Plant* plant = cell.getPlant();
            
            // verificar se há planta (e não é outra Aurora)
            if (plant != nullptr && plant->getType() != "Aurora (Planta Exótica)") {
                // efeito: crescimento 2x mais rápido (tick extra)
                plant->tick(cell);
                std::cout << "Aurora aplicou efeito de aura em " 
                          << (char)('A' + nx) << (char)('A' + ny) << "\n";
            }
        }
    }
    
    // reset contador após aplicar efeito
    auraTickCounter = 0;
}

float Aurora::getGrowthMultiplier() const {
    return growthMultiplier;
}

float Aurora::getMultiplicationChance() const {
    return multiplicationChance;
}

int Aurora::getAuraRadius() const {
    return auraRadius;
}