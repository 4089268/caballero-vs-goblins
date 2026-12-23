#include "SceneManager.hpp"
#include <utility>

void SceneManager::push(std::unique_ptr<Scene> scene)
{
    m_scenes.push_back(std::move(scene));
}

void SceneManager::pop()
{
    if(!m_scenes.empty())
    {
        m_scenes.pop_back();
    }
}

bool SceneManager::empty() const
{
   return m_scenes.empty();
}



void SceneManager::handleEvent(const sf::Event& event)
{
    if(!m_scenes.empty())
    {
        m_scenes.back()->handleEvent(event);
    }
}

void SceneManager::update(float dt)
{
    if(!m_scenes.empty())
    {
        m_scenes.back()->update(dt);
    }
}

void SceneManager::draw(sf::RenderWindow& window) const
{
    if(!m_scenes.empty())
    {
        m_scenes.back()->draw(window);
    }
}