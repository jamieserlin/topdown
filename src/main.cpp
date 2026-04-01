#include "Game.h"
#include <SFML/Graphics.hpp>
#include <iostream>

int main()
{
  std::cout << "You should see a window that opens as well as this writing to "
               "console..."
            << std::endl;

  sf::RenderWindow window(
    sf::VideoMode(1920, 1080), "EscapeMyCRYPT", sf::Style::Fullscreen);
  window.setFramerateLimit(60);

  sf::Mouse mouse;
  Game game(window);

  if (!game.init())
  {
    return 0;
  }


  sf::Clock clock;


  while (window.isOpen())
  {
    sf::Time time = clock.restart();
    float dt      = time.asSeconds();

    sf::Event event;
    while (window.pollEvent(event)) //processing inputs
    {
      if (event.type == sf::Event::Closed)
        window.close();

      if (event.type == sf::Event::KeyPressed)
      {
        game.keyPressed(event);
      }
      if (event.type == sf::Event::MouseButtonPressed)
      {
        sf::Vector2f mouse_pos =
          static_cast<sf::Vector2f>(mouse.getPosition(window));

        game.mousePressed(event, mouse_pos);
      }
    }

    game.update(dt); // game plays.. yay!

    window.clear();

    game.render();
    window.display();
  }
  return 0;
}
