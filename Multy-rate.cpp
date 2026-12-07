#include <SFML/Graphics.hpp>
#include <chrono>
#include <iostream>
#include <vector>

struct Box {
    sf::Vector2f pos;
    sf::Vector2f size;
    sf::Vector2f vel;
};

int main() {
    sf::RenderWindow window(sf::VideoMode({ 900, 500 }), "Multi-rate Simulation (60 Hz vs 240 Hz)");
    window.setFramerateLimit(60);

    float dt60 = 1.0f / 60.0f;
    float dt240 = 1.0f / 240.0f;
    bool highRateBullets = true;

    std::vector<Box> staticWalls = {
        { { 620.0f, 60.0f },{ 10.0f, 380.0f },{ 0.0f, 0.0f } },
        { { 220.0f, 120.0f },{ 40.0f, 40.0f },{ 0.0f, 0.0f } },
        { { 380.0f, 250.0f },{ 40.0f, 40.0f },{ 0.0f, 0.0f } },
        { { 220.0f, 360.0f },{ 40.0f, 40.0f },{ 0.0f, 0.0f } }
    };

    std::vector<Box> normalObjects;
    for (int i = 0; i < 15; ++i) {
        float x = 50.0f + (i % 5) * 90.0f;
        float y = 60.0f + (i / 5) * 140.0f;
        float vx = (i % 2 == 0) ? 140.0f : -140.0f;
        float vy = (i % 3 == 0) ? 110.0f : -110.0f;
        float size = 18.0f + (i % 3) * 3.0f;
        normalObjects.push_back({ { x, y },{ size, size },{ vx, vy } });
    }

    std::vector<Box> fastBullets;
    auto resetBullets = [&]() {
        fastBullets = {
            { { 40.0f, 100.0f },{ 14.0f, 14.0f },{ 2000.0f, 0.0f } },
            { { 40.0f, 220.0f },{ 14.0f, 14.0f },{ 2000.0f, 0.0f } },
            { { 40.0f, 340.0f },{ 14.0f, 14.0f },{ 2000.0f, 0.0f } }
        };
        };
    resetBullets();

    std::cout << "[Space] - switch 240 Hz / 60 Hz Bullet mode, [R] - bullet reset\n";
    std::cout << "Current bullet mode: 240 Hz\n";

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Space) {
                    highRateBullets = !highRateBullets;
                    resetBullets();
                    std::cout << "\nBullet mode: " << (highRateBullets ? "240 Hz" : "60 Hz") << "\n";
                }
                if (key->code == sf::Keyboard::Key::R) {
                    resetBullets();
                }
            }
        }

        auto startTime = std::chrono::high_resolution_clock::now();

        for (auto& obj : normalObjects) {
            obj.pos += obj.vel * dt60;

            if (obj.pos.x < 0.0f) { obj.pos.x = 0.0f; obj.vel.x = -obj.vel.x; }
            if (obj.pos.x + obj.size.x > 900.0f) { obj.pos.x = 900.0f - obj.size.x; obj.vel.x = -obj.vel.x; }
            if (obj.pos.y < 0.0f) { obj.pos.y = 0.0f; obj.vel.y = -obj.vel.y; }
            if (obj.pos.y + obj.size.y > 500.0f) { obj.pos.y = 500.0f - obj.size.y; obj.vel.y = -obj.vel.y; }

            for (const auto& wall : staticWalls) {
                bool hitX = obj.pos.x < wall.pos.x + wall.size.x && obj.pos.x + obj.size.x > wall.pos.x;
                bool hitY = obj.pos.y < wall.pos.y + wall.size.y && obj.pos.y + obj.size.y > wall.pos.y;
                if (hitX && hitY) {
                    obj.pos -= obj.vel * dt60;
                    obj.vel = -obj.vel;
                }
            }
        }

        int subSteps = highRateBullets ? 4 : 1;
        float bulletDt = highRateBullets ? dt240 : dt60;

        for (int step = 0; step < subSteps; ++step) {
            for (auto& b : fastBullets) {
                b.pos += b.vel * bulletDt;

                if (b.pos.x < 0.0f) { b.pos.x = 0.0f; b.vel.x = -b.vel.x; }
                if (b.pos.x + b.size.x > 900.0f) { b.pos.x = 900.0f - b.size.x; b.vel.x = -b.vel.x; }

                for (const auto& wall : staticWalls) {
                    bool hitX = b.pos.x < wall.pos.x + wall.size.x && b.pos.x + b.size.x > wall.pos.x;
                    bool hitY = b.pos.y < wall.pos.y + wall.size.y && b.pos.y + b.size.y > wall.pos.y;
                    if (hitX && hitY) {
                        b.pos -= b.vel * bulletDt;
                        b.vel.x = -b.vel.x * 0.7f;
                    }
                }
            }
        }

        auto endTime = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double, std::micro>(endTime - startTime).count();

        window.clear(sf::Color(25, 25, 30));
        sf::RectangleShape shape;

        shape.setFillColor(sf::Color(200, 70, 70));
        for (const auto& wall : staticWalls) {
            shape.setSize(wall.size);
            shape.setPosition(wall.pos);
            window.draw(shape);
        }

        shape.setFillColor(sf::Color(70, 150, 230));
        for (const auto& obj : normalObjects) {
            shape.setSize(obj.size);
            shape.setPosition(obj.pos);
            window.draw(shape);
        }

        shape.setFillColor(highRateBullets ? sf::Color(80, 220, 120) : sf::Color(230, 180, 50));
        for (const auto& b : fastBullets) {
            shape.setSize(b.size);
            shape.setPosition(b.pos);
            window.draw(shape);
        }

        window.display();
    }

    return 0;
}
