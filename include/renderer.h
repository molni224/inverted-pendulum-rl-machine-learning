#ifndef RENDERER_H
#define RENDERER_H

#include "trajectory.h"
#include "pendulum.h"
#include "agent.h"
#include "environment.h"
#define PI 3.141592653589

class Pendulum;

class Renderer
{
private:
    sf::RenderWindow window;
    sf::Vector2f windowSize;

    public:
    float dt;
    Renderer();
    sf::RenderWindow& get_window();
    void run(Environment& env, Agent& actor);
    sf::Vector2f get_window_size() const {return windowSize;};
};




#endif