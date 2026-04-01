/*
** EPITECH PROJECT, 2024
** Arcade
** File description:
** SHARE
*/

#ifndef SHARE_HPP_
    #define SHARE_HPP_

    #include <string>
    #include <utility>
    #include <vector>
    // #include "Arcade.hpp"

namespace Arc {
    class Share {
        public :
            Share(char valc, std::pair<std::size_t, std::size_t> valfrontclr, std::string path, std::pair<std::size_t, std::size_t> size,
            std::pair<std::size_t, std::pair<std::size_t, std::size_t>> color_rgb) :
            c(valc), ncurseclr(valfrontclr), image_path(path), image_size(size), rgb(color_rgb) {};
            ~Share() = default;
            char c;
            std::pair<std::size_t, std::size_t> ncurseclr;
            std::string image_path;
            std::pair<std::size_t, std::size_t> image_size;
            std::pair<std::size_t, std::pair<std::size_t, std::size_t>> rgb;
    };
}

#endif /* !ASSETS_HPP_ */
