//
// Created by jgrimm4 on 11/29/2024.
//

#include "Entity.h"
#include <SFML/Graphics.hpp>

using namespace sf;

    Entity::Entity() // defualt constructor that sets life to true
    {
        life = true;
    }

    void Entity::settings(Animation& a, int X, int Y, float Angle, int radius) // function to set all the member variables to the input variables
    {
        anim = a;
        x = X;
        y = Y;
        angle = Angle;
        R = radius;
    }

    void Entity::draw(RenderWindow& app)
    {
        anim.sprite.setPosition(x, y); // set the animation sprite's position
        anim.sprite.setRotation(angle + 90); // set the animation sprite's rotation
        app.draw(anim.sprite); // draw the animation sprite

        CircleShape circle(R); // create a circle
        circle.setFillColor(Color(255, 0, 0, 170)); // make it a red opeque circle
        circle.setPosition(x, y); //set position of circle
        circle.setOrigin(R, R); // set origin of circle
        //app.draw(circle); commented out drawing circle so just all useless code.
    }