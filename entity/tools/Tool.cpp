#include "Tool.h"
#include <iostream>

int Tool::nextSerialNum = 1;

Tool::Tool() {
    serialNum = nextSerialNum++;
    renderValue = ' ';
    toolName = "";
}

Tool::~Tool() {
    // logica para remover tool dps
}

int Tool::getSerialNum() {
    return serialNum;
}

char Tool::getRenderValue() {
    return renderValue;
}

