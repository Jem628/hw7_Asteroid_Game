#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <time.h>
#include <list>
#include <cmath>
#include <String>
#include "Animation.h"
#include "Entity.h"
#include "asteroid.h"
#include "UFO.h"
#include "bullet.h"
#include "player.h"

/* For the extra credit of this assignment I have modified the code by adding sounds for the bullets
 * and the explosions. I have also decided to break up the classes into their own separate files to make it easier to
 * read what each class is and what it can do. I feel like it would be much more organized to have them in separate files.
 * I have also decided to display a score on the screen. If a bullet hits an asteroid the score goes up by one. If the
 * player hits an asteroid the score goes down by one. If a bullet hits a UFO the score goes up by five. It the player
 * gets hit by a UFO then the score goes down by five. Also, a kick heads up that the UFO sound is a bit quiet at first
 * and then gets louder, but is quiet in general making it a little difficult to hear.
 */

using namespace sf;

const int W = 1200; // width size of the game window
const int H = 800; // height size of the game window
float DEGTORAD = 0.017453f; // degrees to radians for rotations
unsigned int asteroid::count = 0; // initializes the asteroid static count variable to 0


bool isCollide(Entity* a, Entity* b) // takes in two entity pointers to check if the player is colliding with anything.
{
    return (b->x - a->x) * (b->x - a->x) + (b->y - a->y) * (b->y - a->y) < (a->R + b->R) * (a->R + b->R); // returns true if the entities are colliding
                                                                                                            //returns false if the entities are not colliding
}

int main()
{
    srand(time(0));

    RenderWindow app(VideoMode(W, H), "Asteroids!"); // creating window
    app.setFramerateLimit(60); // no faster than 60 frames a second

    Texture t1, t2, t3, t4, t5, t6, t7, t8; // creating 7 texture objects
    t1.loadFromFile("images/spaceship.png"); //t1 is the spaceship texture
    t2.loadFromFile("images/background.jpg"); //t2 is the background texture
    t3.loadFromFile("images/explosions/type_C.png"); //t3 is an explosion texture for the asteroids and UFO
    t4.loadFromFile("images/rock.png"); //t4 is the bigger asteroid texture
    t5.loadFromFile("images/fire_blue.png"); //t5 is the bullet texture
    t6.loadFromFile("images/rock_small.png"); //t6 is the smaller asteroid texture
    t7.loadFromFile("images/explosions/type_B.png"); //t7 is another explosion texture for the player explosion

    // I found this image at https://pixabay.com/vectors/ufo-alien-ship-spaceship-alien-4778062/ and they
    // have a separate page explaining the Content License they have in place. The url for that page is https://pixabay.com/service/license-summary/.
    if(!t8.loadFromFile("images/UFO.png")){EXIT_FAILURE;} // sets a new texture for the ufo

    t1.setSmooth(true);
    t2.setSmooth(true);
    t8.setSmooth(true);

    Sprite background(t2); // making the background texture into a sprite called background

    Animation sExplosion(t3, 0, 0, 256, 256, 48, 0.5); //creating an animation object of an asteroid explosion
    Animation sRock(t4, 0, 0, 64, 64, 16, 0.2); //creating an animation object of a big asteroid
    Animation sRock_small(t6, 0, 0, 64, 64, 16, 0.2); //creating an animation object of a small asteroid
    Animation sBullet(t5, 0, 0, 32, 64, 16, 0.8); //creating an animation object of a bullet
    Animation sPlayer(t1, 40, 0, 40, 40, 1, 0); //creating an animation object of the player when still
    Animation sPlayer_go(t1, 40, 40, 40, 40, 1, 0); //creating an animation object of the player when moving
    Animation sExplosion_ship(t7, 0, 0, 192, 192, 64, 0.5);//creating an animation object for when the spaceship explodes
    Animation sUFO(t8,0,0,23,45,1,0);


    std::list<Entity*> entities; // makeing a list of entity pointers called entities

     for (int i = 0; i < 15; i++) // loop through 15 times
     {
         asteroid* a = new asteroid(); // dynamic memory allocation. creates a new asteroid pointer
         a->settings(sRock, rand() % W, rand() % H, rand() % 360, 25); // sets the asteroid objects variables
         entities.push_back(a); // adds the asteroid pointer a to the list of entities
     }

    player* p = new player(); // dynamic memory allocation because of the keyword new. Creating a pointer that points to a new player
    p->settings(sPlayer, 200, 200, 0, 20); //initializing the variables of the new player that p points to
    entities.push_back(p); //adding pointer p to the entities list

    int timer = 0; // timer for the ufo appearances
    int score = 0; // variable for the score to be displayed
    //I found this sound on the zapsplat.com website and it has a Standard License
    //This is the sound code for the explosion sounds that I have added to the code
    SoundBuffer buffer;
    Sound sound;
    buffer.loadFromFile("sounds/Blastwave_FX_BankSafeExplosion_HV.37.ogg");
    sound.setBuffer(buffer);

    Font font;
    // I got the font from https://www.1001freefonts.com/ with a License: Free
    if(!font.loadFromFile("fonts/Transcorner.ttf")){EXIT_FAILURE;}

    /////main loop/////
    while (app.isOpen()) // check to see if the app is open
    {
        Event event;
        while (app.pollEvent(event))
        {
            if (event.type == Event::Closed) // when hit close in window corner close app
            {
                app.close();
            }

            if (event.type == Event::KeyPressed)
            {
                if (event.key.code == Keyboard::Space) // if space key pressed do this
                {
                    bullet* b = new bullet(); // dynamically allocate a new bullet that b points to
                    b->settings(sBullet, p->x, p->y, p->angle, 10); // use b to set the bullets variables
                    entities.push_back(b); // add the pointer to the entity list
                }
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::Right)){p->angle += 3;} //rotates by 3 degrees
        if (Keyboard::isKeyPressed(Keyboard::Left)){p->angle -= 3;} // rotates by 3 degrees
        if (Keyboard::isKeyPressed(Keyboard::Up)){p->thrust = true;} // sets thrust to true
        else{p->thrust = false;} // sets thrust to false


        for (auto a : entities) // a is one of the items in the entity list
        {
            for (auto b : entities) // b is another item in the entity list
            {
                if (a->name == "asteroid" && b->name == "bullet") // if the objects are an asteroid and bullet then...
                {
                    if (isCollide(a, b)) // if they collided
                    {
                        sound.play(); // plays explosion sound
                        score++; // increase the score by one
                        a->life = false; // set the asteroids life to false ( take off the screen )
                        b->life = false; // set the bullets life to false ( take off the screen )

                        Entity* e = new Entity(); // create a new entity pointer
                        e->settings(sExplosion, a->x, a->y); // set the explosion animations to the asteroids position
                        e->name = "explosion"; // call the entity object an explosion
                        entities.push_back(e); // add it to the entity list

                        //block of code that makes the bigger asteroids break down into smaller ones
                        for (int i = 0; i < 2; i++) // loop through 2 times
                        {
                            if (a->R == 15){continue; }// if the asteroids radius is 15 just continue
                            Entity* e = new asteroid(); // create a new asteroid with entity pointer e
                            e->settings(sRock_small, a->x, a->y, rand() % 360, 15); // set the asteroid objects variables
                            entities.push_back(e); // add the new asteroid to the entity list
                        }
                    }
                }

                if (a->name == "player" && b->name == "asteroid") // if the a entity is a player and the b entity is an asteroid...
                {
                    if (isCollide(a, b)) // and if they are colliding...
                    {
                        sound.play(); // plays explosion sound
                        score--; //decrease the score by one
                        b->life = false; // set the asteroids life to false (take it off the screen)

                        Entity* e = new Entity(); // create a new entity pointer
                        e->settings(sExplosion_ship, a->x, a->y); // set the explosion of the entity to the players position
                        e->name = "explosion"; // call it an explosion
                        entities.push_back(e); // add the entity pointer to the list

                        p->settings(sPlayer, W / 2, H / 2, 0, 20); // reset the players position on the screen
                        p->dx = 0; // set the change in x movement to 0
                        p->dy = 0; // set the change in y movement to 0
                    }
                }
                if(a->name == "UFO" && b->name == "bullet") // if the two entities are a ufo and a bullet...
                {
                    if(isCollide(a,b)) //and if they are colliding...
                    {
                        sound.play(); // plays explosion sound
                        score = score + 5; // increase score by 5
                        a->life = false; //take the ufo off the screen
                        b->life = false; //take the bullet off the screen

                        Entity* e = new Entity(); // create a new entity pointer
                        e->settings(sExplosion, a->x, a->y); // set the explosion animations to the ufo's position
                        e->name = "explosion"; // call the entity object an explosion
                        entities.push_back(e); // add it to the entity list
                    }
                }
                if(a->name == "UFO" && b->name == "player") // if the two entities are a ufo and a bullet...
                {
                    if(isCollide(a,b)) //and if they are colliding...
                    {
                        sound.play(); // plays explosion sound
                        score = score - 5; //decrease score by 5
                        a->life = false; //take the ufo off the screen

                        Entity* e = new Entity(); // create a new entity pointer
                        e->settings(sExplosion, a->x, a->y); // set the explosion animations to the ufo's position
                        e->name = "explosion"; // call the entity object an explosion
                        entities.push_back(e); // add it to the entity list

                        p->settings(sPlayer, W / 2, H / 2, 0, 20); // reset the players position on the screen
                        p->dx = 0; // set the change in x movement to 0
                        p->dy = 0; // set the change in y movement to 0
                    }
                }
            }
        }


        if (p->thrust){p->anim = sPlayer_go;} // if the player is thrusting then play the animation for the thrusters
        else{p->anim = sPlayer;} // otherwise just move player. (most likely the rotating)



        for (auto e : entities) // e is an entity in the entity list
        {
            if (e->name == "explosion") // if e is an explosion...
            {
                if (e->anim.isEnd()){e->life = 0;} // if the animation is finished then set the entity's life to false
            }
        }

        timer++; // increment timer every loop of the game

           if (timer % 850 == 0) // if the timer number divided by 800 has a remainder of zero...
           {

               UFO* u = new UFO(); // create a new ufo
               u->settings(sUFO,0,rand() % H,0,20); // set the new ufos variables
               entities.push_back(u); // add the pointer of the ufo to the entity list
           }

        if(asteroid::count == 0) // if the asteroid count is 0....
        {
            for(int i=0; i<15; i++) //loop through this to create and add 15 new asteroids
            {
                asteroid* a = new asteroid();
                a->settings(sRock, rand() % W, rand() % H, rand() % 360, 25);
                entities.push_back(a);
            }
        }

        for (auto i = entities.begin(); i != entities.end();)        // this takes something that has life = false out of the list
        {         //first element in list  //element after last      // i is an entity type iterator of linked list type
            Entity* e = *i; //e is pointer to entity                 // there is no increment in the for loop, but it is written in at the end
                            // *i is the entity at that i iterator

            e->update(); //updating the entity at *i
            e->anim.update(); //updating the animation of the entity at *i
                              // causing the animation of the bullets

            if (e->life == false) // if life is false
            {
                i = entities.erase(i); // take the entity at i out of the list and move iterator to the next position
                delete e; // delete the removed object
            }
            else i++; // this is the missing increment from the for loop in the beginning. is used when life = true
        }

        //code block to add the score to the screen by making a text variable and converting the score to a string
        Text text;
        text.setFont(font);
        String scr = "score:   "+ std::to_string(score);
        text.setString(scr);
        text.setCharacterSize(50);
        text.setFillColor(Color::White);
        text.setStyle(Text::Bold);
        text.setPosition(50,0);

        //////draw//////
        app.draw(background); // draws the background
        app.draw(text);

        for (auto i : entities) {i->draw(app);} // i is an iterator of type entity. i is then drawing it's entity that it points at to app

        app.display(); // app displays the background and everything i is drawing
    }

    return 0;
}
