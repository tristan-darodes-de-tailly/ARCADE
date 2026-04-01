/*
** EPITECH PROJECT, 2024
** Arcade
** File description:
** Snake
*/

#ifndef _MENU
    #define _MENU

#include "IGameModule.hpp"
#include "IDisplay.hpp"
#include <unistd.h>  
#include <cstdlib>
#include <unistd.h>
#include <algorithm>

namespace Arc {

    enum direction
    {
        north,
        south,
        east,
        west
    };
    

    class Snake : public IGameModule {
        public:
            Snake();
            ~Snake();

            Arc::InfoGame loop_game(bool _run) override;
            int handleKeyPress(Arc::Keys c) override;
            const std::string &getName() const override;
            void setHighestScore(std::size_t best_score);
            void spawnNewApple();
            void gameOver();
            Arc::InfoGame goWest(bool _run);
            Arc::InfoGame goEast(bool _run);
            Arc::InfoGame goSouth(bool _run);
            Arc::InfoGame goNorth(bool _run);

        protected:
        private:
            size_t getHighestScore();

            bool _run;
            std::vector <std::pair <std::size_t, std::size_t>> body;
            InfoGame info;
            int counter;
            static const std::string name;
            Arc::direction direction;
            Arc::direction oldDirection;
    };
}
#endif