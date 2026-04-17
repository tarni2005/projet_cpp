// ============================================================
//  Player.cpp
// ============================================================

#include "Player.h"
#include "ResourceManager.h"
#include <iostream>

// ── Constructeur ─────────────────────────────────────────────
Player::Player(const sf::Texture& texture)
    : m_velocity(0.f, 0.f)
    , m_onGround(true)
    , m_crouching(false)
    , m_state(Settings::PlayerState::ALIVE)
    , m_lives(Settings::PLAYER_MAX_LIVES)
    , m_invincibleTimer(0.f)
    , m_blinkTimer(0.f)
    , m_visible(true)
{
    m_sprite.setTexture(texture);

    // Centrer l'origine sur le bas du sprite pour faciliter la détection sol
    sf::FloatRect bounds = m_sprite.getLocalBounds();
    m_sprite.setOrigin(bounds.width / 2.f, bounds.height);

    // Position initiale : à gauche de l'écran, posé sur le sol
    m_sprite.setPosition(150.f, Settings::GROUND_Y);
}

// ── Réinitialisation ─────────────────────────────────────────
void Player::reset() {
    m_velocity      = {0.f, 0.f};
    m_onGround      = true;
    m_crouching     = false;
    m_state         = Settings::PlayerState::ALIVE;
    m_lives         = Settings::PLAYER_MAX_LIVES;
    m_invincibleTimer = 0.f;
    m_visible       = true;
    m_sprite.setScale(1.f, 1.f);
    m_sprite.setPosition(150.f, Settings::GROUND_Y);
}

// ── Gestion des événements ────────────────────────────────────
void Player::handleEvent(const sf::Event& event) {
    if (m_state == Settings::PlayerState::DEAD) return;

    if (event.type == sf::Event::KeyPressed) {
        // Saut : Flèche Haut ou Espace
        if ((event.key.code == sf::Keyboard::Up ||
             event.key.code == sf::Keyboard::Space) && m_onGround) {
            jump();
        }
        // Se baisser : Flèche Bas
        if (event.key.code == sf::Keyboard::Down) {
            crouch(true);
        }
    }
    if (event.type == sf::Event::KeyReleased) {
        if (event.key.code == sf::Keyboard::Down) {
            crouch(false);
        }
    }
}

// ── Mise à jour ───────────────────────────────────────────────
void Player::update(float dt) {
    if (m_state == Settings::PlayerState::DEAD) return;

    // Physique (gravité + déplacement vertical)
    applyGravity(dt);

    // Mise à jour de l'invincibilité et du clignotement
    if (m_invincibleTimer > 0.f) {
        m_invincibleTimer -= dt;
        m_blinkTimer      += dt;

        // Faire clignoter toutes les 0,1 s
        if (m_blinkTimer >= 0.1f) {
            m_visible    = !m_visible;
            m_blinkTimer = 0.f;
        }
        if (m_invincibleTimer <= 0.f) {
            m_invincibleTimer = 0.f;
            m_visible         = true; // Assurer la visibilité à la fin
        }
    }

    // Retour à l'état ALIVE après avoir été HURT (une fois l'invincibilité expirée)
    if (m_state == Settings::PlayerState::HURT && m_invincibleTimer <= 0.f) {
        m_state = Settings::PlayerState::ALIVE;
    }

    // Animation
    updateAnimation(dt);
}

// ── Rendu ─────────────────────────────────────────────────────
void Player::draw(sf::RenderWindow& window) const {
    if (m_visible) {
        window.draw(m_sprite);
    }
}

// ── Actions publiques ─────────────────────────────────────────
void Player::jump() {
    if (m_onGround && !m_crouching) {
        m_velocity.y = Settings::PLAYER_JUMP_FORCE;
        m_onGround   = false;

        // Jouer le son de saut
        try {
            static sf::Sound jumpSound;
            jumpSound.setBuffer(ResourceManager::getInstance().getSoundBuffer("jump"));
            jumpSound.play();
        } catch (...) { /* Son optionnel */ }
    }
}

void Player::crouch(bool active) {
    // On ne peut pas s'accroupir en l'air
    if (!m_onGround && active) return;

    m_crouching = active;
    if (active) {
        m_sprite.setScale(1.f, Settings::PLAYER_CROUCH_SCALE);
    } else {
        m_sprite.setScale(1.f, 1.f);
    }
}

// ── Gestion des dégâts ────────────────────────────────────────
void Player::takeDamage() {
    // Ignorer si déjà invincible
    if (m_invincibleTimer > 0.f) return;

    --m_lives;

    if (m_lives <= 0) {
        m_lives = 0;
        m_state = Settings::PlayerState::DEAD;
    } else {
        m_state           = Settings::PlayerState::HURT;
        m_invincibleTimer = Settings::PLAYER_INVINCIBLE_DURATION;
        m_blinkTimer      = 0.f;

        // Jouer le son de dégâts
        try {
            static sf::Sound hurtSound;
            hurtSound.setBuffer(ResourceManager::getInstance().getSoundBuffer("hurt"));
            hurtSound.play();
        } catch (...) { /* Son optionnel */ }
    }
}

// ── Accesseur de la boîte englobante ─────────────────────────
sf::FloatRect Player::getBounds() const {
    return m_sprite.getGlobalBounds();
}

// ── Méthodes privées ─────────────────────────────────────────

void Player::applyGravity(float dt) {
    // Appliquer la gravité uniquement si le joueur est en l'air
    if (!m_onGround) {
        m_velocity.y += Settings::GRAVITY * dt;
    }

    // Déplacer le sprite verticalement
    m_sprite.move(0.f, m_velocity.y * dt);

    // Vérifier le contact avec le sol
    clampToGround();
}

void Player::clampToGround() {
    float posY = m_sprite.getPosition().y;
    if (posY >= Settings::GROUND_Y) {
        m_sprite.setPosition(m_sprite.getPosition().x, Settings::GROUND_Y);
        m_velocity.y = 0.f;
        m_onGround   = true;

        // Si on atterrit, s'assurer que l'accroupi est cohérent
        // (le joueur peut se baisser uniquement au sol)
    }
}

void Player::updateAnimation(float /*dt*/) {
    // Dans une version complète, cette méthode gérerait les frames d'animation.
    // Ici on change simplement la texture selon l'état.
    auto& rm = ResourceManager::getInstance();

    try {
        if (m_state == Settings::PlayerState::HURT) {
            m_sprite.setTexture(rm.getTexture("player_hurt"));
        } else if (!m_onGround) {
            m_sprite.setTexture(rm.getTexture("player_jump"));
        } else if (m_crouching) {
            m_sprite.setTexture(rm.getTexture("player_crouch"));
        } else {
            m_sprite.setTexture(rm.getTexture("player_run"));
        }
    } catch (...) { /* Textures non chargées en mode test */ }
}
