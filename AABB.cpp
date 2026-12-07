#include <SFML/Graphics.hpp>
#include <iostream>

struct Box {
    sf::Vector2f pos;
    sf::Vector2f size;
    sf::Vector2f vel;
};

int main() {
    sf::RenderWindow window(sf::VideoMode({ 800, 400 }), "Discrete (Tunneling)");
    window.setFramerateLimit(60);

    float dt = 1.0f / 60.0f;
    float totalTime = 0.0f;
    float gravity = 900.0f;
    float bounce = 0.55f;
    bool hitWall = false;

    Box ball = { { 50.0f, 150.0f },{ 16.0f, 16.0f },{ 2000.0f, 0.0f } };
    Box wall = { { 500.0f, 50.0f },{ 10.0f, 300.0f },{ 0.0f, 0.0f } };

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        if (hitWall) {
            ball.vel.y += gravity * dt;
        }

        ball.pos += ball.vel * dt;
        bool overlapX = ball.pos.x < wall.pos.x + wall.size.x && ball.pos.x + ball.size.x > wall.pos.x;
        bool overlapY = ball.pos.y < wall.pos.y + wall.size.y && ball.pos.y + ball.size.y > wall.pos.y;

        if (overlapX && overlapY) {
            hitWall = true; 
            ball.pos.x = wall.pos.x - ball.size.x;
            ball.vel.x = -ball.vel.x * bounce;
        }

        totalTime += dt; 

        window.clear(sf::Color(30, 30, 35));

        sf::RectangleShape wallShape(wall.size);
        wallShape.setPosition(wall.pos);
        wallShape.setFillColor(sf::Color(200, 70, 70));
        window.draw(wallShape);

        sf::RectangleShape ballShape(ball.size);
        ballShape.setPosition(ball.pos);
        ballShape.setFillColor(sf::Color(230, 180, 50));
        window.draw(ballShape);

        window.display();
    }

    return 0;
}
