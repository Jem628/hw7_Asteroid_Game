//
// Created by jgrimm4 on 11/29/2024.
//

#include "Entity.h"

#ifndef ASTEROID_H
#define ASTEROID_H

class asteroid : public Entity // asteroid is a derived class from Entity so inherits all functions
{
public:
    static unsigned int count; // this is a static variable that holds the amount of asteroids on the screen.
    // because it is a static variable it is the same amongst all asteroid objects
    asteroid(); // asteroid constructor

    void update(); // asteroids definition for the update virtual method from Entity

    ~asteroid();
};

#endif //ASTEROID_H
