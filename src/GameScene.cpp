#include "GameScene.hpp"

void GameScene::handleEvent(const sf::Event& event)
{
    //
}

void GameScene::update(float dt)
{
    m_player.update(dt);
}

void GameScene::draw(sf::RenderWindow& window) const
{
    m_player.draw(window);
}