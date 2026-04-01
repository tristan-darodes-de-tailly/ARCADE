/*
** EPITECH PROJECT, 2024
** Arcade
** File description:
** SFML
*/

#ifndef _SFML
    #define _SFML

#include "IDisplay.hpp"
#include <SFML/Graphics.hpp>
#include <unordered_map>
#include <iostream>

namespace Arc {

    class SFML : public IDisplayModule {
    public:
        SFML();
        ~SFML() override;
        void init(Arc::InfoGame info) override;
        void display(Arc::InfoGame) override;
        Arc::Keys getKeyPress() override;
        void stop() override;
        const std::string &getName() const override;

    private:
        std::vector<Share>::const_iterator find_it(const std::vector<Share>& assets_dico, char tileChar);
        void draw_snake(Arc::InfoGame info, size_t x, size_t y, char tileChar, sf::RenderWindow &window);
        sf::Color find_in(Arc::InfoGame info, std::string string);
        void display_menu(Arc::InfoGame &info, sf::RenderWindow &window);
        void displayScore(Arc::InfoGame info);
        void displayTimer(Arc::InfoGame info);
        sf::RenderWindow window;
        sf::VideoMode videoMode;
        sf::VertexArray m_vertices;
        sf::Texture m_tileset;
        int lib_count;
        sf::Font font;
        static const std::string name;
    };
}

#endif