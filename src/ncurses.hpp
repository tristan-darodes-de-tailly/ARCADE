/*
** EPITECH PROJECT, 2024
** Arcade
** File description:
** ncurses
*/

#ifndef NCURSES_HPP_
    #define NCURSES_HPP_

#include "IDisplay.hpp"
#include <iostream>
#include <ncurses.h>
#include <unistd.h>

namespace Arc {

    class ncurses : public IDisplayModule {
        public:
            ncurses();
            ~ncurses() override;

            void init(Arc::InfoGame info) override;
            void display(Arc::InfoGame) override;
            Arc::Keys getKeyPress() override;
            void stop() override;
            const std::string &getName() const override;

        private:
            int lib_count;
            WINDOW *window;
            static const std::string name;
            // se transformer en agent mcdo et faire des wraps chèvres, wrapper window etc pour enlever les espaces
    };
}

#endif /* !NCURSES_HPP_ */
