//
// Created by jgrimm4 on 11/29/2024.
//

#include "Entity.h"
#include <SFML/Audio.hpp>

#ifndef BULLET_H
#define BULLET_H

class bullet : public Entity // bullet is a derived class of Entity
{
public:

    SoundBuffer buffer; // buffer for the bullet sounds
    Sound sound; // sound for the bullet sounds

    bullet(); // bullet constructor just sets the name string to bullet so we know what it is

    void update(); // bullets defintion of the virtual update function from Entity

    ~bullet();
};

#endif //BULLET_H
