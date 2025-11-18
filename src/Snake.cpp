#include "Snake.h"          
#include <iostream>         
#include <cmath>           

// ==========================
// HÀM KHỞI TẠO SNAKE
// ==========================
Snake::Snake() {
    blockSize = 20.f;             // Mỗi ô thân rắn có kích thước 20 pixel
    dir = Direction::RIGHT;       // Hướng ban đầu là sang phải

    // --- Nạp texture cho đầu, thân, đuôi, và các khúc rẽ ---
    if (!headTexture.loadFromFile("assets/textures/snake_head.png"))
        std::cout << "Không thể tải snake_head.png\n";
    if (!bodyTexture.loadFromFile("assets/textures/snake_body.png"))
        std::cout << "Không thể tải snake_body.png\n";
    if (!tailTexture.loadFromFile("assets/textures/snake_tail.png"))
        std::cout << "Không thể tải snake_tail.png\n";
    if (!turnTextureCW.loadFromFile("assets/textures/snake_turn1.png"))
        std::cout << "Không thể tải snake_turn1.png\n";
    if (!turnTextureCCW.loadFromFile("assets/textures/snake_turn2.png"))
        std::cout << "Không thể tải snake_turn2.png\n";

    // Lưu kích thước texture (để scale cho đúng)
    texWidth = headTexture.getSize().x;
    texHeight = headTexture.getSize().y;

    reset();  // Gọi hàm khởi tạo lại vị trí rắn ban đầu
}

// ==========================
// HÀM RESET LẠI RẮN BAN ĐẦU
// ==========================
void Snake::reset() {
    body.clear();           // Xóa toàn bộ thân cũ
    dirHistory.clear();     // Xóa lịch sử hướng di chuyển
    dir = Direction::RIGHT; // Rắn bắt đầu đi sang phải

    // Tạo 3 khối thân ban đầu
    body.push_back({200.f, 200.f});   // Đầu
    body.push_back({180.f, 200.f});   // Thân
    body.push_back({160.f, 200.f});   // Đuôi

    // Hướng di chuyển ban đầu cho từng khúc
    dirHistory.push_back(dir);
    dirHistory.push_back(dir);
    dirHistory.push_back(dir);
}

// ==========================
// ĐỔI HƯỚNG RẮN
// ==========================
void Snake::changeDirection(Direction newDir) {
    // Ngăn đổi hướng ngược 180 độ (rắn không thể quay đầu ngay)
    if ((dir == Direction::UP && newDir == Direction::DOWN) ||
        (dir == Direction::DOWN && newDir == Direction::UP) ||
        (dir == Direction::LEFT && newDir == Direction::RIGHT) ||
        (dir == Direction::RIGHT && newDir == Direction::LEFT))
        return;

    dir = newDir;  // Cập nhật hướng mới
}

// ==========================
// TÍNH VỊ TRÍ TIẾP THEO CỦA ĐẦU RẮN
// ==========================
sf::Vector2f Snake::getNextHeadPosition() {
    sf::Vector2f newHead = body.front();  // Lấy vị trí đầu hiện tại
    switch (dir) {                        // Tính vị trí kế tiếp
        case Direction::UP: newHead.y -= blockSize; break;
        case Direction::DOWN: newHead.y += blockSize; break;
        case Direction::LEFT: newHead.x -= blockSize; break;
        case Direction::RIGHT: newHead.x += blockSize; break;
    }
    return newHead;
}

// ==========================
// DI CHUYỂN RẮN (và xử lý ăn mồi)
// ==========================
void Snake::move(bool growFlag) {
    sf::Vector2f newHead = getNextHeadPosition();  // Tính vị trí đầu mới
    body.push_front(newHead);                      // Thêm đầu mới vào đầu danh sách
    dirHistory.push_front(dir);                    // Ghi nhớ hướng của đầu mới

    // Nếu không ăn mồi → xóa đuôi
    if (!growFlag) {
        body.pop_back();                           // Xóa đoạn đuôi
        dirHistory.pop_back();                     // Xóa hướng của đuôi
    }
}

// ==========================
// KIỂM TRA RẮN ĂN MỒI CHƯA
// ==========================
bool Snake::checkCollision(sf::Vector2f foodPos) {
    sf::Vector2f headPos = body.front();    // Vị trí đầu rắn
    float dx = std::fabs(headPos.x - foodPos.x);  // Khoảng cách X
    float dy = std::fabs(headPos.y - foodPos.y);  // Khoảng cách Y
    return (dx < blockSize / 2 && dy < blockSize / 2);  // Nếu đầu rắn gần tâm mồi → trúng
}

// ==========================
// KIỂM TRA RẮN CHẾT CHƯA
// ==========================
bool Snake::isDead() {
    sf::Vector2f headPos = body.front();

    // Chết nếu chạm tường
    if (headPos.x < 0 || headPos.y < 0 || headPos.x >= 800 || headPos.y >= 600)
        return true;

    // Chết nếu tự cắn thân
    for (size_t i = 1; i < body.size(); ++i)
        if (body[i] == headPos)
            return true;

    return false;
}

// ==========================
// VẼ RẮN LÊN MÀN HÌNH
// ==========================
void Snake::draw(sf::RenderWindow &window) {
    for (size_t i = 0; i < body.size(); ++i) {
        sf::Sprite sprite;
        sprite.setScale(blockSize / texWidth, blockSize / texHeight);  // Scale theo blockSize
        sprite.setOrigin(texWidth / 2.f, texHeight / 2.f);             // Gốc giữa ảnh
        sprite.setPosition(body[i].x + blockSize / 2.f, body[i].y + blockSize / 2.f);

        float rotation = 0.f;

        // ==== VẼ ĐẦU ====
        if (i == 0) {
            sprite.setTexture(headTexture);
            switch (dirHistory[i]) {
                case Direction::UP: rotation = 270; break;
                case Direction::RIGHT: rotation = 0; break;
                case Direction::DOWN: rotation = 90; break;
                case Direction::LEFT: rotation = 180; break;
            }
        }

        // ==== VẼ ĐUÔI ====
        else if (i == body.size() - 1) {
            sprite.setTexture(tailTexture);
            switch (dirHistory[i - 1]) {           // Lấy hướng của khúc trước đuôi
                case Direction::UP: rotation = 270; break;
                case Direction::RIGHT: rotation = 0; break;
                case Direction::DOWN: rotation = 90; break;
                case Direction::LEFT: rotation = 180; break;
            }
        }

        // ==== VẼ THÂN / KHÚC RẼ ====
        else {
            Direction prev = dirHistory[i - 1];    // Hướng của khúc trước
            Direction next = dirHistory[i];        // Hướng của khúc sau

            if (prev != next) {                    // Nếu có sự thay đổi hướng → khúc rẽ
                bool clockwise = false;

                // Xác định rẽ theo chiều kim đồng hồ hay ngược lại
                if ((prev == Direction::UP && next == Direction::RIGHT) ||
                    (prev == Direction::RIGHT && next == Direction::DOWN) ||
                    (prev == Direction::DOWN && next == Direction::LEFT) ||
                    (prev == Direction::LEFT && next == Direction::UP))
                    clockwise = true;

                // Chọn texture phù hợp (rẽ trái / phải)
                sprite.setTexture(clockwise ? turnTextureCW : turnTextureCCW);

                // Xoay ảnh cho đúng góc rẽ
                if ((prev == Direction::UP && next == Direction::RIGHT) ||
                    (prev == Direction::RIGHT && next == Direction::UP))
                    rotation = 180; // ┐

                else if ((prev == Direction::RIGHT && next == Direction::DOWN) ||
                         (prev == Direction::DOWN && next == Direction::RIGHT))
                    rotation = 270; // ┘

                else if ((prev == Direction::DOWN && next == Direction::LEFT) ||
                         (prev == Direction::LEFT && next == Direction::DOWN))
                    rotation = 0;   // └

                else if ((prev == Direction::LEFT && next == Direction::UP) ||
                         (prev == Direction::UP && next == Direction::LEFT))
                    rotation = 90;  // ┌
            }
            else {
                // Nếu đi thẳng → dùng texture thân bình thường
                sprite.setTexture(bodyTexture);
                switch (next) {
                    case Direction::UP: rotation = 270; break;
                    case Direction::RIGHT: rotation = 0; break;
                    case Direction::DOWN: rotation = 90; break;
                    case Direction::LEFT: rotation = 180; break;
                }
            }
        }

        sprite.setRotation(rotation);   // Áp dụng góc xoay
        window.draw(sprite);            // Vẽ từng khúc rắn lên cửa sổ
    }
}
