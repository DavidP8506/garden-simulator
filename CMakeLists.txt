cmake_minimum_required(VERSION 4.0)
project(TrabalhoPOO)

set(CMAKE_CXX_STANDARD 20)

add_executable(TrabalhoPOO main.cpp
        core/Simulator.cpp
        core/Simulator.h
        utils/commands/Commands.cpp
        utils/commands/Commands.h
        core/garden/Garden.cpp
        core/garden/Garden.h
        core/garden/Cell.cpp
        core/garden/Cell.h
        core/garden/GardenSnapshot.cpp
        core/garden/GardenSnapshot.h
        entity/gardener/Gardener.cpp
        entity/gardener/Gardener.h
        entity/plants/Plant.cpp
        entity/plants/Plant.h
        entity/plants/Cacto.cpp
        entity/plants/Cacto.h
        entity/plants/Roseira.cpp
        entity/plants/Roseira.h
        entity/plants/Ervadaninha.cpp
        entity/plants/Ervadaninha.h
        entity/plants/Aurora.cpp
        entity/plants/Aurora.h
        entity/tools/Tool.cpp
        entity/tools/Tool.h
        entity/tools/Regador.cpp
        entity/tools/Regador.h
        entity/tools/Adubo.cpp
        entity/tools/Adubo.h
        entity/tools/Tesoura.cpp
        entity/tools/Tesoura.h
        entity/tools/Pulverizador.cpp
        entity/tools/Pulverizador.h
        utils/commands/Validator.cpp
        utils/commands/Validator.h
        utils/auxiliary/Auxiliary.cpp
        utils/auxiliary/Auxiliary.h
)
