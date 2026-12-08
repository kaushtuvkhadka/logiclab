#include <SFML/Graphics.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Event.hpp>

#include "imgui.h"
#include "imgui-SFML.h"

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({900, 650}),
        "SFML 3 + Dear ImGui"
    );
    window.setFramerateLimit(60);

    if (!ImGui::SFML::Init(window))
    {
        return 1;
    }

    sf::Clock deltaClock;
    sf::CircleShape circle(70.0f);
    circle.setFillColor(sf::Color(80, 170, 240));
    circle.setPosition({80.0f, 350.0f});

    int clickCount = 0;
    bool showAnotherWindow = false;

    while (window.isOpen())
    {
        while (const auto event = window.pollEvent())
        {
            ImGui::SFML::ProcessEvent(window, *event);

            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }

        ImGui::SFML::Update(window, deltaClock.restart());

        ImGui::Begin("Hello from ImGui-SFML");
        ImGui::Text("SFML 3 and Dear ImGui are both running.");
        ImGui::Separator();
        ImGui::Text("This panel is rendered by Dear ImGui.");

        if (ImGui::Button("Click me"))
        {
            ++clickCount;
        }
        ImGui::SameLine();
        ImGui::Text("Button clicks: %d", clickCount);

        ImGui::Checkbox("Show another window", &showAnotherWindow);

        ImGui::End();

        if (showAnotherWindow)
        {
            ImGui::Begin("Another ImGui window", &showAnotherWindow);
            ImGui::Text("You can create as many UI windows as you need.");
            ImGui::End();
        }

        window.clear(sf::Color(28, 32, 42));
        window.draw(circle);
        ImGui::SFML::Render(window);
        window.display();
    }

    ImGui::SFML::Shutdown();
    return 0;
}
