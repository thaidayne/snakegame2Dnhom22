#ifndef SOUNDMANAGER_H
#define SOUNDMANAGER_H

#include <SFML/Audio.hpp>

class SoundManager {
private:
    sf::SoundBuffer eatBuffer;
    sf::SoundBuffer gameOverBuffer;
    sf::Sound eatSound;
    sf::Sound gameOverSound;

public:
    SoundManager();         // constructor
    void playEat();         // phát âm thanh khi ăn
    void playGameOver();    // phát âm thanh khi thua
};

#endif
