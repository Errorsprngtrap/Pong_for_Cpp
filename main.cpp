#include "raylib.h"
#include "Ball.h"

//testing cpp class ball
int main() {
    //create window
    InitWindow(1280, 720, "Pong");

    //start audio input
    InitAudioDevice();
    Sound bounceSound = LoadSound("assets/sounds/bounce.wav");
    Sound scorePoint = LoadSound("assets/sounds/Point.wav");

    //test qui plante
    Ball::drawBall();
    //score thing
    int scorePlr = 0;
    int scoreAI = 0;

    //paddle info
    float paddleYPlr = GetScreenHeight()/2;
    Rectangle PaddlePlayerrec = {100,paddleYPlr,25,200};

    float paddleYAI = GetScreenHeight()/2;
    Rectangle PaddleAIrec = {1160,paddleYAI,25,200};

    //ball info
    const float BallX = GetScreenWidth()/2;
    const float BallY = GetScreenHeight()/2;
    float RadiusBall = 10;
    Vector2 circlePos = {BallX,BallY};

    float BallXSpeed = 300.0;
    float BallYSpeed = 300.0;

    if (GetRandomValue(0, 1) == 0) {
        BallXSpeed *= -1;
    }

    if (GetRandomValue(0, 1) == 0) {
        BallYSpeed *= -1;
    }

    float timerwait = .0;
    bool Won = false;

    while (!WindowShouldClose()) {


        //logic goes here
        const float deltaTime = GetFrameTime();

        //movement player
        if (Won == false) {
            if (IsKeyDown(KEY_UP) && PaddlePlayerrec.y >= 0 ) {
                PaddlePlayerrec.y -= 205 * deltaTime;
            }

            if (IsKeyDown(KEY_DOWN) && PaddlePlayerrec.y + PaddlePlayerrec.height <= GetScreenHeight() ) {
                PaddlePlayerrec.y += 205 * deltaTime;
            }

            //movement player 2
            if (IsKeyDown(KEY_W) && PaddleAIrec.y >= 0) {
                PaddleAIrec.y -= 205 * deltaTime;
            }

            if (IsKeyDown(KEY_S) && PaddleAIrec.y + PaddleAIrec.height <= GetScreenHeight() ) {
                PaddleAIrec.y += 205 * deltaTime;
            }

            //ball movement
            circlePos.x += BallXSpeed * deltaTime;
            circlePos.y += BallYSpeed * deltaTime;

            //ball collision
            if ((CheckCollisionCircleRec(circlePos,RadiusBall,PaddlePlayerrec) && BallXSpeed < 0) or (CheckCollisionCircleRec(circlePos,RadiusBall,PaddleAIrec) && BallXSpeed > 0)) {
                BallXSpeed *= -1.05;
                PlaySound(bounceSound);
            }

            if ( (circlePos.y <= 0 && BallYSpeed < 0) or (circlePos.y >= GetScreenHeight() && BallYSpeed > 0) ) {
                BallYSpeed *= -1.05;
                PlaySound(bounceSound);
            }

            //ball Respawn
            //if it goes in player side
            if (circlePos.x <= 1) {
                circlePos.x = BallX;
                circlePos.y = BallY;
                if (GetRandomValue(0, 1) == 0) {
                    BallXSpeed *= -1;
                }

                if (GetRandomValue(0, 1) == 0) {
                    BallYSpeed *= -1;
                }
                scoreAI++;
                PlaySound(scorePoint);
            }

            //if it goes in second player side
            if (circlePos.x >= GetScreenWidth()) {
                circlePos.x = BallX;
                circlePos.y = BallY;
                if (GetRandomValue(0, 1) == 0) {
                    BallXSpeed *= -1;
                }

                if (GetRandomValue(0, 1) == 0) {
                    BallYSpeed *= -1;
                }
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
        DrawRectangle(PaddlePlayerrec.x,PaddlePlayerrec.y,PaddlePlayerrec.width,PaddlePlayerrec.height,WHITE);
        DrawRectangle(PaddleAIrec.x,PaddleAIrec.y,PaddleAIrec.width,PaddleAIrec.height,WHITE);

        //DrawingTheBall
        DrawCircle(circlePos.x,circlePos.y,RadiusBall,WHITE);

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