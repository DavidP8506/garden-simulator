#ifndef TRABALHOPOO_GARDEN_H
#define TRABALHOPOO_GARDEN_H





class Tool;
class Plant;
class Gardener;
class Cell;

class Garden {

    private:
        Cell** cells;              // matriz dinâmica de células
        int numLines;              // número de linhas do jardim
        int numCols;               // número de colunas do jardim
        bool varIsCreated;         // indica se o jardim foi criado
        Gardener* gardener;        // ponteiro para o jardineiro

        // obtém coordenadas aleatórias no jardim
        void getRandomCell(int& x, int& y);

        // converte índice de linha para letra
        char lineLetter(int line);
        
        // converte índice de coluna para letra
        char columnLetter(int column);
        
        // obtém o caractere a ser exibido numa célula
        char getCellDisplay(int x, int y);

        // cria uma ferramenta aleatória
        Tool* createRandomTool();


    public:
        Garden();
        ~Garden();

        // cria o jardim com l linhas e c colunas
        void create(int l, int c);
        
        // renderiza o jardim no ecrã
        void render();

        // adiciona uma planta na posição (x, y)
        void addPlant(Plant* p, int x, int y);
        
        // adiciona uma ferramenta na posição (x, y)
        void addTool(Tool* f, int x, int y);

        // adiciona amt ferramentas aleatórias em posições aleatórias
        void addRandomTool(int amt);
        
        // verifica e processa ferramentas que esgotaram
        void handleToolCheck();

        // procura uma célula vazia vizinha da posição (x, y)
        bool findEmptyNeighbor(int x, int y, int& newX, int& newY);
        
        // verifica se todas as células vizinhas estão ocupadas
        bool areAllNeighborsOccupied(int x, int y);
        
        // processa multiplicação de uma planta numa posição
        void processPlantMultiplication(int x, int y);

        bool isCreated();
        bool isPosValid(int x, int y);

        int getLines();
        int getCols();

        Cell& getCell(int x, int y);
        Gardener* getGardener();

        


};


#endif //TRABALHOPOO_GARDEN_H