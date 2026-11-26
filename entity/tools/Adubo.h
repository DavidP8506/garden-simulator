#ifndef TRABALHOPOO_ADUBO_H
#define TRABALHOPOO_ADUBO_H
#include "Tool.h"

class Adubo : public Tool {
private:
    int capacity;

public:
    Adubo();
    ~Adubo() override;

    void use(Cell& cell) override;
    bool isEmpty() override;

    std::string getInfo() override;
    std::string getName() override;
};


#endif //TRABALHOPOO_ADUBO_H