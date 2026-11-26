#ifndef TRABALHOPOO_PLANT_H
#define TRABALHOPOO_PLANT_H
#include <iostream>

// forward declaration para evitar includes circulares
class Cell;

class Plant {

    protected:
        // recursos internos da planta
        int water;                    // água acumulada
        int nutrients;                // nutrientes acumulados
        int age;                      // idade em instantes

        // contadores para condições de morte
        int ticksWithoutWater;        // instantes sem água
        int ticksExtraWater;          // instantes com excesso de água
        int ticksWithoutNutrients;    // instantes sem nutrientes

        // visualização
        char renderValue;             // caractere de renderização
        std::string beauty;           // beleza: "bonito", "feio" ou "neutro"


    public:
        Plant(std::string beauty);
        virtual ~Plant();

        // getters básicos
        char getRenderValue();
        std::string getBeauty();
        virtual std::string getType() = 0;  // retorna o nome do tipo da planta

        // métodos virtuais puros (implementados pelas subclasses)
        virtual void tick(Cell& cell) = 0;   // avança um instante (absorção, envelhecimento, perdas)
        virtual bool shouldDie() = 0;        // verifica se deve morrer

        // absorção de recursos do solo
        virtual void grabWater(Cell& cell) = 0;
        virtual void grabNutrients(Cell& cell) = 0;

        // devolução de recursos ao solo (ao morrer)
        virtual void giveWater(Cell& cell) = 0;
        virtual void giveNutrients(Cell& cell) = 0;

        // multiplicação
        virtual bool shouldMultiply() = 0;                    // verifica se deve multiplicar
        virtual Plant* createOffspring() = 0;                 // cria nova planta
        virtual void onMultiply(Cell& cell) = 0;              // devolve recursos ao multiplicar
        virtual bool canKillToMultiply() { return false; }    // pode matar planta para multiplicar?

        // getters de recursos
        int getWater();
        int getNutrients();
        int getAge();
};


#endif //TRABALHOPOO_PLANT_H