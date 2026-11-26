#include <iostream>
#include <cstdlib>
#include <ctime>

#include "Simulator.h"
#include "../utils/commands/Commands.h"

bool Simulator::statusExec = false;

Simulator::Simulator() {
    statusExec = true;
}

Simulator::~Simulator() {
    std::cout << "exiting.." << std::endl;
    // libertar memória do garden criado em commands
    Commands::cleanup();
}

void Simulator::exit() {
    statusExec = false;
}


void Simulator::init() {
    // inicializar seed do random para aleatoriedade
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    
    std::string userInput;
    std::string username;

    while (username.empty()) {
        std::cout << "Insira o seu nome: ";
        std::getline(std::cin, username);
        if (username.empty()) {
            std::cout << "O nome nao pode estar vazio!" << std::endl;
        }

    }


    std::cout << ">>> Simulador de Jardim <<<" << std::endl;
    std::cout << "Escreva 'help' para obter ajuda com os comandos." << std::endl;

    while (statusExec) {
        std::cout << username << "@Simulador de Jardim > ";
        std::getline(std::cin, userInput);

        // parse da input do user com validaçao
        Commands::parse(userInput);
    }
}

