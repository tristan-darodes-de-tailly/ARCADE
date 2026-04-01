/*
** EPITECH PROJECT, 2024
** Arcade
** File description:
** Menu
*/

#include "IDisplay.hpp"
#include "IGameModule.hpp"
#include "Menu.hpp"
#include "Arcade.hpp"
#include "Share.hpp"

#define Black (int)0
#define Red (int)1
#define Green (int)2
#define Yellow (int)3
#define Blue (int)4
#define White (int)7

namespace Arc {
    extern "C" IGameModule* createGame()
    {
        return new MENU();
    }

    int MENU::countLibs(const std::string& symbol)
    {
        int count = 0;
        for (const auto& file : std::filesystem::directory_iterator("lib")) {
            if (file.path().extension() != ".so") continue;
            void* handle = dlopen(file.path().c_str(), RTLD_LAZY);
            if (!handle)
                continue;
            if (dlsym(handle, symbol.c_str()))
                count++;
            dlclose(handle);
        }
        return count;
    }

    std::vector<std::string> MENU::getLibNames(const std::string& symbol)
    {
        std::vector<std::string> names;
        for (const auto& file : std::filesystem::directory_iterator("lib")) {
            if (file.path().extension() != ".so") continue;
            void* handle = dlopen(file.path().c_str(), RTLD_LAZY);
            if (!handle)
                continue;
            if (dlsym(handle, symbol.c_str()))
                names.push_back(file.path().stem().string());
            dlclose(handle);
        }
        return names;
    }

    std::vector<std::string> MENU::genMap(const std::vector<std::string> gameName, std::vector<std::string> graphName)
    {
        size_t i = 0;
        std::vector<std::string> map = {
        "                Menu                ",
        "                                    ",
        "Jeux:                               "
        };
        for (i = 0; i < gameName.size(); ++i)
            map.push_back("              " + std::to_string(i + 1) + ". " + gameName[i]);
        map.push_back("                                    ");
        map.push_back("Lib Graphiques:                     ");
        for (size_t j = 0; j < graphName.size() ; ++i, ++j)
            map.push_back("              " + std::to_string(i + 1) + ". " + graphName[j]);
        return map;
    }

    MENU::MENU()
    {
        std::vector<Share> shares;
        _run = true;
        _gameNames = getLibNames("createGame");
        _graphNames = getLibNames("createGraph");
        std::vector<std::string> map = genMap(_gameNames, _graphNames);
        for (size_t i = 0; i < (_gameNames.size() + _graphNames.size()); i++)
            shares.push_back(Share('1' + i, std::make_pair(White, Black), "", std::make_pair(0, 0), std::make_pair(255, std::make_pair(255, 255))));
        if (!shares.empty())
        shares[0] = Share('1', std::make_pair(Black, White), "assets/image/arrow.png", std::make_pair(0, 0), std::make_pair(255, std::make_pair(0, 0)));
        std::pair<std::size_t, std::size_t> windowSize = {1920, 1080};
        GameStat<std::vector<std::string>> mapinfo;
        mapinfo.val = map;
        mapinfo.pos = {0,0};
        Arc::GameStat <std::size_t> newScore;
        newScore.val = 0;
        newScore.pos = {0,0};
        std::pair<std::size_t, std::size_t> posPlayer = {0,0};
        Arc::GameStat <std::size_t> highestscore;
        highestscore.val = 0;
        highestscore.pos = {300,0};
        Arc::GameStat <std::size_t> emptyTimer;
        emptyTimer.val = 0;
        emptyTimer.pos = {200,0};
        std::string myfont = "assets/font/Snake Chan.ttf";
        info = InfoGame(shares, mapinfo, posPlayer, newScore, highestscore, windowSize, myfont, emptyTimer);
        _counter = 0;
    }

    MENU::~MENU() {}

    void MENU::set_false(Arc::InfoGame &info)
    {
        for (int i = 0; i < (countLibs("createGame") + countLibs("createGraph")); i++)
            info.assets_dico[i] = Share('1' + i, std::make_pair(White, Black), "", std::make_pair(0, 0), std::make_pair(255, std::make_pair(255, 255)));
    }

    int MENU::menu_handling(Arc::InfoGame &info, int counter)
    {
        if (counter == -1) {
            counter = (countLibs("createGame") + countLibs("createGraph") - 1);
        } else if (counter == (countLibs("createGame") + countLibs("createGraph"))) {
            counter = 0;
        }
        set_false(info);
        info.assets_dico[counter] = Share(((char)(counter + 49)), std::make_pair(Black, White), "", std::make_pair(0, 0), std::make_pair(255,std::make_pair(0, 0)));
        return counter;
    }

    Arc::InfoGame MENU::loop_game(bool run)
    {
        if (run) {
            _gameNames = getLibNames("createGame");
            _graphNames = getLibNames("createGraph");
            info.map.val = genMap(_gameNames, _graphNames);
            menu_handling(info, _counter);
        }
        return info;
    }

    int MENU::handleKeyPress(Arc::Keys c)
    {
        if (c == ESC)
            return -4;
        if (c == M)
            return -3;
        if (c == UP || c == DOWN)
            return -1;
        if (c == LEFT || c == RIGHT)
            return -2;
        if (c == Z) {
            _counter--;
            _counter = menu_handling(info, _counter);
            return 0;
        }
        if (c == S) {
            _counter++;
            _counter = menu_handling(info, _counter);
            return 0;
        }
        if (c == ENTER) {
            return _counter + 1;
        }
        return 0;
    }

    const std::string MENU::name = "Menu";

    const std::string &MENU::getName() const
    {
        return name;
    }

    void MENU::setHighestScore(std::size_t best_score)
    {
        info.highest_score.val = best_score;
    }
}
