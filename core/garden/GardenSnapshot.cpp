#include "GardenSnapshot.h"
#include "Garden.h"
#include "Cell.h"
#include "../../entity/gardener/Gardener.h"
#include "../../entity/plants/Plant.h"
#include "../../entity/plants/Cacto.h"
#include "../../entity/plants/Roseira.h"
#include "../../entity/plants/Ervadaninha.h"
#include "../../entity/plants/Aurora.h"
#include "../../entity/tools/Tool.h"
#include "../../entity/tools/Regador.h"
#include "../../entity/tools/Adubo.h"
#include "../../entity/tools/Tesoura.h"
#include "../../entity/tools/Pulverizador.h"
#include <iostream>

// inicializar mapa estático
std::map<std::string, GardenSnapshot*> GardenSnapshot::snapshots;

GardenSnapshot::GardenSnapshot(Garden* garden) {
    if (garden == nullptr || !garden->isCreated()) {
        numLines = 0;
        numCols = 0;
        cellWater = nullptr;
        cellNutrients = nullptr;
        plants = nullptr;
        tools = nullptr;
        return;
    }
    
    numLines = garden->getLines();
    numCols = garden->getCols();
    
    // alocar memória para células
    cellWater = new int*[numLines];
    cellNutrients = new int*[numLines];
    plants = new PlantData*[numLines];
    tools = new ToolData*[numLines];
    
    for (int l = 0; l < numLines; l++) {
        cellWater[l] = new int[numCols];
        cellNutrients[l] = new int[numCols];
        plants[l] = new PlantData[numCols];
        tools[l] = new ToolData[numCols];
        
        for (int c = 0; c < numCols; c++) {
            Cell& cell = garden->getCell(l, c);
            
            // copiar dados da célula
            cellWater[l][c] = cell.getWater();
            cellNutrients[l][c] = cell.getNutrients();
            
            // copiar dados da planta
            Plant* plant = cell.getPlant();
            if (plant != nullptr) {
                std::string type = plant->getType();
                if (type == "Cacto") plants[l][c].type = 'c';
                else if (type == "Roseira") plants[l][c].type = 'r';
                else if (type == "Erva Daninha") plants[l][c].type = 'e';
                else plants[l][c].type = 'x';  // Aurora
                
                plants[l][c].water = plant->getWater();
                plants[l][c].nutrients = plant->getNutrients();
                plants[l][c].age = plant->getAge();
                // nota: não conseguimos aceder a ticksWithoutWater, etc. pois são protected
                // para simplificar, vamos ignorar esses detalhes internos
                plants[l][c].ticksWithoutWater = 0;
                plants[l][c].ticksExtraWater = 0;
                plants[l][c].ticksWithoutNutrients = 0;
                plants[l][c].ticksSinceSpread = 0;
            } else {
                plants[l][c].type = '\0';
            }
            
            // copiar dados da ferramenta
            Tool* tool = cell.getTool();
            if (tool != nullptr) {
                char render = tool->getRenderValue();
                tools[l][c].type = render;
                tools[l][c].serialNum = tool->getSerialNum();
                tools[l][c].uses = 0;  // simplificado
            } else {
                tools[l][c].type = '\0';
            }
        }
    }
    
    // copiar dados do jardineiro
    Gardener* gardener = garden->getGardener();
    if (gardener != nullptr) {
        gardenerData.isInGarden = gardener->isInGarden();
        gardenerData.line = gardener->getLine();
        gardenerData.col = gardener->getCol();
        
        Tool* currentTool = gardener->getCurrentTool();
        gardenerData.currentToolSerial = (currentTool != nullptr) ? currentTool->getSerialNum() : -1;
        
        // copiar ferramentas do inventário
        std::vector<Tool*>& toolsVec = gardener->getTools();
        gardenerData.toolCount = toolsVec.size();
        gardenerData.toolsInventory = new ToolData[gardenerData.toolCount];
        
        for (int i = 0; i < gardenerData.toolCount; i++) {
            gardenerData.toolsInventory[i].type = toolsVec[i]->getRenderValue();
            gardenerData.toolsInventory[i].serialNum = toolsVec[i]->getSerialNum();
            gardenerData.toolsInventory[i].uses = 0;  // simplificado
        }
        
        gardenerData.harvestCount = 0;
        gardenerData.plantCount = 0;
        gardenerData.moveCount = 0;
        gardenerData.enterLeaveCount = 0;
    } else {
        gardenerData.isInGarden = false;
        gardenerData.toolCount = 0;
        gardenerData.toolsInventory = nullptr;
    }
}

GardenSnapshot::~GardenSnapshot() {
    if (cellWater != nullptr) {
        for (int l = 0; l < numLines; l++) {
            delete[] cellWater[l];
            delete[] cellNutrients[l];
            delete[] plants[l];
            delete[] tools[l];
        }
        delete[] cellWater;
        delete[] cellNutrients;
        delete[] plants;
        delete[] tools;
    }
    
    if (gardenerData.toolsInventory != nullptr) {
        delete[] gardenerData.toolsInventory;
    }
}

bool GardenSnapshot::create(const std::string& name, Garden* garden) {
    if (garden == nullptr || !garden->isCreated()) {
        std::cout << "ERRO: Jardim não foi criado.\n";
        return false;
    }
    
    // se já existe, apagar o antigo
    if (exists(name)) {
        remove(name);
    }
    
    GardenSnapshot* snapshot = new GardenSnapshot(garden);
    snapshots[name] = snapshot;
    
    return true;
}

bool GardenSnapshot::restore(const std::string& name, Garden* garden) {
    if (!exists(name)) {
        std::cout << "ERRO: Não existe snapshot com o nome '" << name << "'.\n";
        return false;
    }
    
    if (garden == nullptr || !garden->isCreated()) {
        std::cout << "ERRO: Jardim não foi criado.\n";
        return false;
    }
    
    GardenSnapshot* snapshot = snapshots[name];
    
    // verificar se dimensões são compatíveis
    if (snapshot->numLines != garden->getLines() || snapshot->numCols != garden->getCols()) {
        std::cout << "ERRO: Dimensões do snapshot não correspondem ao jardim atual.\n";
        return false;
    }
    
    // restaurar células
    for (int l = 0; l < snapshot->numLines; l++) {
        for (int c = 0; c < snapshot->numCols; c++) {
            Cell& cell = garden->getCell(l, c);
            
            // limpar célula
            if (cell.getPlant() != nullptr) {
                delete cell.getPlant();
                cell.setPlant(nullptr);
            }
            if (cell.getTool() != nullptr) {
                delete cell.getTool();
                cell.setTool(nullptr);
            }
            
            // restaurar água e nutrientes
            cell.setWater(snapshot->cellWater[l][c]);
            cell.setNutrients(snapshot->cellNutrients[l][c]);
            
            // restaurar planta
            if (snapshot->plants[l][c].type != '\0') {
                Plant* plant = nullptr;
                switch(snapshot->plants[l][c].type) {
                    case 'c': plant = new Cacto(); break;
                    case 'r': plant = new Roseira(); break;
                    case 'e': plant = new ErvaDaninha(); break;
                    case 'x': plant = new Aurora(); break;
                }
                if (plant != nullptr) {
                    cell.setPlant(plant);

                }
            }
            
            // restaurar ferramenta
            if (snapshot->tools[l][c].type != '\0') {
                Tool* tool = nullptr;
                switch(snapshot->tools[l][c].type) {
                    case 'g': tool = new Regador(); break;
                    case 'a': tool = new Adubo(); break;
                    case 't': tool = new Tesoura(); break;
                    case 'z': tool = new Pulverizador(); break;
                }
                if (tool != nullptr) {
                    cell.setTool(tool);
                }
            }
        }
    }
    

    remove(name);
    
    return true;
}

bool GardenSnapshot::remove(const std::string& name) {
    // auto para nao estar a escrever um type gigante
    auto it = snapshots.find(name);
    if (it != snapshots.end()) {
        delete it->second;
        snapshots.erase(it);
        return true;
    }
    return false;
}

bool GardenSnapshot::exists(const std::string& name) {
    return snapshots.find(name) != snapshots.end();
}

void GardenSnapshot::cleanup() {
    for (auto& pair : snapshots) {
        delete pair.second;
    }
    snapshots.clear();
}
