#include <SFML/Graphics.hpp>
#include <algorithm>
#include <optional>

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 800u, 600u }), "Vector Drift - SFML 3.0 Smoke Test");
    window.setVerticalSyncEnabled(true);

    constexpr float radius = 32.f;
    sf::CircleShape shipMarker(radius);
    shipMarker.setOrigin({ radius, radius });
    shipMarker.setPosition({ 400.f, 300.f });
    shipMarker.setFillColor(sf::Color(90, 200, 250));
    shipMarker.setOutlineThickness(3.f);
    shipMarker.setOutlineColor(sf::Color::White);

    sf::Clock clock;
    constexpr float moveSpeed = 260.f;

    while (window.isOpen())
    {
        // SFML 3.0 event handling via handleEvents and std::visit
        window.handleEvents(
            [&window](const sf::Event::Closed&)
            {
                window.close();
            },
            [&window](const sf::Event::KeyPressed& keyPressed)
            {
                if (keyPressed.scancode == sf::Keyboard::Scancode::Escape)
                {
                    window.close();
                }
            }
        );

        const float dt = std::min(clock.restart().asSeconds(), 0.05f);

        sf::Vector2f velocity{ 0.f, 0.f };
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        {
            velocity.x -= 1.f;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        {
            velocity.x += 1.f;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
        {
            velocity.y -= 1.f;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
        {
            velocity.y += 1.f;
        }

        if (velocity.x != 0.f && velocity.y != 0.f)
        {
            velocity *= 0.70710678f; // Normalize diagonal speed
        }

        shipMarker.move(velocity * moveSpeed * dt);

        window.clear(sf::Color(16, 20, 28));
        window.draw(shipMarker);
        window.display();
    }

    return 0;
}