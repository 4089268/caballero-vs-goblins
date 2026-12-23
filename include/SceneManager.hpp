#pragma once
#include <memory>
#include <vector>
#include "Scene.hpp"

class SceneManager
{
public:
    void push(std::unique_ptr<Scene> scene);
    void pop();
    bool empty() const;

    void handleEvent(const sf::Event& event);
    void update(float dt);
    void draw(sf::RenderWindow& window) const;

private:
    std::vector<std::unique_ptr<Scene>> m_scenes;
};