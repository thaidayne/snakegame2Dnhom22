#include <SFML/Graphics.hpp>
#include "GameManager.h"

int main() {
    GameManager game;   // Tạo đối tượng quản lý game

    // Khi run() được gọi, nó sẽ tự động hiển thị menu trước
    game.run();

    return 0;
}