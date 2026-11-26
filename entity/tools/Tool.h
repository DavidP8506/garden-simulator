#ifndef TRABALHOPOO_TOOL_H
#define TRABALHOPOO_TOOL_H
#include <iostream>
// forward declaration para evitar includes circulares
class Cell;

class Tool {
    protected:
        int serialNum;                    // número de série único
        static int nextSerialNum;         // contador global para números de série
        char renderValue;                 // caractere de renderização
        std::string toolName;             // nome da ferramenta

    public:
        Tool();
        virtual ~Tool();

        // métodos virtuais puros
        virtual void use(Cell& cell) = 0;       // comportamento ao usar
        virtual bool isEmpty() = 0;             // verificar se está gasta
        virtual std::string getInfo() = 0;      // info para comando lferr
        virtual std::string getName() = 0;      // retorna o nome da ferramenta

        // getters
        int getSerialNum();
        char getRenderValue();
};


#endif //TRABALHOPOO_TOOL_H