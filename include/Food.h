#ifndef FOOD_H
#define FOOD_H

#include <SFML/Graphics.hpp>

class Food {
private:
    sf::Texture texture;
    sf::Sprite sprite;
    sf::Vector2f position;

public:
    Food();
    void respawn();                     // Sinh lại vị trí ngẫu nhiên
    sf::Vector2f getPosition();         // Lấy vị trí hiện tại
    sf::Sprite& getShape();             // Trả về sprite theo tham chiếu
};

#endif
