/*
** EPITECH PROJECT, 2024
** Arcade
** File description:
** Arcade
*/

#include "Arcade.hpp"

namespace Arc {
    Arcade::~Arcade()
    {
        _game.reset();
        _graphical.reset();
    }

    int Arcade::countLibs(const std::string& symbol)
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

    Arcade::Arcade()
    {
        _run = true;
        _nbLibGame = countLibs("createGame");
        _nbLibGraph = countLibs("createGraph");
    }

    int Arcade::chose_lib(int indlib, int nblib)
    {
        if (indlib == -1) {
            indlib = (nblib - 1);
        } else if (indlib >= nblib) {
            indlib = 0;
        }
        return indlib;
    }

    std::vector<std::string> Arcade::getLibNames(const std::string& symbol)
    {
        std::vector<std::string> names;
        for (const auto& file : std::filesystem::directory_iterator("lib")) {
            if (file.path().extension() != ".so") continue;
            void* handle = dlopen(file.path().c_str(), RTLD_LAZY);
            if (!handle)
                continue;
            if (dlsym(handle, symbol.c_str()))
                names.push_back("lib/" + (file.path().stem().string()) + ".so");
            dlclose(handle);
        }
        return names;
    }

    void Arcade::getLibs(std::vector<std::string> &_gamesList, std::vector<std::string> &_graphicalsList)
    {
        _gamesList.clear();
        _graphicalsList.clear();
        _gamesList = getLibNames("createGame");
        _graphicalsList = getLibNames("createGraph");
    }

    void Arcade::run(std::string& pathLib)
    {
        int indlib = 0;
        int indgame = 0;
        InfoGame gameInfo;
        std::string pathGame;

        this->load_graphical(pathLib);
        this->load_menu();
        this->init();
        while (_run) {
            _nbLibGame = countLibs("createGame");
            _nbLibGraph = countLibs("createGraph");
            if (_nbLibGraph <= 0)
                _run = false;
            getLibs(_gamesList, _graphicalsList);
            gameInfo = _game->loop_game(_run);
            int handled = _game->handleKeyPress(_graphical->getKeyPress());
            switch (handled) {
                case (0): break;
                case (-1): this->_graphical->stop(); indlib = chose_lib((++indlib), _nbLibGraph); pathLib = _graphicalsList.at(indlib); this->load_graphical(pathLib); continue;
                case (-2): indgame = chose_lib((++indgame), _nbLibGame); pathGame = _gamesList.at(indgame); this->load_games(pathGame); break;
                case (-3): this->load_menu(); break;
                case (-4): _run = false; break;
                case (-5): this->load_games(pathGame); break;
                default: if (handled > (int)_nbLibGame) {
                    this->_graphical->stop();
                    indlib = (handled - _nbLibGame - 1);
                    pathLib = _graphicalsList.at(indlib);
                    this->load_graphical(pathLib);
                    continue;
                } else {
                    indgame = handled;
                    indgame = chose_lib(indgame - 1, _nbLibGame);
                    pathGame = _gamesList.at(indgame);
                    this->load_games(pathGame);
                    break;
                }
            }
            _graphical->display(gameInfo);
        }
        _graphical->stop();
    }

    void Arcade::init()
    {
        Arc::InfoGame info = InfoGame();
        info.window_size = std::pair<std::size_t, std::size_t>(1920, 1080);
        info.font = "assets/font/Snake Chan.ttf";
        _graphical->init(info);
    }

    void Arcade::load_graphical(const std::string& path)
    {
        try {
            _graphical.reset();
            if (_graphicalLibrary)
                _graphicalLibrary->closeLib();
            _graphicalLibrary = std::make_unique<DLLoader<IDisplayModule>>(path, "createGraph");
            _graphical = std::unique_ptr<IDisplayModule>(_graphicalLibrary->getInstance());
            init(); 
        } catch (std::exception& e) {
            std::cerr << e.what() << std::endl;
        }
    }

    void Arcade::load_menu()
    {
        try {
            _game.reset();
            if (_gameLibrary)
                _gameLibrary->closeLib();
            _game = std::make_unique<MENU>();
        } catch (std::exception& e) {
            std::cerr << e.what() << std::endl;
        }
    }

    void Arcade::load_games(const std::string& path)
    {
        try {
            _game.reset();
            if (_gameLibrary)
                _gameLibrary->closeLib();
            _gameLibrary = std::make_unique<DLLoader<IGameModule>>(path, "createGame");
            _game = std::unique_ptr<IGameModule>(_gameLibrary->getInstance());
        } catch (std::exception& e) {
            std::cerr << e.what() << std::endl;
        }
    }
}