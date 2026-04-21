//
// Created by jgrimm4 on 11/29/2024.
//


#include <SFML/Graphics.hpp>
#include "Animation.h"

using namespace sf;

#ifndef ENTITY_H
#define ENTITY_H

class Entity
{
public:
    float x, y, dx, dy, R, angle; // creating float member variables
    bool life; // creating a boolean variable called life to say if an entity is on screen or not
    std::string name; // creating a string variable to be able to tell what kind of entity a derived class could be
    Animation anim; // creating an animation object

    Entity(); // defualt constructor that sets life to true

    void settings(Animation& a, int X, int Y, float Angle = 0, int radius = 1); // function to set all the member variables to the input variables

    virtual void update(){}; // virtual update function does nothing in the Entity class. Should be defined in the derived classes

    void draw(RenderWindow& app);

    virtual ~Entity(){}; // virtual destructor in the Entity class
};

#endif //ENTITY_H
