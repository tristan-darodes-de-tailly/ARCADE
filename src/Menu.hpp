/*
** EPITECH PROJECT, 2024
** Arcade
** File description:
** Menu
*/

#ifndef _MENU
    #define _MENU

#include "IGameModule.hpp"
#include "IDisplay.hpp"
#include "Arcade.hpp"

namespace Arc {

    class MENU : public IGameModule {
        public:
            MENU();
            ~MENU();

            InfoGame loop_game(bool _run) override;
            int handleKeyPress(Keys c) override;
            const std::string &getName() const override;
            void setHighestScore(std::size_t best_score);
            int _counter;
        protected:
        private:
            int countLibs(const std::string& symbol);
            std::vector<std::string> getLibNames(const std::string& symbol);
            std::vector<std::string> genMap(const std::vector<std::string> gameName, std::vector<std::string> graphName);
            void set_false(InfoGame &info);
            int menu_handling(InfoGame &info, int counter);
            std::vector<std::string> _gameNames;
            std::vector<std::string> _graphNames;
            bool _run;
            InfoGame info;
            static const std::string name;
    };
}
#endif