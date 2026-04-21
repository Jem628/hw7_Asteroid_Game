//
// Created by jgrimm4 on 11/29/2024.
//

#include "Entity.h"

#ifndef UFO_H
#define UFO_H

class UFO : public Entity // add the ufo sound when on screen somewhere
{
public:
    UFO();

    // I want the UFO to always start on the left side of the screen and move to the right side.
    // When the UFO gets to the right side I want it to disappear.
    void update();

    ~UFO();

};

#endif //UFO_H
