cmake_minimum_required(VERSION 3.19.2)
project(pokemony)

set(CMAKE_CXX_STANDARD 17)

add_executable(pokemony main.cpp Creature.h Ability.h Title.h Load-save.h)
