#ifndef TRABALHOPOO_GARDENSNAPSHOT_H
#define TRABALHOPOO_GARDENSNAPSHOT_H

#include <map>
#include <string>

class Garden;

// classe responsável por criar e gerir snapshots do jardim
class GardenSnapshot {
    private:
        static std::map<std::string, GardenSnapshot*> snapshots;
        
        // dados do snapshot
        int numLines;
        int numCols;
        
        // dados das células (água e nutrientes)
        int** cellWater;
        int** cellNutrients;
        
        // dados das plantas (tipo, água, nutrientes, idade, etc.)
        struct PlantData {
            char type;          // 'c', 'r', 'e', 'x', ou '\0' se não há planta
            int water;
            int nutrients;
            int age;
            int ticksWithoutWater;
            int ticksExtraWater;
            int ticksWithoutNutrients;
            int ticksSinceSpread;  // apenas para erva daninha
        };
        PlantData** plants;
        
        // dados das ferramentas
        struct ToolData {
            char type;          // 'g', 'a', 't', 'z', ou '\0' se não há ferramenta
            int serialNum;
            int uses;           // usos restantes (água no regador, adubo no pacote, etc.)
        };
        ToolData** tools;
        
        // dados do jardineiro
        struct GardenerData {
            bool isInGarden;
            int line;
            int col;
            int currentToolSerial;  // -1 se não tem ferramenta na mão
            int harvestCount;
            int plantCount;
            int moveCount;
            int enterLeaveCount;
            
            // ferramentas no inventário
            int toolCount;
            ToolData* toolsInventory;
        };
        GardenerData gardenerData;
        
        // construtor privado (usa-se create)
        GardenSnapshot(Garden* garden);
        
    public:
        ~GardenSnapshot();
        
        // cria e guarda snapshot do jardim
        static bool create(const std::string& name, Garden* garden);
        
        // restaura snapshot para o jardim
        static bool restore(const std::string& name, Garden* garden);
        
        // apaga snapshot
        static bool remove(const std::string& name);
        
        // verifica se snapshot existe
        static bool exists(const std::string& name);
        
        // liberta todos os snapshots
        static void cleanup();
};

#endif //TRABALHOPOO_GARDENSNAPSHOT_H
