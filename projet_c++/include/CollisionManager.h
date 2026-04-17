#pragma once

// ============================================================
//  CollisionManager.h  –  Détection de collisions
//
//  Fournit des méthodes statiques pour tester les chevauchements
//  entre le joueur, les obstacles et l'objectif (bunker).
//  Séparation de la logique de collision du reste du code.
// ============================================================

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "Player.h"
#include "Obstacle.h"

class CollisionManager {
public:
    // Empêcher l'instanciation (classe utilitaire statique)
    CollisionManager() = delete;

    // ── Test AABB (Axis-Aligned Bounding Box) ────────────────
    /** Retourne vrai si les deux rectangles se chevauchent. */
    static bool intersects(const sf::FloatRect& a, const sf::FloatRect& b);

    // ── Vérification joueur ↔ obstacles ─────────────────────
    /**
     * Parcourt le vecteur d'obstacles et appelle player.takeDamage()
     * dès qu'une collision est détectée.
     * @return true si au moins une collision s'est produite.
     */
    static bool checkPlayerObstacles(
        Player& player,
        const std::vector<std::unique_ptr<Obstacle>>& obstacles);

    // ── Vérification joueur ↔ objectif ──────────────────────
    /**
     * Retourne vrai si le joueur atteint la zone du bunker.
     */
    static bool checkPlayerBunker(const Player& player,
                                  const sf::FloatRect& bunkerBounds);
};
