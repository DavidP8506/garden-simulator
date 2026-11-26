#ifndef TRABALHOPOO_ERVADANINHA_H
#define TRABALHOPOO_ERVADANINHA_H
#include "Plant.h"

class ErvaDaninha : public Plant {
    protected:
        int ticksSinceSpread;

    public:
        ErvaDaninha();
        ~ErvaDaninha() override;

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
        bool canKillToMultiply() override { return true; }
        
        int getTicksSinceSpread();
        void resetTicksSinceSpread();

};


#endif //TRABALHOPOO_ERVADANINHA_H