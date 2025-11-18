#include "Food.h"         
#include <cstdlib>        
#include <iostream>       


// ==========================
// 🟢 Hàm khởi tạo (Constructor)
// ==========================
Food::Food() {
    // Thử tải ảnh texture của thức ăn từ thư mục assets/textures/
    if (!texture.loadFromFile("assets/textures/food.png")) {
        std::cout << "Không thể tải hình assets/textures/food.png!" << std::endl;
    }

    sprite.setTexture(texture);     // Gán texture vừa tải cho sprite (hình vẽ)
    sprite.setScale(1.0f, 1.0f);    // Giữ nguyên kích thước gốc của ảnh (tỷ lệ 1:1)
    respawn();                      // Gọi hàm respawn() để đặt vị trí ngẫu nhiên ban đầu cho thức ăn
}


// ==========================
// 🟢 Hàm sinh lại vị trí thức ăn
// ==========================
void Food::respawn() {
    const int blockSize = 32;      // Mỗi ô vuông của game là 32x32 pixel (giống blockSize của Snake)
    const int maxCols = 800 / 32;  // Số cột tối đa nếu cửa sổ game rộng 800px
    const int maxRows = 600 / 32;  // Số hàng tối đa nếu cửa sổ game cao 600px

    // Sinh tọa độ ngẫu nhiên theo ô vuông (đảm bảo nằm trong khung chơi)
    int x = (std::rand() % maxCols) * blockSize;   // Vị trí x ngẫu nhiên
    int y = (std::rand() % maxRows) * blockSize;   // Vị trí y ngẫu nhiên

    // Lưu lại vị trí mới (dạng float, vì SFML dùng Vector2f)
    position = sf::Vector2f(static_cast<float>(x), static_cast<float>(y));

    // Đặt sprite (hình thức ăn) đến vị trí mới
    sprite.setPosition(position);
}


// ==========================
// 🟢 Lấy vị trí hiện tại của thức ăn
// ==========================
sf::Vector2f Food::getPosition() {
    return position;   // Trả về vị trí hiện tại (dùng để kiểm tra va chạm với rắn)
}


// ==========================
// 🟢 Lấy sprite (hình ảnh) của thức ăn
// ==========================
sf::Sprite& Food::getShape() {
    return sprite;     // Trả về sprite để lớp Game có thể vẽ nó lên màn hình (window.draw(food.getShape()))
}