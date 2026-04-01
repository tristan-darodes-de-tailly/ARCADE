/*
** EPITECH PROJECT, 2024
** Arcade
** File description:
** IDISPLAYMODULE_HPP_
*/

#ifndef IDISPLAYMODULE_HPP_
    #define IDISPLAYMODULE_HPP_

    #include <string>
    #include <utility>
    #include <vector>
    #include "Keys.hpp"
    #include "Share.hpp"
    #include "InfoGame.hpp"

namespace Arc {
    class IDisplayModule {
        public :
            virtual ~IDisplayModule() = default;
            virtual void init(Arc::InfoGame info) = 0;
            virtual void display(Arc::InfoGame info) = 0;
            virtual Arc::Keys getKeyPress() = 0;
            virtual void stop() = 0;
            virtual const std :: string &getName() const = 0;
    };
};

#endif