#include "Plant.h"
#include <iostream>


Plant::Plant(std::string inputBeauty)
    : beauty(inputBeauty),
      renderValue(' '),
      age(0),
      ticksWithoutNutrients(0),
      ticksExtraWater(0),
      water(0),      // valores padrão
      nutrients(0)   // vao ser overwritten pelas outras
{}

Plant::~Plant() {
    //logica planta
}

char Plant::getRenderValue() {
    return renderValue;
}

std::string Plant::getBeauty() {
    return beauty;
}

int Plant::getWater() {
    return water;
}

int Plant::getNutrients() {
    return nutrients;
}

int Plant::getAge() {
    return age;
}