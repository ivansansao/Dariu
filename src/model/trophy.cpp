#include "trophy.hpp"

#include <iostream>

Trophy::Trophy(sf::Font& font) : sprite(texture), text(font) {}

void Trophy::init() {
    loaded = texture.loadFromFile("./src/asset/image/dariu/trofeu.png");
    if (loaded) {
        sprite.setTexture(texture, true);
        sprite.setScale({0.5f, 0.5f});
    } else {
        std::cerr << "Could not load trophy image: ./src/asset/image/dariu/trofeu.png" << std::endl;
    }
}

void Trophy::draw(sf::RenderTarget& window, const sf::String& value, float left, float top, bool midWidthScreen) {
    // SPRITE DARIU GOLD TROFHY
    if (loaded) {
        if (midWidthScreen) {
            left = (window.getSize().x / 4) - (sprite.getGlobalBounds().size.x / 2);
        }

        sprite.setPosition({left, top});
        window.draw(sprite);
    }

    // LABEL

    const sf::String label = L"Troféu Zerador do Dariu";

    const float trophyHalfWidth = sprite.getGlobalBounds().size.x / 2;

    text.setCharacterSize(16);
    text.setString(label);
    const float labelHalfWidth = text.getLocalBounds().size.x / 2;

    text.setString(value);
    const float valueHalfWidth = text.getLocalBounds().size.x / 2;

    text.setFillColor(sf::Color::White);
    text.setString(label);
    text.setPosition({left + trophyHalfWidth - labelHalfWidth, top + 180});
    window.draw(text);

    // VALUE

    text.setFillColor(sf::Color::Yellow);
    text.setString(value);
    text.setPosition({left + trophyHalfWidth - valueHalfWidth, top + 200});
    window.draw(text);
    text.setFillColor(sf::Color::White);
}
