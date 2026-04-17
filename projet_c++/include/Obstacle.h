#pragma once

// ============================================================
//  Obstacle.h  –  Hiérarchie des obstacles (polymorphisme)
//
//  Obstacle       : classe abstraite de base
//  GroundObstacle : obstacles au sol (barbelés, rochers…)
//  AirObstacle    : obstacles aériens (drones, oiseaux…)
// ============================================================

#include <SFML/Graphics.hpp>
#include "Settings.h"

// ────────────────────────────────────────────────────────────
//  Classe abstraite de base
// ────────────────────────────────────────────────────────────
class Obstacle {
public:
    // Constructeur paramétré
    explicit Obstacle(const sf::Texture& texture,
                      Settings::ObstacleType type,
                      float speed);

    virtual ~Obstacle() = default;

    // ── Interface polymorphe ─────────────────────────────────
    /** Met à jour la position de l'obstacle selon @dt. */
    virtual void update(float dt) = 0;

    /** Dessine l'obstacle sur la fenêtre. */
    virtual void draw(sf::RenderWindow& window) const;

    /** Retourne la boîte englobante utilisée pour les collisions. */
    virtual sf::FloatRect getBounds() const;

    // ── Accesseurs ──────────────────────────────────────────
    Settings::ObstacleType getType()       const { return m_type; }
    bool                   isOffScreen()   const;   // Hors du bord gauche ?
    sf::Vector2f           getPosition()   const { return m_sprite.getPosition(); }

protected:
    sf::Sprite             m_sprite;
    Settings::ObstacleType m_type;
    float                  m_speed;     // Vitesse de déplacement (px/s)
};

// ────────────────────────────────────────────────────────────
//  Obstacle au sol
// ────────────────────────────────────────────────────────────
class GroundObstacle : public Obstacle {
public:
    GroundObstacle(const sf::Texture& texture,
                   Settings::ObstacleType type,
                   float speed);

    /** Déplacement horizontal vers la gauche, posé sur le sol. */
    void update(float dt) override;
};

// ────────────────────────────────────────────────────────────
//  Obstacle aérien
// ────────────────────────────────────────────────────────────
class AirObstacle : public Obstacle {
public:
    AirObstacle(const sf::Texture& texture,
                Settings::ObstacleType type,
                float speed,
                float altitude);   // Hauteur au-dessus du sol (px)

    /** Déplacement horizontal + mouvement vertical sinusoïdal. */
    void update(float dt) override;

private:
    float m_baseY;        // Altitude de référence
    float m_waveTimer;    // Accumulateur de temps pour l'oscillation
    float m_waveAmplitude;// Amplitude de l'oscillation (px)
    float m_waveFrequency;// Fréquence de l'oscillation (rad/s)
};
