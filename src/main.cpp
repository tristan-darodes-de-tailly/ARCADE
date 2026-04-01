/*
** EPITECH PROJECT, 2024
** Arcade
** File description:
** main
*/

#include <iostream>
#include <string>
#include "Arcade.hpp"
#include <filesystem>
#include <cstdlib>
#include <fstream>

int main(int ac, char **av)
{
    Arc::Arcade arcade;
    std::string arg = av[1];

    if (ac < 2) {
        std::cerr << "Error: no library path given\n";
        return 84;
    }
    try {
        arcade.run(arg);
    } catch (std::exception& err) {
        std::cerr << err.what() << '\n';
        return 84;
    }
    return 0;
}
