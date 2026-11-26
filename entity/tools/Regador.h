#ifndef TRABALHOPOO_REGADOR_H
#define TRABALHOPOO_REGADOR_H
#include "Tool.h"

class Regador : public Tool {
private:
    int capacity;

public:
    Regador();
    ~Regador() override;

    void use(Cell& cell) override;
    bool isEmpty() override;
    std::string getInfo() override;
    std::string getName() override;

};


#endif //TRABALHOPOO_REGADOR_H