#ifndef TRABALHOPOO_AUXILARY_H
#define TRABALHOPOO_AUXILARY_H

class Cell;
class Garden;
class Tool;

class Auxiliary {
    public:
        static void displayPlant(Cell* cell, int lin, int col);
        static void displayTool(Tool* tool);
        static void displayCell(Garden* garden, int lin, int col, bool showHeader);

        static int getRandomInt(int low, int high);
};

#endif //TRABALHOPOO_AUXILARY_H