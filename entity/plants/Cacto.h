#ifndef TRABALHOPOO_CACTO_H
#define TRABALHOPOO_CACTO_H
#include "Plant.h"

class Cacto : public Plant {
    // cacto herda ticksExtraWater e ticksWithoutNutrients de Plant
    
    public:
        Cacto();
        ~Cacto() override;

        std::string getType() override;

        void tick(Cell& cell) override;
        bool shouldDie() override;

        void grabWater(Cell& cell) override;
        void grabNutrients(Cell& cell) override;

        void giveWater(Cell& cell) override;
        void giveNutrients(Cell& cell) override;

        // multiplicação
        bool shouldMultiply() override;
        Plant* createOffspring() override;
        void onMultiply(Cell& cell) override;
};


#endif //TRABALHOPOO_CACTO_H