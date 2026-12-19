// Paso 1, sesión 1: abrir una ventana y dibujar una textura.
#include <SFML/Graphics.hpp>
#include <cmath>
#include <iostream>
#include <optional>

int main()
{
    // Ventana de 1280x720. En SFML 3 el tamaño es un sf::Vector2u.
    sf::RenderWindow window(sf::VideoMode({1280u, 720u}), "Caballero vs Goblins");
    window.setFramerateLimit(60);

    // Una textura vive en la memoria de la tarjeta de video.
    // Debe existir mientras algún sprite la use.
    sf::Texture knightTexture;
    if (!knightTexture.loadFromFile("assets/knight.png"))
    {
        std::cerr << "No se pudo cargar assets/knight.png\n";
        return 1;
    }

    // El sprite guarda una referencia a la textura, su posición y escala.
    sf::Sprite knight(knightTexture);
    knight.setScale({4.f, 4.f});
    knight.setPosition({600.f, 300.f});

    sf::Clock clock;

    // Bucle del juego: eventos -> actualizar -> dibujar
    while (window.isOpen())
    {
        // En SFML 3, pollEvent devuelve un std::optional<sf::Event>
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                if (key->code == sf::Keyboard::Key::Escape)
                {
                    window.close();
                }
            }
        }

        sf::Vector2f movement{0.f, 0.f};

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
            movement.x -= 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
            movement.x += 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
            movement.y -= 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
            movement.y += 1.f;

        if (movement.x != 0.f || movement.y != 0.f)
        {
            const float length = std::hypot(movement.x, movement.y);
            movement /= length;

            const float speed = 200.f;
            knight.move(movement * speed * clock.restart().asSeconds());
        }
        else
        {
            clock.restart();
        }

        window.clear(sf::Color(40, 60, 40));
        window.draw(knight);
        window.display();
    }

    return 0;
}
