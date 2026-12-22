#ifndef __TYPES_HPP__
#define __TYPES_HPP__

#include "raylib.h"
#include <string>

struct Circle {
    Vector2 pos;
    int r;
};

struct Town {
    std::string name;
    Circle sprite;

    Town(Circle c, std::string n) : sprite(c) , name(n) {}
};

enum class Authority {
    MY,
    OTHER
};

struct Player {
    std::string name;
    Circle sprite;
    Authority auth;

    float SPEED = 25.0f;
    Vector2 vel;
    Vector2 a;

    Player(std::string n, Circle c) : name(n), sprite(c), vel(Vector2(0,0)), a(Vector2(0,0)), auth(Authority::MY) {}
    Player(std::string n, Circle c, Vector2 v, Vector2 ac) : name(n), sprite(c), vel(v), a(ac), auth(Authority::MY) {}
    Player(std::string n, Circle c, Vector2 v, Vector2 ac, Authority au) : name(n), sprite(c), vel(v), a(ac), auth(au) {}
};

#endif