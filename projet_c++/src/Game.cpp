// ============================================================
//  Game.cpp  –  Implémentation de la classe Game
// ============================================================

#include "Game.h"
#include <iostream>
#include <stdexcept>
#include <cmath>

// ── Constructeur ─────────────────────────────────────────────
Game::Game()
    : m_window(sf::VideoMode(Settings::WINDOW_WIDTH, Settings::WINDOW_HEIGHT),
               Settings::WINDOW_TITLE,
               sf::Style::Close | sf::Style::Titlebar)
    , m_state(Settings::GameState::MENU)
    , m_spawnTimer(0.f)
    , m_spawnInterval(Settings::OBSTACLE_SPAWN_INTERVAL)
    , m_obstacleSpeed(Settings::OBSTACLE_BASE_SPEED)
    , m_timeRemaining(Settings::GAME_DURATION)
    , m_distanceTraveled(0.f)
    , m_rng(std::random_device{}())
{
    m_window.setFramerateLimit(Settings::FRAMERATE_LIMIT);
    init();
}

// ── Initialisation ────────────────────────────────────────────
void Game::init() {
    loadResources();

    // Créer le joueur
    try {
        m_player = std::make_unique<Player>(
            ResourceManager::getInstance().getTexture("player_run"));
    } catch (const std::exception& e) {
        // En mode test sans assets, créer quand même le joueur
        sf::Texture dummy;
        dummy.create(50, 80);
        m_player = std::make_unique<Player>(dummy);
        std::cerr << "[Game::init] Avertissement : " << e.what() << "\n";
    }

    // Créer le menu
    m_menu = std::make_unique<Menu>(m_window);

    setupHUD();
    setupBunker();
    setupBackground();
}

void Game::loadResources() {
    try {
        ResourceManager::getInstance().loadAll();
    } catch (const std::exception& e) {
        // Ressources non critiques en développement
        std::cerr << "[Game] Avertissement chargement ressources : " << e.what() << "\n";
    }

    // Musique de fond (optionnelle)
    if (m_music.openFromFile("assets/sounds/background.ogg")) {
        m_music.setLoop(true);
        m_music.setVolume(50.f);
    }
}

void Game::setupHUD() {
    sf::Font* font = nullptr;
    try {
        font = &ResourceManager::getInstance().getFont("main");
    } catch (...) { return; }

    // ── Texte du chronomètre ──────────────────────────────────
    m_timerText.setFont(*font);
    m_timerText.setCharacterSize(36);
    m_timerText.setFillColor(sf::Color::White);
    m_timerText.setPosition(Settings::WINDOW_WIDTH / 2.f - 40.f, 10.f);

    // ── Barre de progression ──────────────────────────────────
    constexpr float BAR_WIDTH  = 400.f;
    constexpr float BAR_HEIGHT = 20.f;
    constexpr float BAR_X      = (Settings::WINDOW_WIDTH - BAR_WIDTH) / 2.f;
    constexpr float BAR_Y      = Settings::WINDOW_HEIGHT - 40.f;

    m_progressBar.setSize({BAR_WIDTH, BAR_HEIGHT});
    m_progressBar.setPosition(BAR_X, BAR_Y);
    m_progressBar.setFillColor(sf::Color(50, 50, 50, 200));
    m_progressBar.setOutlineColor(sf::Color::White);
    m_progressBar.setOutlineThickness(2.f);

    m_progressFill.setSize({0.f, BAR_HEIGHT});
    m_progressFill.setPosition(BAR_X, BAR_Y);
    m_progressFill.setFillColor(sf::Color(50, 200, 50));

    // ── Message de fin ────────────────────────────────────────
    m_endMessage.setFont(*font);
    m_endMessage.setCharacterSize(60);
    m_endMessage.setStyle(sf::Text::Bold);
}

void Game::setupBunker() {
    try {
        m_bunker.setTexture(ResourceManager::getInstance().getTexture("bunker"));
    } catch (...) { /* Texture manquante : sprite vide */ }

    sf::FloatRect b = m_bunker.getLocalBounds();
    m_bunker.setOrigin(b.width / 2.f, b.height);
    // Hors écran à droite – sera visible à mesure que la distance diminue
    m_bunker.setPosition(Settings::WINDOW_WIDTH + 200.f, Settings::GROUND_Y);
}

void Game::setupBackground() {
    try {
        m_background.setTexture(ResourceManager::getInstance().getTexture("background"));
        // Étirer sur toute la fenêtre
        sf::FloatRect b = m_background.getLocalBounds();
        m_background.setScale(
            Settings::WINDOW_WIDTH  / b.width,
            Settings::WINDOW_HEIGHT / b.height);
    } catch (...) { /* Fond noir par défaut */ }
}

// ── Réinitialisation pour une nouvelle partie ─────────────────
void Game::resetGame() {
    m_player->reset();
    m_obstacles.clear();
    m_spawnTimer       = 0.f;
    m_spawnInterval    = Settings::OBSTACLE_SPAWN_INTERVAL;
    m_obstacleSpeed    = Settings::OBSTACLE_BASE_SPEED;
    m_timeRemaining    = Settings::GAME_DURATION;
    m_distanceTraveled = 0.f;
    m_bunker.setPosition(Settings::WINDOW_WIDTH + 200.f, Settings::GROUND_Y);
}

// ════════════════════════════════════════════════════════════
//  Boucle principale
// ════════════════════════════════════════════════════════════

void Game::run() {
    m_music.play();

    while (m_window.isOpen()) {
        float dt = m_clock.restart().asSeconds();
        // Plafonner le delta-time pour éviter les sauts lors des pauses
        if (dt > 0.1f) dt = 0.1f;

        processEvents();
        update(dt);
        render();
    }
}

// ── Traitement des événements ─────────────────────────────────
void Game::processEvents() {
    sf::Event event;
    while (m_window.pollEvent(event)) {
        // Fermeture de la fenêtre (bouton X)
        if (event.type == sf::Event::Closed) {
            m_window.close();
            return;
        }
        // Touche Échap globale
        if (event.type == sf::Event::KeyPressed &&
            event.key.code == sf::Keyboard::Escape) {
            if (m_state == Settings::GameState::PLAYING) {
                m_state = Settings::GameState::MENU;
                return;
            }
            if (m_state == Settings::GameState::ABOUT) {
                m_state = Settings::GameState::MENU;
                return;
            }
        }

        // Déléguer selon l'état
        switch (m_state) {
            case Settings::GameState::MENU:
                processEventsMenu(event);
                break;
            case Settings::GameState::PLAYING:
                processEventsPlaying(event);
                break;
            case Settings::GameState::GAME_OVER:
            case Settings::GameState::VICTORY:
                processEventsEndScreen(event);
                break;
            default:
                break;
        }
    }
}

void Game::processEventsMenu(const sf::Event& event) {
    Menu::Action action = m_menu->handleEvent(event);
    switch (action) {
        case Menu::Action::PLAY:
            resetGame();
            m_state = Settings::GameState::PLAYING;
            break;
        case Menu::Action::ABOUT:
            m_state = Settings::GameState::ABOUT;
            break;
        case Menu::Action::QUIT:
            m_window.close();
            break;
        default:
            break;
    }
}

void Game::processEventsPlaying(const sf::Event& event) {
    m_player->handleEvent(event);
}

void Game::processEventsEndScreen(const sf::Event& event) {
    // Appuyer sur Entrée : retour au menu
    if (event.type == sf::Event::KeyPressed &&
        event.key.code == sf::Keyboard::Return) {
        m_state = Settings::GameState::MENU;
    }
}

// ── Mise à jour ───────────────────────────────────────────────
void Game::update(float dt) {
    if (m_state == Settings::GameState::PLAYING) {
        updatePlaying(dt);
    }
}

void Game::updatePlaying(float dt) {
    // ── Compte à rebours ──────────────────────────────────────
    m_timeRemaining -= dt;
    if (m_timeRemaining <= 0.f) {
        m_timeRemaining = 0.f;
        m_state = Settings::GameState::GAME_OVER;
        playEndSound(false);
        return;
    }

    // ── Distance parcourue (simulation de défilement) ─────────
    m_distanceTraveled += Settings::PLAYER_SPEED * dt;

    // ── Mise à jour du joueur ─────────────────────────────────
    m_player->update(dt);

    // Vérifier si le joueur est mort (vies = 0)
    if (m_player->getState() == Settings::PlayerState::DEAD) {
        m_state = Settings::GameState::GAME_OVER;
        playEndSound(false);
        return;
    }

    // ── Génération d'obstacles ────────────────────────────────
    m_spawnTimer += dt;
    if (m_spawnTimer >= m_spawnInterval) {
        spawnObstacle();
        m_spawnTimer = 0.f;

        // Accélérer progressivement
        m_obstacleSpeed += Settings::OBSTACLE_SPEED_INCREMENT;
        m_spawnInterval  = std::max(
            Settings::OBSTACLE_MIN_INTERVAL,
            m_spawnInterval - 0.05f);
    }

    // ── Mise à jour des obstacles ─────────────────────────────
    for (auto& obs : m_obstacles) {
        obs->update(dt);
    }

    // Supprimer les obstacles hors écran
    m_obstacles.erase(
        std::remove_if(m_obstacles.begin(), m_obstacles.end(),
            [](const std::unique_ptr<Obstacle>& o) { return o->isOffScreen(); }),
        m_obstacles.end());

    // ── Détection de collisions ───────────────────────────────
    CollisionManager::checkPlayerObstacles(*m_player, m_obstacles);

    // ── Déplacer le bunker (il approche à mesure qu'on avance) ─
    float progress = m_distanceTraveled / Settings::TOTAL_DISTANCE;
    float bunkerX  = Settings::WINDOW_WIDTH + 200.f
                     - progress * (Settings::WINDOW_WIDTH + 400.f);
    m_bunker.setPosition(bunkerX, Settings::GROUND_Y);

    // ── Victoire : le joueur atteint le bunker ─────────────────
    if (CollisionManager::checkPlayerBunker(*m_player, m_bunker.getGlobalBounds())) {
        m_state = Settings::GameState::VICTORY;
        playEndSound(true);
        return;
    }

    // ── Mise à jour du HUD ────────────────────────────────────
    updateHUD();
}

// ── Spawn d'un obstacle aléatoire ─────────────────────────────
void Game::spawnObstacle() {
    // Choisir un type au hasard
    std::uniform_int_distribution<int> dist(0, 3);
    int typeIndex = dist(m_rng);
    auto type = static_cast<Settings::ObstacleType>(typeIndex);

    std::string textureId;
    switch (type) {
        case Settings::ObstacleType::BARBED_WIRE: textureId = "barbed_wire"; break;
        case Settings::ObstacleType::ROCK:        textureId = "rock";        break;
        case Settings::ObstacleType::DRONE:       textureId = "drone";       break;
        case Settings::ObstacleType::BIRD:        textureId = "bird";        break;
    }

    try {
        sf::Texture& tex = ResourceManager::getInstance().getTexture(textureId);

        if (type == Settings::ObstacleType::BARBED_WIRE ||
            type == Settings::ObstacleType::ROCK) {
            // Obstacle au sol
            m_obstacles.push_back(
                std::make_unique<GroundObstacle>(tex, type, m_obstacleSpeed));
        } else {
            // Obstacle aérien – altitude aléatoire entre 100 et 250 px
            std::uniform_real_distribution<float> altDist(100.f, 250.f);
            float altitude = altDist(m_rng);
            m_obstacles.push_back(
                std::make_unique<AirObstacle>(tex, type, m_obstacleSpeed, altitude));
        }
    } catch (const std::exception& e) {
        std::cerr << "[Game::spawnObstacle] " << e.what() << "\n";
    }
}

// ── Mise à jour du HUD ────────────────────────────────────────
void Game::updateHUD() {
    // Chronomètre
    int seconds = static_cast<int>(m_timeRemaining);
    m_timerText.setString("Temps : " + std::to_string(seconds) + "s");

    // Changer la couleur en rouge si moins de 10 secondes
    m_timerText.setFillColor(seconds < 10 ? sf::Color::Red : sf::Color::White);

    // Barre de progression
    float progress = std::min(m_distanceTraveled / Settings::TOTAL_DISTANCE, 1.f);
    constexpr float BAR_WIDTH = 400.f;
    m_progressFill.setSize({BAR_WIDTH * progress, m_progressFill.getSize().y});
}

// ── Son de fin ────────────────────────────────────────────────
void Game::playEndSound(bool victory) {
    try {
        auto& rm = ResourceManager::getInstance();
        m_endSound.setBuffer(
            rm.getSoundBuffer(victory ? "victory" : "gameover"));
        m_endSound.play();
    } catch (...) { /* Son optionnel */ }
}

// ════════════════════════════════════════════════════════════
//  Rendu
// ════════════════════════════════════════════════════════════

void Game::render() {
    m_window.clear(sf::Color(20, 20, 35)); // Fond foncé par défaut

    renderBackground();

    switch (m_state) {
        case Settings::GameState::MENU:
            m_menu->draw();
            break;

        case Settings::GameState::ABOUT:
            m_menu->drawAbout();
            break;

        case Settings::GameState::PLAYING:
            renderPlaying();
            renderHUD();
            break;

        case Settings::GameState::GAME_OVER:
        case Settings::GameState::VICTORY:
            renderPlaying();  // Afficher la scène en arrière-plan
            renderHUD();
            renderEndScreen();
            break;
    }

    m_window.display();
}

void Game::renderBackground() {
    m_window.draw(m_background);

    // Ligne de sol
    sf::RectangleShape ground(
        sf::Vector2f(static_cast<float>(Settings::WINDOW_WIDTH), 5.f));
    ground.setPosition(0.f, Settings::GROUND_Y);
    ground.setFillColor(sf::Color(100, 80, 60));
    m_window.draw(ground);
}

void Game::renderPlaying() {
    // Bunker
    m_window.draw(m_bunker);

    // Obstacles
    for (const auto& obs : m_obstacles) {
        obs->draw(m_window);
    }

    // Joueur
    m_player->draw(m_window);
}

void Game::renderHUD() {
    // Chronomètre
    m_window.draw(m_timerText);

    // Barre de progression
    m_window.draw(m_progressBar);
    m_window.draw(m_progressFill);

    // Vies (icônes cœur)
    try {
        sf::Texture& fullHeart  = ResourceManager::getInstance().getTexture("heart_full");
        sf::Texture& emptyHeart = ResourceManager::getInstance().getTexture("heart_empty");

        for (int i = 0; i < Settings::PLAYER_MAX_LIVES; ++i) {
            sf::Sprite heart;
            heart.setTexture(i < m_player->getLives() ? fullHeart : emptyHeart);
            heart.setScale(0.05f, 0.05f); // Ajuster selon la taille des textures
            heart.setPosition(20.f + i * 45.f, 15.f);
            m_window.draw(heart);
        }
    } catch (...) {
        // Fallback texte si les icônes manquent
        try {
            sf::Text livesText;
            livesText.setFont(ResourceManager::getInstance().getFont("main"));
            livesText.setCharacterSize(28);
            livesText.setFillColor(sf::Color::Red);
            livesText.setString("Vies : " + std::to_string(m_player->getLives()));
            livesText.setPosition(20.f, 15.f);
            m_window.draw(livesText);
        } catch (...) { /* Police manquante */ }
    }
}

void Game::renderEndScreen() {
    // Voile semi-transparent
    sf::RectangleShape overlay(sf::Vector2f(
        static_cast<float>(Settings::WINDOW_WIDTH),
        static_cast<float>(Settings::WINDOW_HEIGHT)));
    overlay.setFillColor(sf::Color(0, 0, 0, 160));
    m_window.draw(overlay);

    // Message principal
    bool victory = (m_state == Settings::GameState::VICTORY);
    m_endMessage.setString(victory ? "VICTOIRE !" : "GAME OVER");
    m_endMessage.setFillColor(victory ? sf::Color(255, 215, 0) : sf::Color::Red);

    sf::FloatRect msgBounds = m_endMessage.getLocalBounds();
    m_endMessage.setOrigin(msgBounds.width / 2.f, msgBounds.height / 2.f);
    m_endMessage.setPosition(Settings::WINDOW_WIDTH / 2.f, Settings::WINDOW_HEIGHT / 2.f - 60.f);
    m_window.draw(m_endMessage);

    // Sous-titre
    try {
        sf::Text sub;
        sub.setFont(ResourceManager::getInstance().getFont("main"));
        sub.setCharacterSize(28);
        sub.setFillColor(sf::Color::White);
        sub.setString("Appuyez sur Entree pour revenir au menu");
        sf::FloatRect sb = sub.getLocalBounds();
        sub.setOrigin(sb.width / 2.f, sb.height / 2.f);
        sub.setPosition(Settings::WINDOW_WIDTH / 2.f,
                        Settings::WINDOW_HEIGHT / 2.f + 40.f);
        m_window.draw(sub);
    } catch (...) { /* Police manquante */ }
}
