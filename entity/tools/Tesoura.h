#ifndef TRABALHOPOO_TESOURA_H
#define TRABALHOPOO_TESOURA_H

#include "Tool.h"

// forward declaration
class Plant;

class Tesoura : public Tool {
public:
    Tesoura();
    ~Tesoura() override;

    void use(Cell& cell) override;
    bool isEmpty() override; // nunca vai estar, é infinita

    std::string getInfo() override;
    std::string getName() override;
};


#endif //TRABALHOPOO_TESOURA_H