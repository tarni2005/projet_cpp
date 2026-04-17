// ============================================================
//  Obstacle.cpp
// ============================================================

#include "Obstacle.h"
#include <cmath>

// ════════════════════════════════════════════════════════════
//  Obstacle (base)
// ════════════════════════════════════════════════════════════

Obstacle::Obstacle(const sf::Texture& texture,
                   Settings::ObstacleType type,
                   float speed)
    : m_type(type)
    , m_speed(speed)
{
    m_sprite.setTexture(texture);

    // Ancrer l'origine en bas au centre
    sf::FloatRect b = m_sprite.getLocalBounds();
    m_sprite.setOrigin(b.width / 2.f, b.height);

    // Positionner hors écran à droite (sera précisé par les sous-classes)
    m_sprite.setPosition(Settings::OBSTACLE_SPAWN_X, Settings::GROUND_Y);
}

void Obstacle::draw(sf::RenderWindow& window) const {
    window.draw(m_sprite);
}

sf::FloatRect Obstacle::getBounds() const {
    // Réduire légèrement la boîte pour des collisions plus équitables
    sf::FloatRect bounds = m_sprite.getGlobalBounds();
    constexpr float MARGIN = 8.f;
    bounds.left   += MARGIN;
    bounds.top    += MARGIN;
    bounds.width  -= 2.f * MARGIN;
    bounds.height -= 2.f * MARGIN;
    return bounds;
}

bool Obstacle::isOffScreen() const {
    return m_sprite.getPosition().x < -100.f;
}

// ════════════════════════════════════════════════════════════
//  GroundObstacle
// ════════════════════════════════════════════════════════════

GroundObstacle::GroundObstacle(const sf::Texture& texture,
                               Settings::ObstacleType type,
                               float speed)
    : Obstacle(texture, type, speed)
{
    // Positionné au sol par la classe de base
    m_sprite.setPosition(Settings::OBSTACLE_SPAWN_X, Settings::GROUND_Y);
}

void GroundObstacle::update(float dt) {
    // Déplacement de droite à gauche à vitesse constante
    m_sprite.move(-m_speed * dt, 0.f);
}

// ════════════════════════════════════════════════════════════
//  AirObstacle
// ════════════════════════════════════════════════════════════

AirObstacle::AirObstacle(const sf::Texture& texture,
                         Settings::ObstacleType type,
                         float speed,
                         float altitude)
    : Obstacle(texture, type, speed)
    , m_waveTimer(0.f)
    , m_waveAmplitude(20.f)
    , m_waveFrequency(2.5f)
{
    m_baseY = Settings::GROUND_Y - altitude;
    m_sprite.setPosition(Settings::OBSTACLE_SPAWN_X, m_baseY);
}

void AirObstacle::update(float dt) {
    // Déplacement horizontal
    m_sprite.move(-m_speed * dt, 0.f);

    // Oscillation sinusoïdale verticale
    m_waveTimer += dt;
    float newY = m_baseY + m_waveAmplitude * std::sin(m_waveFrequency * m_waveTimer);
    m_sprite.setPosition(m_sprite.getPosition().x, newY);
}
