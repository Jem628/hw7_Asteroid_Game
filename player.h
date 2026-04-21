//
// Created by jgrimm4 on 11/29/2024.
//

#include "Entity.h"

#ifndef PLAYER_H
#define PLAYER_H

class player : public Entity // player is a derived class from Entity class
{
public:
    bool thrust; // creates a boolean data member for thrust

    player(); // player constructor sets the name string to player

    void update(); // player's definition of the virtual update function in Entity
};

#endif //PLAYER_H
