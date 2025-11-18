#include "SoundManager.h"   
#include <iostream>          

// ==========================
// HÀM KHỞI TẠO (Constructor)
// ==========================
SoundManager::SoundManager() {

    // --- Nạp âm thanh khi ăn mồi ---
    if (!eatBuffer.loadFromFile("assets/sounds/eat.wav")) {
        std::cout << "Failed to load eat.wav" << std::endl;   // Báo lỗi nếu không tìm thấy file
    }

    // --- Nạp âm thanh khi thua ---
    if (!gameOverBuffer.loadFromFile("assets/sounds/gameover.wav")) {
        std::cout << "Failed to load gameover.wav" << std::endl;
    }

    // --- Gán dữ liệu âm thanh vào đối tượng phát ---
    eatSound.setBuffer(eatBuffer);           // Kết nối sound buffer "ăn mồi" với đối tượng phát âm
    eatSound.setVolume(100);                 // Đặt âm lượng tối đa (0–100)

    gameOverSound.setBuffer(gameOverBuffer); // Kết nối sound buffer "game over"
    gameOverSound.setVolume(100);            // Đặt âm lượng tối đa
}

// ==========================
// PHÁT ÂM THANH ĂN MỒI
// ==========================
void SoundManager::playEat() {
    eatSound.play();   // Phát tiếng ăn mồi
}

// ==========================
// PHÁT ÂM THANH GAME OVER
// ==========================
void SoundManager::playGameOver() {
    gameOverSound.play();   // Phát tiếng khi thua
}
