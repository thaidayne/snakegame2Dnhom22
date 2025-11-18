#pragma once
#include <SFML/Graphics.hpp>

#define GAMEOVER_ITEMS 2

class GameOverMenu {
public:
    GameOverMenu(float width, float height, int score, int highScore);
    void draw(sf::RenderWindow &window);
    void MoveUp();
    void MoveDown();
    int GetPressedItem() const { return selectedItemIndex; }

private:
    int selectedItemIndex;
    sf::Font font;
    sf::Text title;
    sf::Text scoreText;
    sf::Text menu[GAMEOVER_ITEMS];

    // --- Thêm hai dòng này ---
    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;
};

    