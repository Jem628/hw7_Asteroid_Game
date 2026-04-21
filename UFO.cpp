//
// Created by jgrimm4 on 11/29/2024.
//

#include "Entity.h"
#include "UFO.h"
#include <SFML/Audio.hpp>

    SoundBuffer buffer; // sound buffer variable
    Sound sound; // sound variable

    UFO::UFO()
    {
        x = 0; // sets the UFO to start on the left of the screen
        y = rand() % 800; // sets the UFO to a random y height value
        dx = 5; // the change in the x direction of a UFO is by a speed of 5
        name = "UFO"; // names the object as a UFO

        //sound code that I have written
        //I got the sound from https://www.zapsplat.com/sound-effect-category/ghostly/ and they have a Standard License for it
        buffer.loadFromFile("sounds/zapsplat_horror_swell.ogg");
        sound.setBuffer(buffer);
        sound.play();
    }

    // I want the UFO to always start on the left side of the screen and move to the right side.
    // When the UFO gets to the right side I want it to disappear.

    void UFO::update()
    {
        x += dx; // adds the speed to the x position of the UFO

        if(x>=1200) // if the UFO has reached the right side
        {
            life = 0; // take it off the screen
        }
    }

    UFO::~UFO()
    {
        sound.stop(); // if the ufo is destroyed make sure to stop the sound
    }