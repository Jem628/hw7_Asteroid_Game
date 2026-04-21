//
// Created by jgrimm4 on 11/29/2024.
//

#include <SFML/Graphics.hpp>
#include "Animation.h"

    Animation::Animation(){} // default constructor that doesn't do anything

    Animation::Animation(Texture& t, int x, int y, int w, int h, int count, float Speed) //constructor that takes in 5 ints, 1 float, and a texture
    {
        Frame = 0; // initializes Frame and speed
        speed = Speed;

        for (int i = 0; i < count; i++) // loop to add count many int rectangles to the frames vector using the constructor inputs
        {
            frames.push_back(IntRect(x + i * w, y, w, h));
        }

        sprite.setTexture(t); // make the input texture into a sprite
        sprite.setOrigin(w / 2, h / 2); // set where the sprites origin is (the entered width and height variables halved)
        sprite.setTextureRect(frames[0]); // ???
    }


    void Animation::update() // this function is used to update all animations for the entities
    {
        Frame += speed; // add speed value to current Frame variable
        int n = frames.size(); // creates an integer n and sets it to the size of frames vector
        if (Frame >= n){Frame -= n;} // if the Frames variable is larger or equal to n then subtract n from Frame
        if (n > 0){sprite.setTextureRect(frames[int(Frame)]);} //???
    }

    bool Animation::isEnd() // checks to see if at the end of the vector?
    {
        return Frame + speed >= frames.size(); // return true if Frame with added speed is larger than the vector frame size
        // return false otherwise
    }