#include "Validator.h"
#include <cctype>

bool Validator::isPositiveInteger(const std::string& str) {
    if (str.empty()) return false;
    for (char c : str) {
        if (!std::isdigit(c)) return false;
    }
    return true;
}

bool Validator::isValidLetter(char c) {
    return (c >= 'a' && c <= 'z');
}

bool Validator::isValidPosition(const std::string& pos) {
    if (pos.length() != 2) return false;
    return isValidLetter(pos[0]) && isValidLetter(pos[1]);
}

bool Validator::isValidPlantType(char c) {
    return (c == 'c' || c == 'r' || c == 'e' || c == 'x');
}

bool Validator::isValidToolType(char c) {
    return (c == 'g' || c == 'a' || c == 't' || c == 'z');
}

// Validações extras úteis para o futuro
bool Validator::isValidGardenDimension(int dim) {
    return (dim >= 1 && dim <= 26);
}

bool Validator::isPositionInBounds(const std::string& pos, int maxLines, int maxCols) {
    if (!isValidPosition(pos)) return false;

    int line = pos[0] - 'a';
    int col = pos[1] - 'a';

    return (line >= 0 && line < maxLines && col >= 0 && col < maxCols);
}