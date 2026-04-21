//
// Created by jgrimm4 on 11/29/2024.
//


#include "asteroid.h"
#include "Entity.h"

    asteroid::asteroid() // asteroid constructor
    {
        dx = rand() % 8 - 4; // sets a random speed in the x direction
        dy = rand() % 8 - 4; // sets a random speed in the y direction
        name = "asteroid"; // sets the name string of the asteroid so we know what it is
        ++count; // add one to the cound when an asteroid is made
    }

    void asteroid::update() // asteroids definition for the update virtual method from Entity
    {
        x += dx; // add the x speed to the x position
        y += dy; // add the y speed to the y position

        //ALLOWS FOR ASTEROIDS TO SCREEN WRAP!!!
        if (x > 1200){x = 0;} // if x greater than width set to left side of the screen
        if (x < 0){x = 1200;} // if x is lower than 0 then set it to the right side of the screen
        if (y > 800){y = 0;} // if y is greater than height set it to the top of the screen
        if (y < 0){y = 800;} // if y is lower than 0 then set it to the bottom of the screen
    }

    asteroid::~asteroid()
    {
        --count; // subtract one when an asteroid is destroyed
    }