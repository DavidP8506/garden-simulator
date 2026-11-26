#ifndef TRABALHOPOO_PULVERIZADOR_H
#define TRABALHOPOO_PULVERIZADOR_H
#include "Tool.h"

// Forward declaration para evitar includes circulares
class Garden;

class Pulverizador : public Tool {
    private:
        // pulverizador: recupera água e nutrientes das células num raio de 2x2
        int waterRegen;         // agua recuperada das células
        int nutrientRegen;      // nutrientes recuperados das células
        int maxUses;            // número máximo de usos
        int usesLeft;           // usos restantes da ferramenta
        
        static const int RAIO = 2; // raio do pulv

    public:
        Pulverizador();
        ~Pulverizador() override;

        void use(Cell& cell) override;
        void use(Cell& cell, Garden* garden, int x, int y);  // overload para pulverizar área
        bool isEmpty() override;

        std::string getInfo() override;
        std::string getName() override;


        

        int getWaterRegen() const;
        int getNutrientRegen() const;
        int getUsesLeft() const;
};

#endif //TRABALHOPOO_PULVERIZADOR_H