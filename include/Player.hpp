#pragma once
#include <SFML/Graphics.hpp>

class Player
{
public:
	Player();
	Player(const Player&) = delete;
	Player& operator = (const Player&) = delete;

	void update(float dt);
	void draw(sf::RenderWindow& window) const;

private:
	sf::Texture m_texture; // Debe ir antes que el sprite
	sf::Sprite m_sprite;
	float m_speed = 200.f;
};
