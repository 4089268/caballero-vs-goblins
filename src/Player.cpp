#include <cmath>
#include "Player.hpp"

Player::Player()
	: m_texture("assets/knight.png")
	, m_sprite(m_texture)
{
	m_sprite.setScale({ 4.0f, 4.0f });
	m_sprite.setPosition({ 600.f, 300.f });
}

void Player::update(float dt)
{
    sf::Vector2f movement{ 0.f, 0.f };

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

        m_sprite.move(movement * m_speed * dt);
    }
}

void Player::draw(sf::RenderWindow& window) const
{
	window.draw(m_sprite);
}