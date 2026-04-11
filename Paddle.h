//
// Created by Utilisateur on 11/04/2026.
//

#ifndef PONG_FOR_C___PADDLE_H
#define PONG_FOR_C___PADDLE_H
#include <raylib.h>


class Paddle {
private:
    Rectangle rect;
    float rectSpeed;
    Color paddleColor;
public:
    Paddle(Rectangle rect,float speed,Color paddleColor);
    Rectangle getRectangle();
    void updateRectangle(float deltaTime,char sign);
    void drawRectangle();
};



#endif //PONG_FOR_C___PADDLE_H
