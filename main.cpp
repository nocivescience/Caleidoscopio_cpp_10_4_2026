#include <SFML/Graphics.hpp>
#include <cmath>
#include <optional>
#include <iostream>
#include <algorithm>

int main() {
    // 1. Crear la ventana (SFML 3 usa sf::VideoMode({ancho, alto}))
    sf::RenderWindow window(sf::VideoMode({1000, 800}), "Caleidoscopio SFML 3 - Ricardo");
    window.setFramerateLimit(60);

    // 2. Lienzo persistente (En SFML 3 se usa resize en lugar de create)
    sf::RenderTexture canvas;
    if (!canvas.resize({1000, 800})) {
        std::cerr << "Error al crear el lienzo" << std::endl;
        return -1;
    }
    canvas.clear(sf::Color::Black);

    // 3. Variables para la Barra de Rango (UI nativa)
    float sliderX = 100.f;
    float grosor = 5.0f;
    bool arrastrandoSlider = false;

    sf::RectangleShape track({200.f, 4.f});
    track.setFillColor(sf::Color(150, 150, 150));
    track.setPosition({50.f, 50.f});

    sf::CircleShape thumb(12.f);
    thumb.setFillColor(sf::Color::White);
    thumb.setOrigin({12.f, 12.f});
    thumb.setPosition({sliderX, 52.f});

    // 4. Parámetros del Caleidoscopio
    const int sectores = 12;
    const float PI = 3.14159265f;

    while (window.isOpen()) {
        // Manejo de Eventos (Sintaxis SFML 3)
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            // Detección de clic para el Slider
            if (const auto* mouseEvent = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouseEvent->button == sf::Mouse::Button::Left) {
                    sf::Vector2f mPos = { (float)mouseEvent->position.x, (float)mouseEvent->position.y };
                    if (thumb.getGlobalBounds().contains(mPos)) {
                        arrastrandoSlider = true;
                    }
                }
            }

            if (event->is<sf::Event::MouseButtonReleased>()) {
                arrastrandoSlider = false;
            }

            // Tecla 'C' para limpiar el lienzo
            if (const auto* keyEvent = event->getIf<sf::Event::KeyPressed>()) {
                if (keyEvent->code == sf::Keyboard::Key::C) {
                    canvas.clear(sf::Color::Black);
                }
            }
        }

        sf::Vector2i mousePos = sf::Mouse::getPosition(window);

        // Lógica del Slider
        if (arrastrandoSlider) {
            sliderX = std::clamp((float)mousePos.x, 50.f, 250.f);
            thumb.setPosition({sliderX, 52.f});
            // Mapeo de 50-250 a 1-40 de grosor
            grosor = 1.0f + ((sliderX - 50.f) / 200.f) * 39.f;
        }

        // Lógica de Dibujo
        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && !arrastrandoSlider) {
            sf::Vector2f centro(500.f, 400.f);
            sf::Vector2f relativo = sf::Vector2f((float)mousePos.x, (float)mousePos.y) - centro;

            for (int i = 0; i < sectores; ++i) {
                float angulo = i * (2.0f * PI / sectores);
                
                // Rotación de coordenadas
                float rx = relativo.x * std::cos(angulo) - relativo.y * std::sin(angulo);
                float ry = relativo.x * std::sin(angulo) + relativo.y * std::cos(angulo);

                sf::CircleShape punto(grosor);
                // Color varía según el sector para efecto visual
                punto.setFillColor(sf::Color(100, 200, (i * 255 / sectores)));
                punto.setOrigin({grosor, grosor});
                punto.setPosition(centro + sf::Vector2f(rx, ry));
                
                canvas.draw(punto);
            }
        }

        // Renderizado Final
        window.clear(sf::Color(20, 20, 20));

        // 1. Mostrar el lienzo con los dibujos
        canvas.display();
        sf::Sprite sprite(canvas.getTexture());
        window.draw(sprite);

        // 2. Mostrar la interfaz (encima de todo)
        window.draw(track);
        window.draw(thumb);

        window.display();
    }

    return 0;
}