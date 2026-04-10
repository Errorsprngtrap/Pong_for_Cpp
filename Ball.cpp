//
// Created by Utilisateur on 10/04/2026.
//

#include "Ball.h"

#include <utility>

Ball::Ball(float speedx, float speedy, float radius, Vector2 position,Vector2 CenterPos) {
    speedX = speedx;
    speedY = speedy;
    ballRadius = radius;
    ballPosition = position;
    ballCenterPos = CenterPos;
    ballBaseSpeed = {speedX,speedY};

}

void Ball::update(float deltaTime) {
    ballPosition.x += speedX * deltaTime;
    ballPosition.y += speedY * deltaTime;
}

void Ball::drawBall() {
    DrawCircle(ballPosition.x,ballPosition.y,ballRadius,WHITE);
}

Vector2 Ball::getBallPosition() {
    return ballPosition;
}

float Ball::getBallRadius() {
    return ballRadius;
}

float Ball::getBallSpeedX() {
    return speedX;
}

float Ball::getBallSpeedY() {
    return speedY;
}

void Ball::BounceOf(char axis) {
    if (axis == 'X') {
        speedX *= -1.05;
    }else {
        speedY *= -1.05;
    }
}

void Ball::resetBallPosition() {
    ballPosition = ballCenterPos;
    speedX = ballBaseSpeed.first;
    speedY = ballBaseSpeed.second;
    if (GetRandomValue(0, 1) == 0) {
        speedX *= -1;
    }

    if (GetRandomValue(0, 1) == 0) {
        speedY *= -1;
    }
}
