#include "GameOverMenu.h"   
#include <iostream>         

// =======================
//  HÀM KHỞI TẠO GAME OVER MENU
// =======================
GameOverMenu::GameOverMenu(float width, float height, int score, int highScore) {
    // --- Nạp font ---
    if (!font.loadFromFile("assets/fonts/arial.ttf")) {      // Tải font từ file
        std::cout << "Không tìm thấy font tại assets/fonts/arial.ttf!\n";
    }

    // --- Nạp background ---
    if (!backgroundTexture.loadFromFile("assets/images/menu_bg.jpg")) { // Ảnh nền menu
        std::cout << "Không tìm thấy ảnh nền tại assets/images/menu_bg.jpg!\n";
    }
    backgroundSprite.setTexture(backgroundTexture);          // Gán texture cho sprite nền

    // --- Căn chỉnh ảnh nền cho vừa khung cửa sổ ---
    float scaleX = width / backgroundTexture.getSize().x;     // Tỉ lệ co theo chiều ngang
    float scaleY = height / backgroundTexture.getSize().y;    // Tỉ lệ co theo chiều dọc
    backgroundSprite.setScale(scaleX, scaleY);                // Co giãn ảnh nền cho vừa cửa sổ

    // --- Tiêu đề "GAME OVER" ---
    title.setFont(font);                        // Gán font
    title.setString("GAME OVER");               // Nội dung chữ
    title.setCharacterSize(60);                 // Kích thước chữ lớn
    title.setFillColor(sf::Color::Red);         // Màu đỏ để nổi bật
    title.setPosition(width / 2 - 180, height / 4); // Đặt giữa màn hình (tính toán xấp xỉ)

    // --- Hiển thị điểm và điểm cao ---
    scoreText.setFont(font);                    // Font chữ
    scoreText.setCharacterSize(30);             // Cỡ chữ trung bình
    scoreText.setFillColor(sf::Color::White);   // Màu trắng
    // Ghép chuỗi hiển thị: "Score: 120   High Score: 300"
    scoreText.setString("Score: " + std::to_string(score) +
                        "   High Score: " + std::to_string(highScore));
    scoreText.setPosition(width / 2 - 200, height / 2.5f); // Căn giữa gần phần trên

    // --- Mục menu: Retry ---
    menu[0].setFont(font);
    menu[0].setFillColor(sf::Color::Red);       // Màu đỏ để đánh dấu mục đang chọn
    menu[0].setString("Retry");                 // Văn bản hiển thị
    menu[0].setPosition(width / 2 - 50, height / 1.8f); // Vị trí trên màn hình

    // --- Mục menu: Exit ---
    menu[1].setFont(font);
    menu[1].setFillColor(sf::Color::White);     // Mục chưa được chọn có màu trắng
    menu[1].setString("Exit");                  // Văn bản hiển thị
    menu[1].setPosition(width / 2 - 40, height / 1.55f);

    selectedItemIndex = 0;                      // Chỉ số mục đang chọn (0 = Retry)
}

// =======================
//  VẼ MÀN HÌNH GAME OVER
// =======================
void GameOverMenu::draw(sf::RenderWindow &window) {
    // --- Vẽ background ---
    window.draw(backgroundSprite);

    // --- Vẽ lớp phủ mờ phía trên để nổi bật chữ ---
    sf::RectangleShape overlay(sf::Vector2f(window.getSize().x, window.getSize().y));
    overlay.setFillColor(sf::Color(0, 0, 0, 120));  // (R,G,B,A) – A=120 => độ mờ 50%
    window.draw(overlay);

    // --- Vẽ chữ GAME OVER và điểm ---
    window.draw(title);
    window.draw(scoreText);

    // --- Vẽ các mục menu (Retry / Exit) ---
    for (int i = 0; i < GAMEOVER_ITEMS; i++)
        window.draw(menu[i]);
}

// =======================
//  DI CHUYỂN CON TRỎ MENU LÊN
// =======================
void GameOverMenu::MoveUp() {
    // Nếu không phải đang ở trên cùng thì cho phép di chuyển lên
    if (selectedItemIndex - 1 >= 0) {
        menu[selectedItemIndex].setFillColor(sf::Color::White); // Đặt lại màu cũ
        selectedItemIndex--;                                    // Giảm chỉ số (lên trên)
        menu[selectedItemIndex].setFillColor(sf::Color::Red);   // Mục mới chọn = đỏ
    }
}

// =======================
//  DI CHUYỂN CON TRỎ MENU XUỐNG
// =======================
void GameOverMenu::MoveDown() {
    // Nếu chưa đến mục cuối thì cho phép di chuyển xuống
    if (selectedItemIndex + 1 < GAMEOVER_ITEMS) {
        menu[selectedItemIndex].setFillColor(sf::Color::White); // Đặt lại màu cũ
        selectedItemIndex++;                                    // Tăng chỉ số (xuống dưới)
        menu[selectedItemIndex].setFillColor(sf::Color::Red);   // Mục mới chọn = đỏ
    }
}
