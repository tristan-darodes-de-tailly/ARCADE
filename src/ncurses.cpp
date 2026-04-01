/*
** EPITECH PROJECT, 2024
** Arcade
** File description:
** ncurses
*/

#include "ncurses.hpp"


namespace Arc {

    extern "C" IDisplayModule* createGraph()
    {
        return new ncurses();
    }

    ncurses::ncurses() {}

    ncurses::~ncurses() {}

    void ncurses::init(Arc::InfoGame info)
    {
        initscr();
        cbreak();
        nodelay(stdscr, TRUE);
        noecho();
        curs_set(false);
        keypad(stdscr, TRUE);
    }

    void ncurses::display(Arc::InfoGame info)
    {
        clear();    
        start_color();
        for (std::size_t x = 0; x != info.assets_dico.size() ; x++) {
            init_pair(x + 1, info.assets_dico[x].ncurseclr.first , info.assets_dico[x].ncurseclr.second);
        }

        mvprintw(info.score.pos.first, info.score.pos.second,"Score : %ld ",info.score.val);
        mvprintw(info.timer.pos.first, info.timer.pos.second,"Timer : %ld ",info.timer.val / 10);
        mvprintw(info.highest_score.pos.first, info.highest_score.pos.second,"Highest score : %ld ",info.highest_score.val);
        for (std::size_t x = 0; x != info.map.val.size(); x++) {
            for (std::size_t y = 0; y != info.map.val[x].size() ; y++) {
                for (std::size_t color = 0; color != info.assets_dico.size(); color++) {
                    if (info.map.val[x][y] == info.assets_dico[color].c) {
                        attron(COLOR_PAIR(color + 1));
                    }
                }
                mvprintw(x + info.map.pos.first, y + info.map.pos.second,"%c", info.map.val[x][y]);
                for (std::size_t color = 0; color != info.assets_dico.size(); color++)
                    attroff(COLOR_PAIR(color + 1));   
            }
            printw("\n");
        }
        refresh();
    }

    Arc::Keys ncurses::getKeyPress()
    {
        int c = getch();
        if (c >= 'a' && c <= 'z') {
            return (Arc::Keys)(Arc::Keys::A + (c - 'a'));
        }
        switch (c) {
            case 27: return Arc::Keys::ESC;
            case 10: return Arc::Keys::ENTER;
            case KEY_UP: return Arc::Keys::UP;
            case KEY_DOWN: return Arc::Keys::DOWN;
            case KEY_LEFT: return Arc::Keys::LEFT;
            case KEY_RIGHT: return Arc::Keys::RIGHT;
            case ' ': return Arc::Keys::SPACE;
            default: return Arc::Keys::NONE;
        }
    }

    void ncurses::stop()
    {
        endwin();
    }

    const std::string ncurses::name = "ncurses";

    const std::string &ncurses::getName() const
    {
        return name;
    }
}