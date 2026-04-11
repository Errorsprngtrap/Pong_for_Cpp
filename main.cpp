#include "raylib.h"
#include "Ball.h"
#include "Paddle.h"

//Finished Version of the game
int main() {
    //create window
    InitWindow(1280, 720, "Pong");

    //start audio input
    InitAudioDevice();
    Sound bounceSound = LoadSound("assets/sounds/bounce.wav");
    Sound scorePoint = LoadSound("assets/sounds/Point.wav");

    //score thing
    int scorePlr = 0;
    int scoreAI = 0;

    //paddle info
    float paddleYPlr = GetScreenHeight()/2;
    Paddle playerPaddle = {{100,paddleYPlr,25,200},205,RED};

    float paddleYAI = GetScreenHeight()/2;
    Paddle aiPaddle = {{1160,paddleYAI,25,200},205,YELLOW};

    //ball info
    const float BallX = GetScreenWidth()/2;
    const float BallY = GetScreenHeight()/2;
    Vector2 circlePos = {BallX,BallY};

    Ball ball = {300.0,300.0,10,circlePos,circlePos};
    ball.resetBallPosition();

    float timerwait = .0;
    bool Won = false;

    while (!WindowShouldClose()) {
        //logic goes here
        const float deltaTime = GetFrameTime();

        //movement player
        if (Won == false) {
            if (IsKeyDown(KEY_UP) && playerPaddle.getRectangle().y >= 0 ) {
                playerPaddle.updateRectangle(deltaTime,'-');
            }

            if (IsKeyDown(KEY_DOWN) && playerPaddle.getRectangle().y + playerPaddle.getRectangle().height <= GetScreenHeight() ) {
                playerPaddle.updateRectangle(deltaTime,'+');
            }

            //movement player 2
            if (IsKeyDown(KEY_W) && aiPaddle.getRectangle().y >= 0) {
                aiPaddle.updateRectangle(deltaTime,'-');
            }

            if (IsKeyDown(KEY_S) && aiPaddle.getRectangle().y + aiPaddle.getRectangle().height <= GetScreenHeight() ) {
                aiPaddle.updateRectangle(deltaTime,'+');
            }

            //ball collision
            if ((CheckCollisionCircleRec(ball.getBallPosition(),ball.getBallRadius(),playerPaddle.getRectangle()) && ball.getBallSpeedX() < 0) or (CheckCollisionCircleRec(ball.getBallPosition(),ball.getBallRadius(),aiPaddle.getRectangle()) && ball.getBallSpeedX() > 0)) {
                ball.BounceOf('X');
                PlaySound(bounceSound);
            }

            if ( (ball.getBallPosition().y <= 0 && ball.getBallSpeedY() < 0) or (ball.getBallPosition().y >= GetScreenHeight() && ball.getBallSpeedY() > 0) ) {
                ball.BounceOf('Y');
                PlaySound(bounceSound);
            }

            ball.update(deltaTime);

            //ball Respawn
            //if it goes in player side
            if (ball.getBallPosition().x <= 1) {
               ball.resetBallPosition();
               scoreAI++;
                PlaySound(scorePoint);
            }

            //if it goes in second player side
           if (ball.getBallPosition().x >= GetScreenWidth()) {
               ball.resetBallPosition();
               scorePlr++;
               PlaySound(scorePoint);
           }


        }else {
            timerwait += GetFrameTime();
            if  (timerwait >= 3) {
                CloseWindow();
           }
        }

        //rendering goes hard
        BeginDrawing();
        ClearBackground(BLUE);

        //Draw the scores
        DrawText(TextFormat("Player Score: %d", scorePlr),0,0,30,RED);
        DrawText(TextFormat("AI Score: %d", scoreAI),GetScreenWidth()/1.21,0,30,RED);

        //Draw the middle line
        DrawLine(GetScreenWidth()/2,0,GetScreenWidth()/2,GetScreenHeight(),WHITE);

        //Draw the 2 paddles
        playerPaddle.drawRectangle();
        aiPaddle.drawRectangle();

        //DrawingTheBall
        ball.drawBall();

        //Winning
        if (scoreAI >= 2) {
            DrawText("AI / Player 2 Won",GetScreenWidth()/2 - MeasureText("AI / Player 2 Won",30)/2,GetScreenHeight()/2,30,WHITE);
            Won = true;
        }

        if (scorePlr >= 2) {
            DrawText("Player 1 Won",GetScreenWidth()/2 - MeasureText("Player 1 Won",30)/2,GetScreenHeight()/2,30,WHITE);
            Won = true;
        }

        EndDrawing();
    }
    CloseWindow();
}