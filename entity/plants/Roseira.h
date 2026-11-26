#ifndef TRABALHOPOO_ROSEIRA_H
#define TRABALHOPOO_ROSEIRA_H
#include "Plant.h"

class Roseira : public Plant {
    public:
        Roseira();
        ~Roseira() override;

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


#endif //TRABALHOPOO_ROSEIRA_H