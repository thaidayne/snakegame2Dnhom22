#include "Menu.h"              
#include <iostream>            
#include <fstream>             

// ==========================
// HÀM KHỞI TẠO MENU CHÍNH
// ==========================
Menu::Menu(float width, float height) {
    // --- Nạp font chữ ---
    if (!font.loadFromFile("assets/fonts/arial.ttf")) {            // Thử tải font từ thư mục assets
        std::cout << "Không tìm thấy font tại assets/fonts/arial.ttf!\n";
    }

    // --- Nạp ảnh nền ---
    if (!backgroundTexture.loadFromFile("assets/images/menu_bg.jpg")) {  // Tải ảnh nền menu
        std::cout << "Không thể tải ảnh nền tại assets/images/menu_bg.jpg!\n";
    } else {
        backgroundSprite.setTexture(backgroundTexture);                 // Gán texture cho sprite nền

        // Tự động co ảnh nền vừa với khung cửa sổ
        sf::Vector2u textureSize = backgroundTexture.getSize();         // Lấy kích thước ảnh gốc
        backgroundSprite.setScale(
            width / (float)textureSize.x,                               // Tính tỉ lệ ngang
            height / (float)textureSize.y                               // Tính tỉ lệ dọc
        );

        // Làm nền hơi mờ để chữ nổi bật (Alpha = 220 / 255)
        backgroundSprite.setColor(sf::Color(255, 255, 255, 220));
    }

    // --- Tiêu đề "Snake Game" ---
    title.setFont(font);
    title.setString("Snake Game");              // Nội dung chữ
    title.setCharacterSize(72);                 // Cỡ chữ lớn
    title.setFillColor(sf::Color(255, 100, 100)); // Màu hồng đỏ
    title.setStyle(sf::Text::Bold);             // Chữ đậm
    title.setPosition(width / 2 - 220, 100);    // Căn giữa trên cùng màn hình

    // --- Mục 1: Play ---
    menu[0].setFont(font);
    menu[0].setCharacterSize(42);
    menu[0].setFillColor(sf::Color::Red);       // Mục đầu tiên được chọn → màu đỏ
    menu[0].setString("Play");
    menu[0].setPosition(width / 2 - 50, height / (MAX_NUMBER_OF_ITEMS + 1) * 1.5f);
    // height / (n+1)*1.5 → Chia đều khoảng cách các mục

    // --- Mục 2: High Score ---
    menu[1].setFont(font);
    menu[1].setCharacterSize(42);
    menu[1].setFillColor(sf::Color::White);
    menu[1].setString("High Score: 0");        // Hiển thị điểm mặc định = 0
    menu[1].setPosition(width / 2 - 130, height / (MAX_NUMBER_OF_ITEMS + 1) * 2.2f);

    // --- Mục 3: Exit ---
    menu[2].setFont(font);
    menu[2].setCharacterSize(42);
    menu[2].setFillColor(sf::Color::White);
    menu[2].setString("Exit");
    menu[2].setPosition(width / 2 - 40, height / (MAX_NUMBER_OF_ITEMS + 1) * 3.0f);

    selectedItemIndex = 0; // Mặc định chọn dòng đầu tiên ("Play")

    // --- Đọc điểm cao từ file ---
    std::ifstream file("highscore.txt");  // Mở file highscore.txt trong thư mục gốc
    if (file.is_open()) {
        file >> highScore;                                    // Đọc giá trị điểm cao
        file.close();
        menu[1].setString("High Score: " + std::to_string(highScore)); // Cập nhật text hiển thị
    }
}

// ==========================
// VẼ MENU LÊN MÀN HÌNH
// ==========================
void Menu::draw(sf::RenderWindow &window) {
    // --- Vẽ ảnh nền ---
    window.draw(backgroundSprite);

    // --- Vẽ tiêu đề và các mục lựa chọn ---
    window.draw(title);
    for (int i = 0; i < MAX_NUMBER_OF_ITEMS; i++) {
        window.draw(menu[i]);  // Vẽ từng mục trong mảng menu[]
    }
}

// ==========================
// DI CHUYỂN MỤC CHỌN LÊN
// ==========================
void Menu::MoveUp() {
    if (selectedItemIndex - 1 >= 0) {              // Nếu chưa ở mục đầu tiên
        menu[selectedItemIndex].setFillColor(sf::Color::White); // Trả lại màu trắng cho mục cũ
        menu[selectedItemIndex].setCharacterSize(42);            // Cỡ chữ nhỏ lại
        selectedItemIndex--;                                    // Di chuyển lên một dòng
        menu[selectedItemIndex].setFillColor(sf::Color::Red);   // Mục mới chọn = đỏ
        menu[selectedItemIndex].setCharacterSize(48);           // Chữ to hơn để nổi bật
    }
}

// ==========================
// DI CHUYỂN MỤC CHỌN XUỐNG
// ==========================
void Menu::MoveDown() {
    if (selectedItemIndex + 1 < MAX_NUMBER_OF_ITEMS) {           // Nếu chưa tới mục cuối
        menu[selectedItemIndex].setFillColor(sf::Color::White);
        menu[selectedItemIndex].setCharacterSize(42);
        selectedItemIndex++;                                    // Di chuyển xuống 1 dòng
        menu[selectedItemIndex].setFillColor(sf::Color::Red);
        menu[selectedItemIndex].setCharacterSize(48);
    }
}

// ==========================
// CẬP NHẬT ĐIỂM CAO HIỂN THỊ
// ==========================
void Menu::setHighScore(int score) {
    highScore = score; // Gán điểm mới
    menu[1].setString("High Score: " + std::to_string(highScore)); // Cập nhật lại dòng "High Score"
}
