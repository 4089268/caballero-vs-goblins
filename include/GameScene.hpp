#pragma once
#include <SFML/Graphics.hpp>
#include "Scene.hpp"
#include "Player.hpp"

class GameScene : public Scene
{
public:
    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) const override;
    
private:
    Player m_player;
};