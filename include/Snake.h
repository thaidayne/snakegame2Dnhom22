#pragma once
#include <SFML/Graphics.hpp>
#include <deque>

// Hướng di chuyển của rắn
enum class Direction { UP, DOWN, LEFT, RIGHT };

class Snake {
public:
    Snake();

    // Cập nhật trạng thái
    void reset();
    void changeDirection(Direction newDir);
    void move(bool growFlag);
    bool checkCollision(sf::Vector2f foodPos);
    bool isDead();
    void draw(sf::RenderWindow &window);

    // Lấy vị trí đầu rắn tiếp theo (trước khi di chuyển)
    sf::Vector2f getNextHeadPosition();

    // Lấy vị trí đầu hiện tại
    sf::Vector2f getHeadPosition() const { return body.front(); }

    // Kích thước 1 khối của rắn
    float getBlockSize() const { return blockSize; }

private:
    float blockSize;
    Direction dir;

    // Thân rắn
    std::deque<sf::Vector2f> body;
    std::deque<Direction> dirHistory;

    // Texture cho các phần của rắn
    sf::Texture headTexture;
    sf::Texture bodyTexture;
    sf::Texture tailTexture;

    // Hai loại texture rẽ (theo / ngược chiều kim)
    sf::Texture turnTextureCW;   // snake_turn1.png — thuận chiều kim đồng hồ
    sf::Texture turnTextureCCW;  // snake_turn2.png — ngược chiều kim đồng hồ

    // Kích thước texture (để scale)
    float texWidth;
    float texHeight;
};
