//
// Created by Utilisateur on 11/04/2026.
//

#include "Paddle.h"
Paddle::Paddle(Rectangle rectangle,float speed,Color color) {
    rect = rectangle;
    rectSpeed = speed;
    paddleColor = color;
}

Rectangle Paddle::getRectangle() {
    return rect;
}

void Paddle::drawRectangle() {
    DrawRectangle(rect.x,rect.y,rect.width,rect.height,paddleColor);
}

void Paddle::updateRectangle(float deltaTime,char sign) {
    if (sign == '+') {
        rect.y += rectSpeed * deltaTime ;
    }else {
        rect.y -= rectSpeed * deltaTime;
    }

}