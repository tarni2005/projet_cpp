#pragma once

// ============================================================
//  Player.h  –  Classe représentant le joueur
//
//  Responsabilités :
//   - Gérer le sprite et son animation
//   - Traiter les entrées clavier (sauter, se baisser)
//   - Appliquer la gravité et mettre à jour la physique
//   - Maintenir l'état du joueur (vivant / blessé / mort)
//   - Gérer les vies et la période d'invincibilité
// ============================================================

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Settings.h"

class Player {
public:
    // ── Constructeur / Destructeur ───────────────────────────
    explicit Player(const sf::Texture& texture);
    ~Player() = default;

    // ── Mise à jour et rendu ─────────────────────────────────
    /** Traite les événements clavier instantanés (appui). */
    void handleEvent(const sf::Event& event);

    /** Met à jour la physique, l'animation et les timers.
     *  @param dt  Temps écoulé depuis la dernière image (en secondes). */
    void update(float dt);

    /** Dessine le sprite sur la fenêtre. */
    void draw(sf::RenderWindow& window) const;

    // ── Actions ──────────────────────────────────────────────
    void jump();
    void crouch(bool active);

    // ── Gestion des dégâts ───────────────────────────────────
    /** Inflige un point de dégât. Sans effet pendant l'invincibilité. */
    void takeDamage();

    // ── Accesseurs ──────────────────────────────────────────
    sf::FloatRect        getBounds()      const;
    int                  getLives()       const { return m_lives; }
    Settings::PlayerState getState()      const { return m_state; }
    bool                 isOnGround()    const { return m_onGround; }
    bool                 isCrouching()   const { return m_crouching; }
    bool                 isInvincible()  const { return m_invincibleTimer > 0.f; }

    // Position initiale pour réinitialisation
    void reset();

private:
    // ── Composants visuels ────────────────────────────────────
    sf::Sprite m_sprite;

    // ── Physique ─────────────────────────────────────────────
    sf::Vector2f m_velocity;    // Vitesse courante (px/s)
    bool         m_onGround;    // Le joueur touche-t-il le sol ?
    bool         m_crouching;   // Accroupi ?

    // ── État et vie ──────────────────────────────────────────
    Settings::PlayerState m_state;
    int                   m_lives;
    float                 m_invincibleTimer; // Temps restant d'invincibilité (s)

    // ── Animation clignotante lors des dégâts ────────────────
    float m_blinkTimer;
    bool  m_visible;

    // ── Méthodes privées ─────────────────────────────────────
    void applyGravity(float dt);
    void updateAnimation(float dt);
    void clampToGround();
};
