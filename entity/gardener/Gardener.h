#ifndef TRABALHOPOO_GARDENER_H
#define TRABALHOPOO_GARDENER_H

#include <vector>
// nao usar, cria loops infinitos de includes
//#include "../tools/tool.h"

class Tool;
class Cell;

class Gardener {
    private:
        int line, col;                // posição do jardineiro no jardim
        bool isOnGarden;              // indica se está dentro do jardim

        std::vector<Tool*> tools;     // inventário de ferramentas
        Tool* currentTool;            // ferramenta na mão

        // contadores para limites de ações por turno
        int turnMovements;            // movimentos realizados
        int turnPlants;               // plantações realizadas
        int turnHarvests;             // colheitas realizadas
        int turnEntrances;            // entradas/saídas realizadas

    public:
        Gardener();
        ~Gardener();

        // gestão de ferramentas
        void addTool(Tool* tool);
        void removeTool(int serialNum);
        void setCurrentTool(int serialNum);
        void setCurrentTool(Tool* tool);
        void tryPickupTool(Cell& cell);

        // gestão de turnos
        void resetTurnCounters();

        // movimentação
        void leaveGarden();
        bool enter(int line, int col);
        bool move(int deltaLine, int deltaCol);  // mover em direção específica
        
        // verificações de limite de ações
        bool canMove();
        bool canPlant();
        bool canHarvest();
        bool canEnterLeave();
        bool isInGarden();


        int getMaxMovements();
        int getMaxEntrances();
        int getMaxPlantations();
        int getMaxHarvests();

        void incrementMovements();
        void incrementEntrances();
        void incrementPlantations();
        void incrementHarvests();

        int getLine() const;
        int getCol() const;

        Tool* getCurrentTool();
        std::vector<Tool*>& getTools();





};


#endif //TRABALHOPOO_GARDENER_H