#include "GameManager.h"          
#include "GameOverMenu.h"         
#include <iostream>               
#include <fstream>                
#include <filesystem>            
#include <cmath>    
              
// =======================
//  HÀM KHỞI TẠO
// =======================
GameManager::GameManager()
    : window(sf::VideoMode(800, 600), "Snake Game"), // Tạo cửa sổ 800x600
      score(0), snake(), food()                      // Gán giá trị mặc định ban đầu
{
    window.setFramerateLimit(10); // Giới hạn tốc độ khung hình (10 FPS → tốc độ rắn)

    // --- Tải font ---
    if (!font.loadFromFile("assets/fonts/arial.ttf")) {
        std::cout << "Không thể tải font tại assets/fonts/arial.ttf!\n";
    }

    // --- Thiết lập chữ hiển thị điểm ---
    scoreText.setFont(font);
    scoreText.setCharacterSize(24);            // Kích thước chữ
    scoreText.setFillColor(sf::Color::White);  // Màu trắng
    scoreText.setPosition(10, 10);             // Góc trên trái màn hình

    // ✅ Tải ảnh nền game
    if (!backgroundTexture.loadFromFile("assets/images/game_bg.jpg")) {
        std::cout << "Không thể tải background game!\n";
    } else {
        backgroundSprite.setTexture(backgroundTexture);

        // Scale ảnh nền cho vừa với cửa sổ game
        sf::Vector2u texSize = backgroundTexture.getSize(); // Kích thước ảnh
        sf::Vector2u winSize = window.getSize();            // Kích thước cửa sổ
        backgroundSprite.setScale(
            static_cast<float>(winSize.x) / texSize.x,      // Tỉ lệ ngang
            static_cast<float>(winSize.y) / texSize.y       // Tỉ lệ dọc
        );
    }

    // ✅ Phát nhạc nền
    if (!backgroundMusic.openFromFile("assets/sounds/background.ogg")) {
        std::cout << "Không thể tải nhạc nền!\n";
    } else {
        backgroundMusic.setLoop(true);   // Lặp vô hạn
        backgroundMusic.setVolume(50);   // Âm lượng 50%
        backgroundMusic.play();          // Bắt đầu phát
    }
}

// =======================
//  HIỂN THỊ MENU
// =======================
void GameManager::showMenu() {
    namespace fs = std::filesystem;
    std::string highscorePath = "assets/highscore.txt"; // File lưu điểm cao

    // Nếu file chưa tồn tại thì tạo file mới
    if (!fs::exists(highscorePath)) {
        std::ofstream createFile(highscorePath);
        createFile << 0;
        createFile.close();
    }

    // --- Đọc high score từ file ---
    int hs = 0;
    std::ifstream file(highscorePath);
    if (file.is_open()) {
        file >> hs;
        file.close();
    }

    Menu menu(window.getSize().x, window.getSize().y); // Tạo menu chính
    menu.setHighScore(hs);                             // Gán điểm cao vào menu

    bool inMenu = true;

    // --- Vòng lặp hiển thị menu ---
    while (inMenu && window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyReleased) {
                // Di chuyển trong menu bằng phím ↑ ↓
                if (event.key.code == sf::Keyboard::Up)
                    menu.MoveUp();
                else if (event.key.code == sf::Keyboard::Down)
                    menu.MoveDown();
                else if (event.key.code == sf::Keyboard::Enter) {
                    int selected = menu.GetPressedItem(); // Lấy mục được chọn

                    if (selected == 0) {       // PLAY
                        inMenu = false;        // Thoát menu → vào game
                    } 
                    else if (selected == 1) {  // HIGH SCORE
                        std::cout << "🏆 High Score: " << hs << "\n";
                    } 
                    else if (selected == 2) {  // EXIT
                        backgroundMusic.stop();
                        window.close();
                        return;
                    }
                }
            }
        }

        // --- Vẽ menu ---
        window.clear(sf::Color(25, 25, 25)); // Màu nền tối
        menu.draw(window);                   // Vẽ các mục menu
        window.display();                    // Cập nhật hiển thị
    }
}

// =======================
//  VÒNG LẶP CHÍNH
// =======================
void GameManager::run() {
    showMenu(); // Hiển thị menu trước khi vào game

    // --- Vòng lặp chính của game ---
    while (window.isOpen()) {
        handleInput(); // Nhận phím
        update();      // Cập nhật logic
        render();      // Vẽ khung hình
    }

    backgroundMusic.stop(); // Tắt nhạc khi thoát game
}

// =======================
//  XỬ LÝ PHÍM BẤM
// =======================
void GameManager::handleInput() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            backgroundMusic.stop();
            window.close();
        }
    }

    static bool inputHandled = false; // Chống xử lý nhiều lần cho 1 phím bấm

    // Nếu chưa xử lý phím nào
    if (!inputHandled) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
            snake.changeDirection(Direction::UP);
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
            snake.changeDirection(Direction::DOWN);
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
            snake.changeDirection(Direction::LEFT);
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
            snake.changeDirection(Direction::RIGHT);

        inputHandled = true; // Đã xử lý xong 1 lần nhấn
    }

    // Reset trạng thái phím sau 90ms
    static sf::Clock resetClock;
    if (resetClock.getElapsedTime().asMilliseconds() > 90) {
        inputHandled = false;
        resetClock.restart();
    }
}

// =======================
//  CẬP NHẬT GAME
// =======================
void GameManager::update() {
    bool growFlag = false;                     // Biến cờ: rắn có ăn mồi không
    sf::Vector2f nextPos = snake.getNextHeadPosition(); // Tọa độ đầu rắn sắp tới
    sf::Vector2f foodPos = food.getPosition();          // Tọa độ mồi
    float blockSize = 20.f;                    // Kích thước mỗi ô

    // --- Kiểm tra rắn ăn mồi ---
    if (std::fabs(nextPos.x - foodPos.x) < blockSize &&
        std::fabs(nextPos.y - foodPos.y) < blockSize) {
        growFlag = true;       // Cho phép rắn dài ra
        score += 10;           // +10 điểm
        food.respawn();        // Sinh mồi mới
        soundManager.playEat();// Âm thanh ăn mồi
    }

    // --- Di chuyển rắn ---
    snake.move(growFlag);

    // --- Kiểm tra rắn chết ---
    if (snake.isDead()) {
        soundManager.playGameOver();       // Âm thanh thua
        sf::sleep(sf::milliseconds(300));  // Tạm dừng 0.3s
        handleGameOver();                  // Hiện menu Game Over
    }

    // --- Cập nhật điểm ---
    scoreText.setString("Score: " + std::to_string(score));
}

// =======================
//  VẼ TOÀN BỘ GAME
// =======================
void GameManager::render() {
    window.clear();                        // Xóa khung hình cũ
    window.draw(backgroundSprite);         // ✅ Vẽ ảnh nền
    window.draw(food.getShape());          // Vẽ mồi
    snake.draw(window);                    // Vẽ rắn
    window.draw(scoreText);                // Vẽ điểm
    window.display();                      // Cập nhật hiển thị
}

// =======================
//  MÀN HÌNH GAME OVER
// =======================
void GameManager::handleGameOver() {
    std::string highscorePath = "assets/highscore.txt";

    // --- Đọc highscore ---
    int highScore = 0;
    std::ifstream file(highscorePath);
    if (file.is_open()) {
        file >> highScore;
        file.close();
    }

    // --- Lưu highscore mới nếu điểm cao hơn ---
    if (score > highScore) {
        std::ofstream out(highscorePath);
        out << score;
        out.close();
        highScore = score;
        std::cout << "🎉 New High Score: " << score << "!\n";
    }

    // --- Hiển thị menu Game Over ---
    GameOverMenu gameOverMenu(window.getSize().x, window.getSize().y, score, highScore);
    bool inGameOver = true;

    // Lớp phủ mờ nền
    sf::RectangleShape overlay(sf::Vector2f(window.getSize().x, window.getSize().y));
    overlay.setFillColor(sf::Color(0, 0, 0, 160));

    while (inGameOver && window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                backgroundMusic.stop();
                window.close();
            }

            if (event.type == sf::Event::KeyReleased) {
                if (event.key.code == sf::Keyboard::Up)
                    gameOverMenu.MoveUp();
                else if (event.key.code == sf::Keyboard::Down)
                    gameOverMenu.MoveDown();
                else if (event.key.code == sf::Keyboard::Enter) {
                    int selected = gameOverMenu.GetPressedItem();

                    if (selected == 0) { // Retry
                        resetGame();     // Reset lại dữ liệu
                        return;          // Quay lại game
                    } else if (selected == 1) { // Exit
                        backgroundMusic.stop();
                        window.close();
                        return;
                    }
                }
            }
        }

        // --- Vẽ giao diện Game Over ---
        window.clear(sf::Color::Black);
        window.draw(overlay);
        gameOverMenu.draw(window);
        window.display();
    }
}

// =======================
//  RESET GAME
// =======================
void GameManager::resetGame() {
    score = 0;        // Reset điểm
    snake.reset();    // Reset vị trí và độ dài rắn
    food.respawn();   // Tạo mồi mới
}
