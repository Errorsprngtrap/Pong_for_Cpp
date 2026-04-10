//
// Created by Utilisateur on 10/04/2026.
//

#ifndef PONG_FOR_C___BALL_H
#define PONG_FOR_C___BALL_H


#include "raylib.h"

class Ball {
public:
    Ball(float speedx, float speedy, float radius,Vector2 position);
    void drawBall();
    void resetBallPosition();
    void update(float deltaTime);
private:
    Vector2 ballPosition;
    float speedX;
    float speedY;
    float ballRadius;
};



#endif //PONG_FOR_C___BALL_H
