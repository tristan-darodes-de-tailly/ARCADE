/*
** EPITECH PROJECT, 2024
** Arcade
** File description:
** InfoGame
*/

#ifndef INFOGAME_HPP_
#define INFOGAME_HPP_

    #include "Share.hpp"

namespace Arc {

    template<typename T> class GameStat {
        public :
            GameStat() {};
            ~GameStat() = default;
            T val;
            std::pair<std::size_t, std::size_t> pos;
    };
    
    class InfoGame {
        public :
            InfoGame() {};
            InfoGame(std::vector<Arc::Share> dico, GameStat<std::vector<std::string>> valmap, std::pair<std::size_t, std::size_t> pplayer, GameStat<std::size_t> valscore,
            GameStat<std::size_t> valhighest_score, std::pair<std::size_t, std::size_t> size_win, std::string text, GameStat<std::size_t> valtimer):
            assets_dico(dico), map(valmap), pos_player(pplayer), score(valscore), highest_score(valhighest_score), window_size(size_win), font(text), timer(valtimer) {};
            ~InfoGame() = default;
            std::vector<Arc::Share> assets_dico;
            GameStat<std::vector<std::string>> map;
            std::pair<std::size_t, std::size_t> pos_player;
            GameStat<std::size_t> score;
            GameStat<std::size_t> highest_score;
            std::pair<std::size_t, std::size_t> window_size;
            std::string font;
            GameStat<std::size_t> timer;
        };
}

#endif /* !INFOGAME_HPP_ */
