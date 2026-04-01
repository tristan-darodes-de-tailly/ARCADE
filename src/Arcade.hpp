/*
** EPITECH PROJECT, 2024
** arcade
** File description:
** arcade
*/

#ifndef ARCADE
    #define ARCADE

    #include "IDisplay.hpp"
    #include "IGameModule.hpp"
    #include "Loader.hpp"
    #include "Share.hpp"
    #include "Menu.hpp"

    #include <memory>
    #include <string>
    #include <vector>
    #include <iostream>
    #include <string.h>
    #include <filesystem>
    #include <fstream>

namespace Arc {
    class Arcade {
        public:
            Arcade();
            ~Arcade();
            void run(std::string &pathLib);
            void load_menu();
            void load_graphical(const std::string &path);
            void load_games(const std::string &path);
            std::vector<std::string> _gamesList = {"lib/arcade_snake.so", "lib/arcade_nibbler.so"};
            std::vector<std::string> _graphicalsList = {"lib/arcade_ncurses.so", "lib/arcade_sdl2.so", "lib/arcade_sfml.so"};
            void init();
            bool _run;
            std::unique_ptr<IDisplayModule> _graphical = nullptr;
            std::unique_ptr<IGameModule> _game = nullptr;
            std::unique_ptr<DLLoader<IDisplayModule>> _graphicalLibrary = nullptr;
            std::unique_ptr<DLLoader<IGameModule>> _gameLibrary = nullptr;
            size_t _nbLibGraph;
            size_t _nbLibGame;
        private:
            int countLibs(const std::string& symbol);
            int chose_lib(int indlib, int nblib);
            std::vector<std::string> getLibNames(const std::string& symbol);
            void getLibs(std::vector<std::string> &_gamesList, std::vector<std::string> &_graphicalsList);

    };
}

#endif