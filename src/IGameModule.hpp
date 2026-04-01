/*
** EPITECH PROJECT, 2024
** Arcade
** File description:
** IGAMEMODULE
*/

#ifndef IGAMEMODULE
    #define IGAMEMODULE

    // #include "IDisplay.hpp"
    // #include "Share.hpp"
    #include "InfoGame.hpp"
    #include <string>
    #include <random>
    #include <iostream>
    #include <fstream>
    #include <chrono>
    #include <thread>
    #include <cstdlib>
    #include <ctime>

namespace Arc {
    class IGameModule {
        public :
            virtual ~IGameModule() = default;
            virtual Arc::InfoGame loop_game(bool run) = 0;
            virtual int handleKeyPress(Arc::Keys c) = 0;
            virtual const std :: string &getName() const = 0;
            virtual void setHighestScore(std::size_t best_score) = 0;
    };
};

#endif