/*
** EPITECH PROJECT, 2024
** arcade
** File description:
** SFML
*/

#include "SFML.hpp"
#include "IDisplay.hpp"

namespace Arc {

    extern "C" IDisplayModule* createGraph()
    {
        return new SFML();
    }

    SFML::SFML() {}

    SFML::~SFML() {}

    void SFML::init(Arc::InfoGame info)
    {
        window.create(sf::VideoMode(info.window_size.first, info.window_size.second), "SFML", sf::Style::Close);  
        window.setFramerateLimit(120);
        if (!font.loadFromFile(info.font)) {
            std::cerr << "Unable to load font" << std::endl;
            return;
        }
    }

    std::vector<Share>::const_iterator SFML::find_it(const std::vector<Share>& assets_dico, char tileChar)
    {
        for (auto it = assets_dico.begin(); it != assets_dico.end(); ++it) {
            if (it->c == tileChar)
                return it;
        }
        return assets_dico.end();
    }

    //Nom de la fonction en hommage à un soldat parti trop tôt... O7
    void SFML::draw_snake(Arc::InfoGame info, size_t x, size_t y, char tileChar, sf::RenderWindow &window)
    {
        auto color_it = find_it(info.assets_dico, tileChar);

        if (color_it != info.assets_dico.end()) {
            sf::Color tileColor(color_it->rgb.first, color_it->rgb.second.first, color_it->rgb.second.second);
            sf::RectangleShape tile(sf::Vector2f((float)32, (float)32));
            tile.setPosition((float)(x * 32),(float)(y * 32));
            tile.setFillColor(tileColor);
            window.draw(tile);
        }
    }

    sf::Color SFML::find_in(Arc::InfoGame info, std::string string)
    {
        auto color_it = find_it(info.assets_dico, string[string.find_first_not_of(' ')]);

        if (color_it != info.assets_dico.end()) {
            return sf::Color(color_it->rgb.first, color_it->rgb.second.first, color_it->rgb.second.second);
        }
        return sf::Color::Blue;
    }

    void SFML::display_menu(Arc::InfoGame &info, sf::RenderWindow &window)
    {
        const float initialX = 640.0f + 128.0f;
        float currentY = 100.0f;
        const float spacingY = 50.0f;

        for (std::string line : info.map.val) {
            sf::Text text;
            text.setFont(font);
            text.setString(line);
            text.setCharacterSize(16);
            text.setFillColor(find_in(info, line));
            sf::FloatRect textBounds = text.getLocalBounds();
            text.setOrigin(textBounds.left + textBounds.width / 2.0f, textBounds.top + textBounds.height / 2.0f);
            text.setPosition(initialX, currentY + textBounds.height / 2.0f);
            window.draw(text);
            currentY += spacingY;
        }

        window.display();
    }

    void SFML::display(Arc::InfoGame info)
    {
        std::map<char, sf::Texture> textures;
        sf::Texture texture;
        char tileChar;

        window.clear(sf::Color::Black);
        window.setSize(sf::Vector2u(info.window_size.first, info.window_size.second));
        window.setView(sf::View(sf::FloatRect(0.f, 0.f, (float)(info.window_size.first), (float)(info.window_size.second))));
        for (const auto& line : info.map.val) {
            if (line.find("Menu") != std::string::npos) {
                display_menu(info, window);
                return;
            }
        }
        for (const auto& share : info.assets_dico) {
            if (share.image_path != "" && texture.loadFromFile(share.image_path))
                textures[share.c] = texture;
        }
        for (size_t y = 0; y < info.map.val.size(); ++y) {
            for (size_t x = 0; x < info.map.val[y].size(); ++x)
            {
                tileChar = info.map.val[y][x];
                auto it = textures.find(tileChar);
                if (it != textures.end()) {
                    sf::Sprite sprite(it->second);
                    sprite.setPosition(x * sprite.getGlobalBounds().width, y * sprite.getGlobalBounds().height);
                    window.draw(sprite);
                } else {
                    draw_snake(info, x, y, tileChar, window);
                }
            }
        }
        displayScore(info);
        displayTimer(info);
        window.display();
    }


    void SFML::displayScore(Arc::InfoGame info)
    {
        sf::Text score;
        sf::Text highScore;
        score.setFont(font);
        score.setString("score : " + std::to_string(info.score.val));
        score.setCharacterSize(24);
        score.setFillColor(sf::Color::Blue);
        score.setPosition(info.score.pos.first, info.score.pos.second);
        highScore.setFont(font);
        highScore.setString("Highest Score : " + std::to_string(info.highest_score.val));
        highScore.setCharacterSize(24);
        highScore.setFillColor(sf::Color::Blue);
        highScore.setPosition(info.highest_score.pos.first, info.highest_score.pos.second);
        window.draw(highScore);
        window.draw(score);
    }

    void SFML::displayTimer(Arc::InfoGame info)
    {
        sf::Text text;
        text.setFont(font);
        text.setString("timer : " + std::to_string(info.timer.val / 10));
        text.setCharacterSize(24);
        text.setFillColor(sf::Color::Blue);
        text.setPosition(info.timer.pos.first, info.timer.pos.second);
        window.draw(text);
    }

    Arc::Keys SFML::getKeyPress()
    {
        sf::Event e;
        window.pollEvent(e);
        if (e.type == sf::Event::Closed)
            return Keys::ESC;
        if (e.type == sf::Event::KeyPressed) {
            if (e.key.code >= sf::Keyboard::A && e.key.code <= sf::Keyboard::Z)
                return (Arc::Keys)((int)(Arc::Keys::A) + (e.key.code - sf::Keyboard::A));
            switch (e.key.code) {
                case sf::Keyboard::Escape: return Keys::ESC;
                case sf::Keyboard::Enter: return Keys::ENTER;
                case sf::Keyboard::Space: return Keys::SPACE;
                case sf::Keyboard::Left: return Keys::LEFT;
                case sf::Keyboard::Right: return Keys::RIGHT;
                case sf::Keyboard::Up: return Keys::UP;
                case sf::Keyboard::Down: return Keys::DOWN;
                default: return Arc::Keys::NONE;
            }
        }
        return Arc::Keys::NONE;
    }

    void SFML::stop()
    {
        window.close();
    }

    const std::string SFML::name = "SFML";

    const std::string &SFML::getName() const
    {
        return name;
    }
}
