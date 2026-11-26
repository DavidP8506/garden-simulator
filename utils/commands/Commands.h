#ifndef TRABALHOPOO_COMMANDS_H
#define TRABALHOPOO_COMMANDS_H
#include <iostream>
#include "../../core/garden/Garden.h"


class Commands {
    private:
        // funções de exibição
        static void displayPlant(Cell* cell, int lin, int col);
        static void displayCell(int linha, int coluna, bool showHeader = true);
        static void displayTool(Tool* tool);
        
        // funções auxiliares do comando avanca
        static void handlePlants(Garden* garden);
        static void handleAurora(Garden* garden);
        static void handleMultiplication(Garden* garden);
        static void handleTool(Garden* garden);

    public:
        static void parse(std::string& userInput);
        static void setGarden(Garden* garden);
        static void cleanup();  // libertar memória do garden
};


#endif //TRABALHOPOO_COMMANDS_H