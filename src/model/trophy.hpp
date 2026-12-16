#pragma once

#ifndef TROPHY_H
#define TROPHY_H

#include <SFML/Graphics.hpp>

class Trophy {
   public:
    explicit Trophy(sf::Font& font);

    void init();
    void draw(sf::RenderTarget& window, const sf::String& value, float left, float top, bool midWidthScreen = false);

   private:
    sf::Texture texture;
    sf::Sprite sprite;
    sf::Text text;
    bool loaded = false;
};

#endif
