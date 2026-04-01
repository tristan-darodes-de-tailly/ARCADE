/*
** EPITECH PROJECT, 2024
** Arcade
** File description:
** Menu
*/

#include "IDisplay.hpp"
#include "IGameModule.hpp"
#include "Snake.hpp"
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
        return new Snake();
    }

    size_t Snake::getHighestScore()
    {
        std::ifstream file("assets/score/highestscore.csv");
        size_t score;
        if (file.is_open()) {
            std::string line;
            while (std::getline(file, line)) {
                std::istringstream iss(line);
                std::string name;
                if (std::getline(iss, name, ',') && iss >> score) {
                    if (name == getName()) {
                        file.close();
                        return score;
                    }
                }
            }
            file.close();
            return -1;
        } else {
            return -1;
        }
    }

    Snake::Snake()
    {
        _run = true;
        std::vector<std::string> map = {
        "##############################",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#            <==8            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "##############################"
        };
        std::vector<Share> shares = {
            Share('#', std::make_pair(White, Red), "assets/image/wall.jpg", std::make_pair(32, 32), std::make_pair(255, std::make_pair(0, 0))),
            Share(' ', std::make_pair(Black, Black), "", std::make_pair(32, 32), std::make_pair(255, std::make_pair(255, 255))),
            Share('o', std::make_pair(Green, Green), "assets/image/apple.png", std::make_pair(32, 32), std::make_pair(0, std::make_pair(255, 0))),
            Share('8', std::make_pair(Yellow, Black), "assets/image/snake_drake.png", std::make_pair(32, 32), std::make_pair(255, std::make_pair(255, 0))),
            Share('<', std::make_pair(Green, Black), "assets/image/snake_head_west.png", std::make_pair(32, 32), std::make_pair(255, std::make_pair(255, 0))),
            Share('=', std::make_pair(Yellow, Black), "assets/image/snake.png", std::make_pair(32, 32), std::make_pair(255, std::make_pair(255, 0))),
        };
        std::pair<std::size_t, std::size_t> windowSize = std::make_pair(960,540);
        GameStat<std::vector<std::string>> mapinfo;
        mapinfo.val = map;
        mapinfo.pos = std::make_pair(1,0);
        Arc::GameStat <std::size_t> newScore;
        newScore.val = 0;
        newScore.pos = std::make_pair(0,0);
        std::pair<std::size_t, std::size_t> posPlayer = std::make_pair(12,13);
        Arc::GameStat <std::size_t> highestscore;
        highestscore.val = getHighestScore();
        highestscore.pos = std::make_pair(0,40);
        Arc::GameStat <std::size_t> emptyTimer;
        emptyTimer.val = 0;
        emptyTimer.pos = std::make_pair(0,20);
        std::string myfont = "assets/font/Snake Chan.ttf";
        info = InfoGame(shares, mapinfo, posPlayer, newScore, highestscore, windowSize, myfont, emptyTimer);
        counter = 0;    
        direction = Arc::west;
        body = {std::make_pair(12,13),std::make_pair(12,14),std::make_pair(12,15),std::make_pair(12,16)};
        srand(time(NULL));
        spawnNewApple();
    }
    
    Snake::~Snake() {}

    void Snake::spawnNewApple()
    {
        std::vector<std::pair<std::size_t, std::size_t>> emptyPlace = {};
        for (std::size_t x = 0; x != info.map.val.size(); x++) {
            for (std::size_t y = 0; y != info.map.val[x].length() ; y++) {
                if (info.map.val[x][y] == ' ')
                    emptyPlace.push_back({x,y});
            }
        }
        int random = rand() % (emptyPlace.size() - 1);
        info.map.val[emptyPlace[random].first][emptyPlace[random].second] = 'o';
    }


    Arc::InfoGame Snake::goWest(bool _run)
    {
        std::vector <char> forbiden = {'#', '=', '8'};
        if (std::find(forbiden.begin(), forbiden.end(),info.map.val[info.pos_player.first][info.pos_player.second - 1]) == forbiden.end()) {
            info.assets_dico.at(4) = Share('<', std::make_pair(Green, Black), "assets/image/snake_head_west.png", std::make_pair(0, 0), std::make_pair(255, std::make_pair(255, 0)));
            if (info.map.val[info.pos_player.first][info.pos_player.second - 1] == 'o') {
                info.score.val += 10;
                spawnNewApple();
                info.map.val[info.pos_player.first][info.pos_player.second - 1] = '<';
                info.map.val[info.pos_player.first][info.pos_player.second] = '=';
                info.pos_player.second -= 1;
                body.insert(body.begin() + 1, info.pos_player); 
                return info;   
            }
            info.map.val[info.pos_player.first][info.pos_player.second - 1] = '<';
            info.map.val[info.pos_player.first][info.pos_player.second] = '=';
            info.pos_player.second -= 1;

            info.map.val[body.back().first][body.back().second] = ' ';
            body.pop_back();
            info.map.val[body.back().first][body.back().second] = '8';
            body.insert(body.begin(), info.pos_player);
            return info;   
        }
        gameOver();
        return info;
    }

    Arc::InfoGame Snake::goEast(bool _run)
    {
        std::vector <char> forbiden = {'#', '=', '8'};
        if (std::find(forbiden.begin(), forbiden.end(),info.map.val[info.pos_player.first][info.pos_player.second + 1]) == forbiden.end()) {
            info.assets_dico.at(4) = Share('<', std::make_pair(Green, Black), "assets/image/snake_head_east.png", std::make_pair(0, 0), std::make_pair(255, std::make_pair(255, 0)));
            if (info.map.val[info.pos_player.first][info.pos_player.second + 1] == 'o') {
                info.score.val += 10;
                spawnNewApple();
                info.map.val[info.pos_player.first][info.pos_player.second + 1] = '<';
                info.map.val[info.pos_player.first][info.pos_player.second] = '=';
                info.pos_player.second += 1;
                body.insert(body.begin() + 1, info.pos_player);
                return info;
            }
            info.map.val[info.pos_player.first][info.pos_player.second + 1] = '<';
            info.map.val[info.pos_player.first][info.pos_player.second] = '=';
            info.pos_player.second += 1;

            info.map.val[body.back().first][body.back().second] = ' ';
            body.pop_back();
            info.map.val[body.back().first][body.back().second] = '8';
            body.insert(body.begin(), info.pos_player);
            return info;   
        }
        gameOver();
        return info;
    }

    Arc::InfoGame Snake::goSouth(bool _run)
    {
        std::vector <char> forbiden = {'#', '=', '8'};
        if (std::find(forbiden.begin(), forbiden.end(),info.map.val[info.pos_player.first + 1][info.pos_player.second]) == forbiden.end()) {
            info.assets_dico.at(4) = Share('<', std::make_pair(Green, Black), "assets/image/snake_head_south.png", std::make_pair(0, 0), std::make_pair(255, std::make_pair(255, 0)));
            if (info.map.val[info.pos_player.first + 1][info.pos_player.second] == 'o') {
                info.score.val += 10;
                spawnNewApple();
                info.map.val[info.pos_player.first + 1][info.pos_player.second] = '<';
                info.map.val[info.pos_player.first][info.pos_player.second] = '=';
                info.pos_player.first += 1;
                body.insert(body.begin() + 1, info.pos_player);
                return info;
            }
            info.map.val[info.pos_player.first + 1][info.pos_player.second] = '<';
            info.map.val[info.pos_player.first][info.pos_player.second] = '=';
            info.pos_player.first += 1;

            info.map.val[body.back().first][body.back().second] = ' ';
            body.pop_back();
            info.map.val[body.back().first][body.back().second] = '8';
            body.insert(body.begin(), info.pos_player);
            return info;
        }
        gameOver();
        return info;
    }

    Arc::InfoGame Snake::goNorth(bool _run)
    {
        std::vector <char> forbiden = {'#', '=', '8'};
        if (std::find(forbiden.begin(), forbiden.end(),info.map.val[info.pos_player.first - 1][info.pos_player.second]) == forbiden.end()) {
            info.assets_dico.at(4) = Share('<', std::make_pair(Green, Black), "assets/image/snake_head_north.png", std::make_pair(0, 0), std::make_pair(255, std::make_pair(255, 0)));
            if (info.map.val[info.pos_player.first - 1][info.pos_player.second] == 'o') {
                info.score.val += 10;
                spawnNewApple();
                info.map.val[info.pos_player.first - 1][info.pos_player.second] = '<';
                info.map.val[info.pos_player.first][info.pos_player.second] = '=';
                info.pos_player.first -= 1;
                body.insert(body.begin() + 1, info.pos_player);
                return info;   
            }
            info.map.val[info.pos_player.first - 1][info.pos_player.second] = '<';
            info.map.val[info.pos_player.first][info.pos_player.second] = '=';
            info.pos_player.first -= 1;

            info.map.val[body.back().first][body.back().second] = ' ';
            body.pop_back();
            info.map.val[body.back().first][body.back().second] = '8';
            body.insert(body.begin(), info.pos_player);
            return info;   
        }
        gameOver();
        return info;
    }

    Arc::InfoGame Snake::loop_game(bool _run)
    {
        usleep(50000);
        info.timer.val += 1;

        switch (direction) {
            case west:
                return goWest(_run);
            case east:
                return goEast(_run);
            case north:
                return goNorth(_run);
            case south:
                return goSouth(_run);
            default:
                gameOver();
                return info;
        }
    }

    void Snake::gameOver()
    {
        info.map.val = {
        "##############################",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#            <==8            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "##############################"
        };
        direction = Arc::west;
        info.pos_player = std::make_pair(12, 13);
        setHighestScore(info.score.val);
        info.score.val = 0;
        body = {std::make_pair(12,13),std::make_pair(12,14),std::make_pair(12,15),std::make_pair(12,16)};
        spawnNewApple();
        info.timer.val = 0;
    }

    int Snake::handleKeyPress(Arc::Keys c)
    {
        switch (c) {
            case (Z): 
                if (direction != Arc::direction::south) {
                    direction = Arc::direction::north;
                }
                return 0;
            case (S): 
                if (direction != Arc::direction::north) {
                    direction = Arc::direction::south;
                }
                return 0;
            case (Q): 
                if (direction != Arc::direction::east) {
                    direction = Arc::direction::west;
                }
                return 0;
            case (D): 
                if (direction != Arc::direction::west) {
                    direction = Arc::direction::east;
                }
                return 0;
            case (UP): return -1;
            case (DOWN): return -1;
            case (LEFT): return -2;
            case (RIGHT): return -2;
            case (M): setHighestScore(info.score.val); return -3;
            case (ESC): setHighestScore(info.score.val); return -4;
            case (R): setHighestScore(info.score.val); return -5;
            default: return 0;
        }
        return Keys::NONE;
    }

    const std::string Snake::name = "Snake";

    const std::string &Snake::getName() const
    {
        return name;
    }

    void Snake::setHighestScore(std::size_t best_score)
    {
        if (info.score.val < info.highest_score.val)
            return;
        std::string filename = "assets/score/highestscore.csv";
        std::ifstream infile(filename);
        std::vector<std::string> lines;
        if (infile.is_open()) {
            std::string line;
            while (std::getline(infile, line)) {
                lines.push_back(line);
            }
            infile.close();
        } else {
            std::cerr << "Impossible d'ouvrir le fichier " << filename << std::endl;
            return;
        }
        bool updated = false;
        for (std::string& line : lines) {
            std::istringstream iss(line);
            std::string name;
            std::size_t score;
            if (std::getline(iss, name, ',') && iss >> score) {
                if (name == getName()) {
                    line = getName() + ',' + std::to_string(best_score);
                    updated = true;
                    break;
                }
            }
        }
        if (!updated) {
            lines.push_back(getName() + ',' + std::to_string(best_score));
        }
        std::ofstream outfile(filename);
        if (outfile.is_open()) {
            for (const std::string& line : lines) {
                outfile << line << std::endl;
            }
            outfile.close();
        } else {
            std::cerr << "Impossible d'écrire dans le fichier " << filename << std::endl;
        }
        info.highest_score.val = best_score;
    }
}
