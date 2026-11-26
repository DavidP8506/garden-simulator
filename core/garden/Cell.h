#ifndef TRABALHOPOO_CELL_H
#define TRABALHOPOO_CELL_H

// forward declarations para evitar includes circulares

class Tool;
class Plant;

class Cell {
    private:
        int water;
        int nutrients;

        Plant* plant;
        Tool* tool;

    public:
        Cell();
        ~Cell();

        int getWater();
        int getNutrients();
        Plant* getPlant();
        Tool* getTool();

        void setWater(int water);
        void setNutrients(int nutrients);
        void setPlant(Plant* plant);
        void setTool(Tool* tool);

};


#endif //TRABALHOPOO_CELL_H