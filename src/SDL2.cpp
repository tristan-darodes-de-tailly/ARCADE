/*
** EPITECH PROJECT, 2024
** Arcade
** File description:
** DSL2
*/

#include "SDL2.hpp"


namespace Arc {

    extern "C" IDisplayModule* createGraph()
    {
        return new SDL2();
    }

    SDL2::SDL2(){}

    SDL2::~SDL2(){}

    void SDL2::init(Arc::InfoGame info)
    {
        window = nullptr;
        renderer = nullptr;
        if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) < 0 || IMG_Init(IMG_INIT_PNG) < 0)
            std::cerr << "Error while iniatlizing SDL2" << std::endl;
        if (TTF_Init() == -1) {
            std::cout << "SDL_ttf could not initialize! SDL_ttf Error: " << TTF_GetError() << std::endl;
        }
        window = SDL_CreateWindow("SDL2", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, info.window_size.first, info.window_size.second, 0);
        renderer = SDL_CreateRenderer(window, -1, 0);
        const char* font_path = info.font.c_str();
        font = TTF_OpenFont(font_path, 24);
    }   

    static std::vector<Share>::const_iterator find_it(const std::vector<Share>& assets_dico, char tileChar)
    {
        for (auto it = assets_dico.begin(); it != assets_dico.end(); ++it) {
            if (it->c == tileChar)
                return it;
        }
        return assets_dico.end();
    }

    std::pair< std::size_t, std::pair<std::size_t, std::size_t>> SDL2::find_in(Arc::InfoGame info, std::string string)
    {
        auto color_it = find_it(info.assets_dico, string[string.find_first_not_of(' ')]);

        if (color_it != info.assets_dico.end()) {
            return std::make_pair(color_it->rgb.first, std::make_pair(color_it->rgb.second.first, color_it->rgb.second.second));
        }
        return std::make_pair(255, std::make_pair(0, 0));
    }

    void SDL2::display_menu(Arc::InfoGame &info)
    {
        SDL_RenderClear(renderer);

        SDL_Color color = {0, 0, 255, 255};
        SDL_Rect destRect;
        destRect.x = 640;
        destRect.y = 100;
        destRect.w = 256;
        destRect.h = 16;

        for (std::string line : info.map.val) {
            std::pair< std::size_t, std::pair<std::size_t, std::size_t>> fontColor = find_in(info, line);
            color.r = fontColor.first;
            color.g = fontColor.second.first;
            color.b = fontColor.second.second;

            SDL_Surface* surface = TTF_RenderText_Solid(font, line.c_str() , color);
            if (!surface ) {
                std::cout << "Failed to render text: " << TTF_GetError() << std::endl;
            }
            SDL_Texture* message = SDL_CreateTextureFromSurface(renderer, surface);
            destRect.y += 50;
            SDL_RenderCopy(renderer, message, NULL, &destRect);
        }

        SDL_RenderPresent(renderer);
    }

    void SDL2::display(Arc::InfoGame info)
    {

        SDL_SetWindowSize(window, info.window_size.first,info.window_size.second);
        for (const auto& line : info.map.val) {
            if (line.find("Menu") != std::string::npos) {
                SDL_SetWindowSize(window, 1920, 1080);
                display_menu(info);
                return;
            }
        }
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

        SDL_Rect srcrect;

        srcrect.x = 0;
        srcrect.y = 0;
        srcrect.w = 32;
        srcrect.h = 32;

        for (std::size_t x = 0; x != info.map.val.size(); x++) {
            for (std::size_t y = 0; y != info.map.val[x].length(); y++) {
                for (std::size_t z = 0; z != info.assets_dico.size(); z++) {
                    if (info.map.val[x][y] == info.assets_dico[z].c) {
                        SDL_SetRenderDrawColor(renderer, info.assets_dico[z].rgb.first, info.assets_dico[z].rgb.second.first, info.assets_dico[z].rgb.second.second, 255);
                    }
                }
                SDL_RenderFillRect(renderer, &srcrect);
                srcrect.x += 32;
                SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            }
            srcrect.x = 0;
            srcrect.y += 32;
        }

        displayScore(info);
        displayTimer(info);
        SDL_RenderPresent(renderer);
    }


    void SDL2::displayScore(Arc::InfoGame info)
    {
        SDL_Color color = {0, 0, 255, 255};
        SDL_Surface* surface = TTF_RenderText_Solid(font, ("score : " + std::to_string(info.score.val)).c_str() , color);
        if ( !surface ) {
            std::cout << "Failed to render text: " << TTF_GetError() << std::endl;
        }
        SDL_Texture* message = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_Rect destRect;

        destRect.x = info.score.pos.first;
        destRect.y = info.score.pos.second;
        destRect.w = 128;
        destRect.h = 16;
        SDL_RenderCopy(renderer, message, NULL, &destRect);
    }

    void SDL2::displayTimer(Arc::InfoGame info)
    {
        SDL_Color color = {0, 0, 255, 255};
        SDL_Surface* surface = TTF_RenderText_Solid(font, ("timer : " + std::to_string(info.timer.val / 10)).c_str() , color);
        if ( !surface ) {
            std::cout << "Failed to render text: " << TTF_GetError() << std::endl;
        }
        SDL_Texture* message = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_Rect destRect;

        destRect.x = info.timer.pos.first;
        destRect.y = info.timer.pos.second;
        destRect.w = 128;
        destRect.h = 16;
        SDL_RenderCopy(renderer, message, NULL, &destRect);
        surface = TTF_RenderText_Solid(font, ("highest score : " + std::to_string(info.highest_score.val)).c_str() , color);
        message = SDL_CreateTextureFromSurface(renderer, surface);
        destRect.x = info.highest_score.pos.first;
        destRect.y = info.highest_score.pos.second;
        SDL_RenderCopy(renderer, message, NULL, &destRect);
    }

    Arc::Keys SDL2::getKeyPress()
    {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT)
                return Arc::Keys::ESC;
            if (e.type == SDL_KEYDOWN) {
                SDL_Keycode keyCode = e.key.keysym.sym;
                if (keyCode >= SDLK_a && keyCode <= SDLK_z)
                    return (Keys)((int)(Keys::A) + (keyCode - SDLK_a));
                switch (keyCode) {
                    case SDLK_ESCAPE: return Keys::ESC;
                    case SDLK_RETURN: return Keys::ENTER;
                    case SDLK_SPACE: return Keys::SPACE;
                    case SDLK_LEFT: return Keys::LEFT;
                    case SDLK_RIGHT: return Keys::RIGHT;
                    case SDLK_UP: return Keys::UP;
                    case SDLK_DOWN: return Keys::DOWN;
                    default: return Arc::Keys::NONE;
                }
            }
        }
        return Arc::Keys::NONE;
    }

    void SDL2::stop()
    {
        if (font) {
            TTF_CloseFont(font);
            font = nullptr;
        }
        if (renderer) {
            SDL_DestroyRenderer(renderer);
            renderer = nullptr;
        }
        if (window) {
            SDL_DestroyWindow(window);
            window = nullptr;
        }
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
    }

    const std::string SDL2::name = "SDL2";

    const std::string &SDL2::getName() const
    {
        return name;
    }
}
