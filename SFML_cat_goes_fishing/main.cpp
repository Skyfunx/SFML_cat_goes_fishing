#include <SFML/Graphics.hpp>
#include <algorithm>

int main() {
    auto desktop = sf::VideoMode::getDesktopMode();
    sf::RenderWindow window(sf::VideoMode(desktop.width, desktop.height), "Lodka na wodzie");
    window.setVerticalSyncEnabled(true);

    const float W = static_cast<float>(desktop.width);
    const float H = static_cast<float>(desktop.height);

    // Podzial na niebo i wode
    const float horizon = H * 0.45f;      // gdzie zaczyna sie woda
    const float waterTop = horizon;       // y tafli

    sf::RectangleShape sky({ W, horizon });
    sky.setPosition(0.f, 0.f);
    sky.setFillColor(sf::Color(120, 180, 255));

    sf::RectangleShape water({ W, H - horizon });
    water.setPosition(0.f, horizon);
    water.setFillColor(sf::Color(30, 90, 160));

    // £ÓDKA: zrobimy "model" w lokalnych wspó³rzêdnych, a potem ustawimy pozycjê ca³ego modelu.
    // Kad³ub jako trapez (convex)
    sf::ConvexShape hull;
    hull.setPointCount(4);
    hull.setPoint(0, { -60.f,  0.f });   // lewy gorny
    hull.setPoint(1, { 60.f,  0.f });   // prawy gorny
    hull.setPoint(2, { 40.f,  25.f });  // prawy dolny
    hull.setPoint(3, { -40.f,  25.f });  // lewy dolny
    hull.setFillColor(sf::Color(110, 60, 20));

    float boatScale = 3.0f; //skala ³ódki

    sf::Texture catTex;
    if (!catTex.loadFromFile("kot_sprite.png")) return 1;
    catTex.setSmooth(false); // pixel-art: bez rozmycia

    sf::Sprite cat(catTex);
    cat.setOrigin(32.f, 32.f);     // œrodek sprita 64x64
    float catScale = 0.06f;         // jeœli chcesz, mo¿esz zmieniæ (np. 0.9f)
    cat.setScale(catScale, catScale);


    // Zgrupujemy elementy w transformacji: pozycja ³ódki = (boatX, boatY)
    float boatX = W * 0.5f;
    float boatY = waterTop + 10.f;      // trochê “w” wodzie

    float boatSpeed = 420.f;            // px/s

    sf::Clock clock;

    while (window.isOpen()) {
        sf::Event e;
        while (window.pollEvent(e)) {
            if (e.type == sf::Event::Closed) window.close();
            if (e.type == sf::Event::KeyPressed && e.key.code == sf::Keyboard::Escape)
                window.close();
        }

        float dt = clock.restart().asSeconds();

        // Sterowanie (A/D lub strzalki)
        float dir = 0.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
            dir -= 1.f;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
            dir += 1.f;
        }

        boatX += dir * boatSpeed * dt;

        // Ogranicz ruch do ekranu (z marginesem na szerokosc kadluba)
        float margin = 80.f * boatScale;
        boatX = std::clamp(boatX, margin, W - margin);

        // Lekki “bujak” na fali (prosta animacja sinusem)
        static float t = 0.f;
        t += dt;
        float bob = std::sin(t * 2.0f) * 3.0f;     // góra-dó³
        float tilt = std::sin(t * 1.3f) * 2.0f;    // przechy³ stopnie

        // Ustawiamy transformacjê dla elementów ³ódki:
		

        sf::Transform T;
        T.translate(boatX, boatY + bob);
        T.rotate(tilt); // obrót wokó³ (0,0) - czyli naszego "punktu bazowego" przy tafli
        T.scale(boatScale, boatScale);

        // (0,0) traktujemy jako punkt przy tafli - kad³ub ma górê na y=0, dó³ na y=25
        // ¯agiel i maszt s¹ nad tafl¹ (ujemne y).

        window.clear();
        window.draw(sky);
        window.draw(water);

        sf::Vector2f catOffsetLocal(+55.f, -10.f); // +X = przód, Y ujemne = wy¿ej nad tafl¹

        cat.setPosition(catOffsetLocal);

        

        // Rysowanie ³ódki z transformacj¹
        window.draw(hull, T);
        cat.setPosition({ -10.f, -45.f }); // +X = przód, -Y = wy¿ej (nad tafl¹)
        window.draw(cat, sf::RenderStates(T)); // <- kot jedzie razem z ³ódk¹

        window.display();
    }
}
