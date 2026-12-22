// Paso 1, sesión 1: abrir una ventana y dibujar una textura.
#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include "Player.hpp"

int main()
{
    // Ventana de 1280x720. En SFML 3 el tamaño es un sf::Vector2u.
    sf::RenderWindow window(sf::VideoMode({1280u, 720u}), "Caballero vs Goblins");
    window.setFramerateLimit(60);


    Player player;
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

        
        const float dt = clock.restart().asSeconds();
        player.update(dt);
    
        
        window.clear(sf::Color(40, 60, 40));
        player.draw(window);
        window.display();
    }

    return 0;
}
