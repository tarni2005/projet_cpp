// ============================================================
//  Menu.cpp
// ============================================================

#include "Menu.h"
#include "ResourceManager.h"

// ── Constructeur ─────────────────────────────────────────────
Menu::Menu(sf::RenderWindow& window)
    : m_window(window)
    , m_selectedIndex(0)
{
    sf::Font& font = ResourceManager::getInstance().getFont("main");

    // ── Titre ────────────────────────────────────────────────
    m_title.setFont(font);
    m_title.setString("JEU DE CACHETTE");
    m_title.setCharacterSize(72);
    m_title.setFillColor(sf::Color(255, 200, 50));
    m_title.setStyle(sf::Text::Bold);
    // Centrer horizontalement
    sf::FloatRect tb = m_title.getLocalBounds();
    m_title.setOrigin(tb.width / 2.f, tb.height / 2.f);
    m_title.setPosition(Settings::WINDOW_WIDTH / 2.f, 180.f);

    // ── Options ──────────────────────────────────────────────
    initItems();

    // ── Texte "À propos" ─────────────────────────────────────
    m_aboutText.setFont(font);
    m_aboutText.setCharacterSize(24);
    m_aboutText.setFillColor(sf::Color::White);
    m_aboutText.setString(
        "JEU DE CACHETTE 2D\n\n"
        "Courez jusqu'au bunker avant la fin du temps imparti.\n"
        "Evitez les obstacles au sol (barbelés, rochers)\n"
        "et en l'air (drones, oiseaux).\n\n"
        "Controles :\n"
        "  Espace / Fleche Haut  -> Sauter\n"
        "  Fleche Bas            -> Se baisser\n\n"
        "Vous avez 3 vies. Bonne chance !\n\n"
        "Appuyez sur Echap pour revenir au menu."
    );
    m_aboutText.setPosition(150.f, 150.f);
}

// ── Initialisation des items du menu ─────────────────────────
void Menu::initItems() {
    sf::Font& font = ResourceManager::getInstance().getFont("main");
    const std::vector<std::string> labels = {"Jouer", "A propos", "Quitter"};

    m_items.clear();
    float startY = 350.f;
    float spacing = 80.f;

    for (std::size_t i = 0; i < labels.size(); ++i) {
        sf::Text item;
        item.setFont(font);
        item.setString(labels[i]);
        item.setCharacterSize(48);

        sf::FloatRect b = item.getLocalBounds();
        item.setOrigin(b.width / 2.f, b.height / 2.f);
        item.setPosition(Settings::WINDOW_WIDTH / 2.f,
                         startY + static_cast<float>(i) * spacing);

        m_items.push_back(item);
    }
    updateColors();
}

// ── Mise à jour des couleurs selon la sélection ──────────────
void Menu::updateColors() {
    for (int i = 0; i < static_cast<int>(m_items.size()); ++i) {
        if (i == m_selectedIndex) {
            m_items[i].setFillColor(sf::Color(255, 215, 0));     // Or
            m_items[i].setStyle(sf::Text::Bold | sf::Text::Underlined);
        } else {
            m_items[i].setFillColor(sf::Color(200, 200, 200));
            m_items[i].setStyle(sf::Text::Regular);
        }
    }
}

// ── Gestion des événements ────────────────────────────────────
Menu::Action Menu::handleEvent(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        switch (event.key.code) {
            case sf::Keyboard::Up:
                m_selectedIndex = (m_selectedIndex - 1 + static_cast<int>(m_items.size()))
                                  % static_cast<int>(m_items.size());
                updateColors();
                break;

            case sf::Keyboard::Down:
                m_selectedIndex = (m_selectedIndex + 1)
                                  % static_cast<int>(m_items.size());
                updateColors();
                break;

            case sf::Keyboard::Return:
                switch (m_selectedIndex) {
                    case 0: return Action::PLAY;
                    case 1: return Action::ABOUT;
                    case 2: return Action::QUIT;
                    default: break;
                }
                break;

            default:
                break;
        }
    }
    return Action::NONE;
}

// ── Rendu du menu ─────────────────────────────────────────────
void Menu::draw() {
    // Fond semi-transparent
    sf::RectangleShape bg(sf::Vector2f(
        static_cast<float>(Settings::WINDOW_WIDTH),
        static_cast<float>(Settings::WINDOW_HEIGHT)));
    bg.setFillColor(sf::Color(0, 0, 0, 180));
    m_window.draw(bg);

    m_window.draw(m_title);

    for (const auto& item : m_items) {
        m_window.draw(item);
    }
}

// ── Rendu de l'écran "À propos" ───────────────────────────────
void Menu::drawAbout() {
    sf::RectangleShape bg(sf::Vector2f(
        static_cast<float>(Settings::WINDOW_WIDTH),
        static_cast<float>(Settings::WINDOW_HEIGHT)));
    bg.setFillColor(sf::Color(0, 0, 0, 210));
    m_window.draw(bg);

    m_window.draw(m_aboutText);
}
