#ifndef TRABALHOPOO_AURORA_H
#define TRABALHOPOO_AURORA_H
#include "Plant.h"

// forward declaration para evitar includes circulares
class Garden;

class Aurora : public Plant {
    private:
        // efeito: faz plantas ao redor crescerem 2x mais rápido e terem chance de multiplicação
        
        int auraRadius;              // raio de efeito da aura (1 célula)
        float growthMultiplier;      // multiplicador de crescimento (2.0x)
        float multiplicationChance;  // chance de multiplicação para plantas vizinhas
        int auraTickCounter;         // contador para aplicar efeito da aura
        
        static const int AURA_RAIO = 1;           // raio de 1 célula (3x3 ao redor)
        static const int AURA_TICK_INTERVAL = 5;  // aplicar efeito a cada 5 ticks

    public:
        Aurora();
        ~Aurora() override;

        std::string getType() override;

        void tick(Cell& cell) override;
        bool shouldDie() override;

        void grabWater(Cell& cell) override;
        void grabNutrients(Cell& cell) override;

        void giveWater(Cell& cell) override;
        void giveNutrients(Cell& cell) override;

        // multiplicação (Aurora não multiplica)
        bool shouldMultiply() override { return false; }
        Plant* createOffspring() override { return nullptr; }
        void onMultiply(Cell& cell) override { }
        
        // aplicar aura de crescimento às plantas vizinhas
        void applyAuraEffect(Garden& garden, int centerX, int centerY);
        

        float getGrowthMultiplier() const;
        float getMultiplicationChance() const;
        int getAuraRadius() const;

};


#endif //TRABALHOPOO_AURORA_H