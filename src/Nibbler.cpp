/*
** EPITECH PROJECT, 2024
** Arcade
** File description:
** Menu
*/

#include "IDisplay.hpp"
#include "IGameModule.hpp"
#include "Nibbler.hpp"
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
        return new Nibbler();
    }

    size_t Nibbler::getHighestScore()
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

    Nibbler::Nibbler()
    {
        _run = true;
        std::vector<std::string> map = {
        "##############################",
        "#                            #",
        "# #### # #### ## #### # #### #",
        "#      #      ##      #      #",
        "# #### # #### ## #### # #### #",
        "# #                        # #",
        "# #  ###  ##########  ###  # #",
        "#    #                  #    #",
        "##   #  # ########## #  #   ##",
        "##      #            #      ##",
        "##   #  # ########## #   #  ##",
        "#    #                   #   #",
        "# #  ###  ##########  #### # #",
        "# #                        # #",   
        "# #### # #### ## #### # #### #",
        "#      #      ##      #      #",
        "# #### # #### ## #### # #### #",
        "#            <==8            #",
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
        std::pair<std::size_t, std::size_t> windowSize = std::make_pair(960,600);
        GameStat<std::vector<std::string>> mapinfo;
        mapinfo.val = map;
        mapinfo.pos = std::make_pair(1,0);
        Arc::GameStat <std::size_t> newScore;
        newScore.val = 0;
        newScore.pos = std::make_pair(0,0);
        std::pair<std::size_t, std::size_t> posPlayer = std::make_pair(17,13);
        Arc::GameStat <std::size_t> highestscore;
        highestscore.val = getHighestScore();
        highestscore.pos = std::make_pair(0,40);
        Arc::GameStat <std::size_t> emptyTimer;
        emptyTimer.val = 600;
        emptyTimer.pos = std::make_pair(0,20);
        std::string myfont = "assets/font/Snake Chan.ttf";
        info = InfoGame(shares, mapinfo, posPlayer, newScore, highestscore, windowSize, myfont, emptyTimer);
        counter = 0;
        nbApple = 10;
        direction = Arc::west;
        body = {std::make_pair(17,13),std::make_pair(17,14),std::make_pair(17,15),std::make_pair(17,16)};
        srand(time(NULL));
        spawnApples();
    }
    
    Nibbler::~Nibbler() {}

    void Nibbler::spawnApples()
    {
        int random;
        std::vector<std::pair<std::size_t, std::size_t>> emptyPlace = {};
        
        for (std::size_t x = 0; x != info.map.val.size(); x++) {
            for (std::size_t y = 0; y != info.map.val[x].length() ; y++) {
                if (info.map.val[x][y] == ' ')
                    emptyPlace.push_back({x,y});
            }
        }
        for (int x = 0; x != 10; x ++) {
            random = rand() % (emptyPlace.size() - 1);
            info.map.val[emptyPlace[random].first][emptyPlace[random].second] = 'o';
            emptyPlace.erase(emptyPlace.begin() +  random);
        }
    }


    Arc::InfoGame Nibbler::goWest(std::vector <char> forbiden, std::vector <char> allowed)
    {
        if (std::find(forbiden.begin(), forbiden.end(),info.map.val[info.pos_player.first][info.pos_player.second - 1]) != forbiden.end()) {
            resetGame(Arc::lose);
            return info;
        }
        if (std::find(allowed.begin(), allowed.end(),info.map.val[info.pos_player.first][info.pos_player.second - 1]) != allowed.end()) {
            info.assets_dico.at(4) = Share('<', std::make_pair(Green, Black), "assets/image/snake_head_west.png", std::make_pair(0, 0), std::make_pair(255, std::make_pair(255, 0)));
            if (info.map.val[info.pos_player.first][info.pos_player.second - 1] == 'o') {
                info.score.val += 10;
                info.timer.val += 50;
                nbApple -= 1;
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
        else{
            if (std::find(allowed.begin(), allowed.end(),info.map.val[info.pos_player.first + 1][info.pos_player.second]) != allowed.end() &&
                std::find(allowed.begin(), allowed.end(),info.map.val[info.pos_player.first - 1][info.pos_player.second]) != allowed.end()) {
                    direction = stopped;
                    return info;
                }
            if (std::find(allowed.begin(), allowed.end(),info.map.val[info.pos_player.first - 1][info.pos_player.second]) != allowed.end()) {
                direction = north;
                return goNorth(forbiden, allowed);
            }
            if (std::find(allowed.begin(), allowed.end(),info.map.val[info.pos_player.first + 1][info.pos_player.second]) != allowed.end()) {
                direction = south;
                return goSouth(forbiden, allowed);
            }
        }
        return info;
    }

    Arc::InfoGame Nibbler::goEast(std::vector <char> forbiden, std::vector <char> allowed)
    {
        if (std::find(forbiden.begin(), forbiden.end(),info.map.val[info.pos_player.first][info.pos_player.second + 1]) != forbiden.end()) {
            resetGame(Arc::lose);
            return info;
        }
        if (std::find(allowed.begin(), allowed.end(),info.map.val[info.pos_player.first][info.pos_player.second + 1]) != allowed.end()) {
            info.assets_dico.at(4) = Share('<', std::make_pair(Green, Black), "assets/image/snake_head_east.png", std::make_pair(0, 0), std::make_pair(255, std::make_pair(255, 0)));
            if (info.map.val[info.pos_player.first][info.pos_player.second + 1] == 'o') {
                info.score.val += 10;
                info.timer.val += 50;
                nbApple -= 1;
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
        else{
            if (std::find(allowed.begin(), allowed.end(),info.map.val[info.pos_player.first + 1][info.pos_player.second]) != allowed.end() &&
                std::find(allowed.begin(), allowed.end(),info.map.val[info.pos_player.first - 1][info.pos_player.second]) != allowed.end()) {
                    direction = stopped;
                    return info;
            }
            if (std::find(allowed.begin(), allowed.end(),info.map.val[info.pos_player.first - 1][info.pos_player.second]) != allowed.end()) {
                direction = north;
                return goNorth(forbiden, allowed);
            }
            if (std::find(allowed.begin(), allowed.end(),info.map.val[info.pos_player.first + 1][info.pos_player.second]) != allowed.end()) {
                direction = south;
                return goSouth(forbiden, allowed);
            }
        }
        return info;
    }

    Arc::InfoGame Nibbler::goNorth(std::vector <char> forbiden, std::vector <char> allowed)
    {
        if (std::find(forbiden.begin(), forbiden.end(),info.map.val[info.pos_player.first - 1][info.pos_player.second]) != forbiden.end()) {
            resetGame(Arc::lose);
            return info;
        }
        if (std::find(allowed.begin(), allowed.end(),info.map.val[info.pos_player.first - 1][info.pos_player.second]) != allowed.end()) {
            info.assets_dico.at(4) = Share('<', std::make_pair(Green, Black), "assets/image/snake_head_north.png", std::make_pair(0, 0), std::make_pair(255, std::make_pair(255, 0)));
            if (info.map.val[info.pos_player.first - 1][info.pos_player.second] == 'o') {
                info.score.val += 10;
                info.timer.val += 50;
                nbApple -= 1;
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
        else {
            if (std::find(allowed.begin(), allowed.end(),info.map.val[info.pos_player.first][info.pos_player.second - 1]) != allowed.end() &&
                std::find(allowed.begin(), allowed.end(),info.map.val[info.pos_player.first][info.pos_player.second + 1]) != allowed.end()) {
                    direction = stopped;
                    return info;
            }
            if (std::find(allowed.begin(), allowed.end(),info.map.val[info.pos_player.first][info.pos_player.second + 1]) != allowed.end()) {
                direction = east;
                return goEast(forbiden, allowed);
            }
            if (std::find(allowed.begin(), allowed.end(),info.map.val[info.pos_player.first][info.pos_player.second - 1]) != allowed.end()) {
                direction = west;
                return goWest(forbiden, allowed);
            }
        }
        return info;
    }

    Arc::InfoGame Nibbler::goSouth(std::vector <char> forbiden, std::vector <char> allowed)
    {
        if (std::find(forbiden.begin(), forbiden.end(),info.map.val[info.pos_player.first + 1][info.pos_player.second]) != forbiden.end()) {
            resetGame(Arc::lose);
            return info;
        }
        if (std::find(allowed.begin(), allowed.end(),info.map.val[info.pos_player.first + 1][info.pos_player.second]) != allowed.end()) {
            info.assets_dico.at(4) = Share('<', std::make_pair(Green, Black), "assets/image/snake_head_south.png", std::make_pair(0, 0), std::make_pair(255, std::make_pair(255, 0)));
            if (info.map.val[info.pos_player.first + 1][info.pos_player.second] == 'o') {
                info.score.val += 10;
                info.timer.val += 50;
                nbApple -= 1;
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
        else {
            if (std::find(allowed.begin(), allowed.end(),info.map.val[info.pos_player.first][info.pos_player.second - 1]) != allowed.end() &&
                std::find(allowed.begin(), allowed.end(),info.map.val[info.pos_player.first][info.pos_player.second + 1]) != allowed.end()) {
                    direction = stopped;
                    return info;
            }
            if (std::find(allowed.begin(), allowed.end(),info.map.val[info.pos_player.first][info.pos_player.second + 1]) != allowed.end()) {
                direction = east;
                return goEast(forbiden, allowed);
            }
            if (std::find(allowed.begin(), allowed.end(),info.map.val[info.pos_player.first][info.pos_player.second - 1]) != allowed.end()) {
                direction = west;
                return goWest(forbiden, allowed);
            }
        }
        return info;
    }

    Arc::InfoGame Nibbler::loop_game(bool _run)
    {
        if (_run) {
            usleep(50000);
            info.timer.val -= 1;
            std::vector <char> forbiden = {'=', '8'};
            std::vector <char> allowed = {' ', 'o'};
            if (nbApple == 0)
                resetGame(Arc::win);
            switch (direction)
            {
                case west: return goWest(forbiden, allowed);
                case east: return goEast(forbiden, allowed);
                case north: return goNorth(forbiden, allowed);
                case south: return goSouth(forbiden, allowed);
                default: return info;
            }
        }
        return info;
    }

    void Nibbler::resetGame(Arc::situation situation)
    {
        if (situation == lose) {
            info.map.val = {
            "##############################",
            "#                            #",
            "# #### # #### ## #### # #### #",
            "#      #      ##      #      #",
            "# #### # #### ## #### # #### #",
            "# #                        # #",
            "# #  ###  ##########  ###  # #",
            "#    #                  #    #",
            "##   #  # ########## #  #   ##",
            "##      #            #      ##",
            "##   #  # ########## #   #  ##",
            "#    #                   #   #",
            "# #  ###  ##########  #### # #",
            "# #                        # #",   
            "# #### # #### ## #### # #### #",
            "#      #      ##      #      #",
            "# #### # #### ## #### # #### #",
            "#            <==8            #",
            "##############################"
            };
            setHighestScore(info.score.val);
            info.score.val = 0;
            direction = Arc::west;
            info.pos_player = {17,   13};
            body = {std::make_pair(17,13),std::make_pair(17,14),std::make_pair(17,15),std::make_pair(17,16)};
            info.timer.val = 600;
        } else {
            info.score.val += 100;
            info.timer.val += 600;
        }
        spawnApples();
        nbApple = 10;
    }

    int Nibbler::handleKeyPress(Arc::Keys c)
    {
        switch (c) {
            case (Z): 
                if (direction != Arc::direction::south && info.map.val[info.pos_player.first - 1][info.pos_player.second] != '#') {
                    direction = Arc::direction::north;
                }
                 return 0;
            case (S): 
                if (direction != Arc::direction::north && info.map.val[info.pos_player.first + 1][info.pos_player.second] != '#') {
                    direction = Arc::direction::south;
                }
                return 0;
            case (Q): 
                if (direction != Arc::direction::east && info.map.val[info.pos_player.first][info.pos_player.second - 1] != '#') {
                    direction = Arc::direction::west;
                }
                return 0;
            case (D): 
                if (direction != Arc::direction::west && info.map.val[info.pos_player.first][info.pos_player.second + 1] != '#') {
                    direction = Arc::direction::east;
                }
                return 0;
            case (UP): return -1;
            case (DOWN): return -1;
            case (LEFT): return -2;
            case (RIGHT): return -2;
            case (M): setHighestScore(info.score.val); return -3;
            case (ESC): setHighestScore(info.score.val); return -4;
            case (R): setHighestScore(info.score.val) ;return -5;
            default: return 0;
        }
        return Keys::NONE;
    }

    const std::string Nibbler::name = "Nibbler";

    const std::string &Nibbler::getName() const
    {
        return name;
    }

    void Nibbler::setHighestScore(std::size_t best_score)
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