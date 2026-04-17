// ============================================================
//  CollisionManager.cpp
// ============================================================

#include "CollisionManager.h"

// ── Test AABB ────────────────────────────────────────────────
bool CollisionManager::intersects(const sf::FloatRect& a, const sf::FloatRect& b) {
    return a.intersects(b);
}

// ── Joueur ↔ Obstacles ───────────────────────────────────────
bool CollisionManager::checkPlayerObstacles(
    Player& player,
    const std::vector<std::unique_ptr<Obstacle>>& obstacles)
{
    // Ignorer si le joueur est déjà invincible ou mort
    if (player.isInvincible() || player.getState() == Settings::PlayerState::DEAD) {
        return false;
    }

    bool hit = false;
    sf::FloatRect playerBounds = player.getBounds();

    for (const auto& obstacle : obstacles) {
        if (intersects(playerBounds, obstacle->getBounds())) {
            player.takeDamage();
            hit = true;
            break; // Un seul dégât par frame
        }
    }

    return hit;
}

// ── Joueur ↔ Bunker ──────────────────────────────────────────
bool CollisionManager::checkPlayerBunker(const Player& player,
                                         const sf::FloatRect& bunkerBounds)
{
    return intersects(player.getBounds(), bunkerBounds);
}
