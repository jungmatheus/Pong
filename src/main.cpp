#include "Bat.h"
#include "Bat.cpp"
#include "Ball.h"
#include "Ball.cpp"
#include <sstream>
#include <cstdlib>
#include <SFML/Graphics.hpp>
#include <optional>


int main() {


    sf::VideoMode vm({1600, 900});
    sf::RenderWindow window(vm, "Pong", sf::State::Fullscreen);

    int score = 0;
    int lives = 3;

    Bat bat(1600/2, 900 - 20);
    sf::Clock clock;

    Ball ball(1600/2, 0);


    sf::Font font;
    font.openFromFile("/home/pannkaka/game_development/Pong/Pong/src/fonts/DS-DIGI.TTF");
    sf::Text hud(font);
    hud.setCharacterSize(75);
    hud.setFillColor(Color::White);
    hud.setPosition({20,20});



    while(window.isOpen()) {


        /* HANDLE THE PLAYER INPUT */

        while (const std::optional event = window.pollEvent())
        {
            // "close requested" event: we close the window
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        if(Keyboard::isKeyPressed(Keyboard::Key::Escape))
            window.close();


        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
            bat.moveLeft();
        else
            bat.stopLeft();

        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
            bat.moveRight();
        else
            bat.stopRight();

        
        /* UPDATE THE OBJECTS */

        sf::Time dt = clock.restart();
        bat.update(dt);
        ball.update(dt);
        std::stringstream ss;
        ss << "Score:" << score << "  Lives:" << lives;
        hud.setString(ss.str());

        // handle ball hitting the bottom
        if (ball.getPosition().position.y> window.getSize().y) {
            ball.reboundBottom();
            lives--;
            if (lives < 1) {
                score = 0;
                lives = 3;
            }
        }

        //handle the ball hitting top
        if (ball.getPosition().position.y < 0) {
            ball.reboundBatOrTop();
            score ++;
        }

        // handle the ball hitting sides
        if (ball.getPosition().position.x < 0 ||
            ball.getPosition().position.x + ball.getPosition().size.x > window.getSize().x
            )
        {
            ball.reboundSides();
        }

        // has the ball hit the bat?
        if (ball.getPosition().findIntersection(bat.getPosition())) {
            ball.reboundBatOrTop();
        }



        /* DRAW THE OBJECTS*/


        window.clear();
        window.draw(hud);
        window.draw(bat.getShape());
        window.draw(ball.getShape());
        window.display();
    }
    return 0;
}



