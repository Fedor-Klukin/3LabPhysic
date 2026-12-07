#include <SFML/Graphics.hpp>
#include <algorithm>
#include <iostream>

struct Box {
    sf::Vector2f pos; 
    sf::Vector2f size;
    sf::Vector2f vel;
};

int main() {
    sf::RenderWindow window(sf::VideoMode({ 800, 400 }), "CCD");
    window.setFramerateLimit(60);

    float dt = 1.0f / 60.0f;
    float totalTime = 0.0f;
    float gravity = 1400.0f;
    float bounce = 0.55f;
    bool hitWall = false;

    Box ball = { { 100.0f, 150.0f },{ 16.0f, 16.0f },{ 2000.0f, 0.0f } };
    Box wall = { { 500.0f, 50.0f },{ 10.f, 300.0f },{ 0.0f, 0.0f } };

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        if (hitWall) {
            ball.vel.y += gravity * dt;
        }
        sf::Vector2f move = ball.vel * dt;
        sf::Vector2f distMin = wall.pos - (ball.pos + ball.size);
        sf::Vector2f distMax = (wall.pos + wall.size) - ball.pos;

        float tx1 = distMin.x / move.x;
        float tx2 = distMax.x / move.x;
        if (tx1 > tx2) std::swap(tx1, tx2);

        float ty1 = distMin.y / move.y;
        float ty2 = distMax.y / move.y;
        if (ty1 > ty2) std::swap(ty1, ty2);

        float entryTime = std::max(tx1, ty1);
        float exitTime = std::min(tx2, ty2);
        if (entryTime <= exitTime && entryTime >= 0.0f && entryTime <= 1.0f) {
            hitWall = true;
            float exactHitTime = totalTime + dt * entryTime;
            std::cout << "Hit time: " << exactHitTime << " sec";
            sf::Vector2f normal = { 0.0f, 0.0f };

            if (tx1 > ty1) {
                if (move.x > 0.0f) normal.x = -1.0f;
                else normal.x = 1.0f;
            }
            else {
                if (move.y > 0.0f) normal.y = -1.0f;
                else normal.y = 1.0f;
            }

            float timeBeforeHit = std::max(0.0f, entryTime - 0.001f);
            ball.pos += ball.vel * (dt * timeBeforeHit);
            float speedAlongNormal = ball.vel.x * normal.x + ball.vel.y * normal.y;
            ball.vel -= (1.0f + bounce) * speedAlongNormal * normal;
            float timeAfterHit = 1.0f - entryTime;
            ball.pos += ball.vel * (dt * timeAfterHit);
        }
        else {
            ball.pos += ball.vel * dt;
        }

        totalTime += dt;
        window.clear(sf::Color(30, 30, 35));

        sf::RectangleShape wallShape(wall.size);
        wallShape.setPosition(wall.pos);
        wallShape.setFillColor(sf::Color(200, 70, 70));
        window.draw(wallShape);

        sf::RectangleShape ballShape(ball.size);
        ballShape.setPosition(ball.pos);
        ballShape.setFillColor(sf::Color(80, 220, 120));
        window.draw(ballShape);

        window.display();
    }

    return 0;
}

