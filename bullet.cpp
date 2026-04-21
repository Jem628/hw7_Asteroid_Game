//
// Created by jgrimm4 on 11/29/2024.
//

#include "bullet.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <cmath>

    bullet::bullet() // bullet constructor just sets the name string to bullet so we know what it is
    {
        name = "bullet";
        //I found this sound on the zapsplat.com website and it uses a Standard Lisence
        buffer.loadFromFile("sounds/skyclad_sound_bullet_wizz_by_sharp_rapid_whine_bass_165.ogg");
        sound.setBuffer(buffer);
        sound.play();
    }

    void bullet::update() // bullets defintion of the virtual update function from Entity
    {
        float DEGTORAD = 0.017453f; // degrees to radians for rotations
        dx = cos(angle * DEGTORAD) * 6; // sets the bullet's x shooting angle and multiplys by the speed
        dy = sin(angle * DEGTORAD) * 6; // sets the bullet's y shooting angle and multiplys by the speed
        // angle+=rand()%6-3; // commented out and does nothing
        x += dx; // add the x rotation and speed of bullet to bullet x position
        y += dy; // add the y rotation and speed of bullet to bullet y position

        if (x > 1200 || x < 0 || y > 800 || y < 0) life = 0; // if the bullet goes off the screen it is no longer usable
    }

    bullet::~bullet()
    {
        sound.stop();
    }
