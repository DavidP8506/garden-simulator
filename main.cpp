#include <iostream>
#include <windows.h> // para fazer com que o CMD suporte chars UTF8 tipo ç
#include "core/Simulator.h"

int main() {
    // criar instância do simulador
    Simulator base;
    
    // configurar output do CMD para UTF8, assim não há erros com usar ç, á, etc..
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    
    // iniciar o simulador
    base.init();
}