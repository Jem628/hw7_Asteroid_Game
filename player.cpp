//
// Created by jgrimm4 on 11/29/2024.
//

#include "Entity.h"
#include "player.h"
#include <cmath>

    player::player() // player constructor sets the name string to player
    {
        name = "player";
    }

    void player::update() // player's definition of the virtual update function in Entity
    {
        float DEGTORAD = 0.017453f; // degrees to radians for rotations
        if (thrust) // go in direction ship pointing
        {
            dx += cos(angle * DEGTORAD) * 0.2; // rcos * speed // where to go and how fast in the x direction
            dy += sin(angle * DEGTORAD) * 0.2; // rsin * speed // where to go and how fast in the y direction
        }
        else
        {
            dx *= 0.99; //amount to slow down by in x
            dy *= 0.99; //amount to slow down by in y
        }

        int maxSpeed = 15; // maximum speed for the ship
        float speed = sqrt(dx * dx + dy * dy); // variable for the ships current speed
        if (speed > maxSpeed) // if ship speed higher than 15 then slow down the speed in x and y
        {
            dx *= maxSpeed / speed; //make dx equal to 15/the current speed times what dx already was
            dy *= maxSpeed / speed; //make dy equal to 15/the current speed times what dy already was
        }

        x += dx; //changes the ship position in x
        y += dy; //changes ship position in y

        if (x > 1200) {x = 0;} // when the center of the player/ship goes off the right side of the screen move it the left side of the screen
        if (x < 0) {x = 1200;} // when the center of the player/ship goes off the letf side of the screen move it the right side of the screen
        if (y > 800) {y = 0;} // when the center of the player/ship goes off the bottom of the screen move it the top of the screen
        if (y < 0) {y = 800;} // when the center of the player/ship goes off the top of the screen move it the bottom of the screen
    }