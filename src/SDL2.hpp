/*
** EPITECH PROJECT, 2024
** Arcade
** File description:
** DSL2
*/

#ifndef DSL2_HPP_
#define DSL2_HPP_

#include "IDisplay.hpp"
#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <string>
#include <utility>
#include <functional>


namespace Arc {

    class SDL2 : public IDisplayModule {
        public:
            SDL2();
            ~SDL2() override;
        
            void init(Arc::InfoGame info) override;
            void display(Arc::InfoGame) override;
            Arc::Keys getKeyPress() override;
            void stop() override;
            const std::string &getName() const override;
            void displayScore(Arc::InfoGame info);
            void displayTimer(Arc::InfoGame info);
            void display_menu(Arc::InfoGame &info);
            std::pair< std::size_t, std::pair<std::size_t, std::size_t>> find_in(Arc::InfoGame info, std::string string);

        private:
            int lib_count;
            SDL_Window *window;
            SDL_Renderer *renderer;
            TTF_Font* font;

            static const std::string name;
    };
}


#endif /* !DSL2_HPP_ */
