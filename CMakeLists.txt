cmake_minimum_required(VERSION 3.25)
project(fenworld_cpp)

set(CMAKE_CXX_STANDARD 20)

add_executable(fenworld_cpp rngutil.h main.cpp organism/Organism.cpp organism/Organism.h World.cpp World.h XYCoords.cpp XYCoords.h organism/Animal.cpp organism/Animal.h
        LogLevel.cpp
        LogLevel.h
        organism/animal_impl/Sheep.h
        organism/Plant.cpp
        organism/Plant.h
        organism/plant_impl/Grass.h
        organism/animal_impl/Fox.cpp
        organism/animal_impl/Fox.h
        organism/animal_impl/Turtle.cpp
        organism/animal_impl/Turtle.h
        organism/animal_impl/Antelope.cpp
        organism/animal_impl/Antelope.h
        organism/plant_impl/Dandelion.h
        organism/plant_impl/Guarana.h
        organism/plant_impl/Nightshade.h
        organism/plant_impl/Hogweed.h
        WorldAction.h
        organism/animal_impl/Human.cpp
        organism/animal_impl/Human.h
        AbstractLogger.h
        render/RenderLogger.cpp
        render/RenderLogger.h
        render/WorldRenderer.cpp
        render/WorldRenderer.h
        organism/OrganismFactory.cpp
        organism/OrganismFactory.h
        render/author.h
)
target_link_libraries(fenworld_cpp ncurses)
