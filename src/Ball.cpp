#include "Ball.h"

Ball::Ball(float StartX, float StartY) {
    m_Position.x = StartX;
    m_Position.y = StartY;

    m_Shape.setSize(sf::Vector2f(10,10));
    m_Shape.setPosition(m_Position);
}

FloatRect Ball::getPosition() {
    return m_Shape.getGlobalBounds();
}

RectangleShape Ball::getShape() {
    return m_Shape;
}

float Ball::getXVelocity() {
    return m_DirectionX;
}

void Ball::reboundSides() {
    m_DirectionX = -m_DirectionX;
}

void Ball::reboundBatOrTop() {
    m_DirectionY = -m_DirectionY;
}

void Ball::reboundBottom() {
    m_Position.y = 0;
    m_Position.x = 0;
    m_DirectionY = -m_DirectionY;
}

void Ball::update(Time dt) {
    m_Position.y += m_DirectionY * m_Speed * dt.asSeconds();
    m_Position.x += m_DirectionX * m_Speed * dt.asSeconds();

    m_Shape.setPosition(m_Position);
}

