#ifndef TRABALHOPOO_VALIDATOR_H
#define TRABALHOPOO_VALIDATOR_H
#include <iostream>


class Validator {
    public:
        // validação de tipos básicos
        static bool isPositiveInteger(const std::string& str);
        static bool isValidLetter(char c);

        // validação de posições
        static bool isValidPosition(const std::string& pos);

        // validação de tipos de entidades
        static bool isValidPlantType(char c);
        static bool isValidToolType(char c);

        // validar contexto da pos
        static bool isValidGardenDimension(int dim);
        static bool isPositionInBounds(const std::string& pos, int maxLines, int maxCols);
};


#endif //TRABALHOPOO_VALIDATOR_H