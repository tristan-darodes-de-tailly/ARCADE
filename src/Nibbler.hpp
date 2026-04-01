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
        west,
        stopped
    };

    enum situation
    {
        win,
        lose
    };
    

    class Nibbler : public IGameModule {
        public:
            Nibbler();
            ~Nibbler();

            Arc::InfoGame loop_game(bool _run) override;
            Arc::InfoGame goWest(std::vector <char> forbiden, std::vector <char> allowed);
            Arc::InfoGame goEast(std::vector <char> forbiden, std::vector <char> allowed);
            Arc::InfoGame goSouth(std::vector <char> forbiden, std::vector <char> allowed);
            Arc::InfoGame goNorth(std::vector <char> forbiden, std::vector <char> allowed);
            int handleKeyPress(Arc::Keys c) override;
            const std::string &getName() const override;
            void setHighestScore(std::size_t best_score);
            void spawnApples();
            void resetGame(Arc::situation);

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
            int nbApple;
    };
}
#endif