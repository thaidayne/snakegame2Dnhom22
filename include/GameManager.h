#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include "Menu.h"
#include "GameOverMenu.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>     // ✅ Thêm thư viện âm thanh
#include "Snake.h"
#include "Food.h"
#include "SoundManager.h"

// ===============================
//  LỚP QUẢN LÝ TOÀN BỘ TRÒ CHƠI
// ===============================
class GameManager {
private:
    sf::RenderWindow window;   // Cửa sổ game
    Snake snake;               // Đối tượng rắn
    Food food;                 // Đối tượng thức ăn
    int score;                 // Điểm số hiện tại

    // --- Hiển thị điểm ---
    sf::Font font;             
    sf::Text scoreText;        

    // --- Quản lý âm thanh ---
    SoundManager soundManager;

    // ✅ Nhạc nền
    sf::Music backgroundMusic;

    // --- Ảnh nền trò chơi ---
    sf::Texture backgroundTexture;  
    sf::Sprite backgroundSprite;    

    // --- Các hàm xử lý nội bộ ---
    void handleInput();     // Xử lý phím bấm
    void update();          // Cập nhật trạng thái game
    void render();          // Vẽ toàn bộ đối tượng
    void resetGame();       // Reset game khi thua
    void showMenu();        // Hiển thị menu chính
    void handleGameOver();  // Màn hình Game Over

public:
    GameManager();  // Hàm khởi tạo
    void run();     // Vòng lặp chính của game
};

#endif