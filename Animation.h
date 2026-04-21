//
// Created by jgrimm4 on 11/29/2024.
//

using namespace sf;

#ifndef ANIMATION_H
#define ANIMATION_H

class Animation
{
public:
    float Frame, speed; // float values that hold speed and Frame
    Sprite sprite; // a sprite variable
    std::vector<IntRect> frames; // a vector of IntRectangles called frames

    Animation(); // default constructor that doesn't do anything

    Animation(Texture& t, int x, int y, int w, int h, int count, float Speed); //constructor that takes in 5 ints, 1 float, and a texture

    void update(); // this function is used to update all animations for the entities

    bool isEnd(); // checks to see if at the end of the vector?
};

#endif //ANIMATION_H
