#include <iostream>
#include <string>
#include <vector>
#include <deque>
#include "raylib.h"

using namespace std;
const int Cellsize{20}; // Initialize variables used to make the screen
const int Cellcount{20};
int main()
{
    int Screen = Cellsize * Cellcount; // Screen size.
    int score{};                       // initialize score variable

    bool isRunning = true; // isRunning variable which I will revisit and setup if statements for game over

    Color black{0, 0, 0, 255}; // Screen color

    InitWindow(Screen, Screen, "Snake"); // This is what creates the window
    SetTargetFPS(60);

    Vector2 food = {5, 10}; // starting food position

    Vector2 direction{1, 0}; // starting snake direction

    double lastMoveTime{0}; // Initialize last time the snake moved with a double variable.

    deque<Vector2> snake = {{6, 9}, {5, 9}, {4, 9}};

    while (!WindowShouldClose())
    { // This is the main game loop where movement and user input executions go down.
        // basically contains the entire code of the project if not like 80%

        if (IsKeyPressed(KEY_UP) && direction.y != 1) // Direction is kind of weird. -1 = up and 1 = down?
            direction = {0, -1};

        else if (IsKeyPressed(KEY_DOWN) && direction.y != -1)
            direction = {0, 1};

        else if (IsKeyPressed(KEY_LEFT) && direction.x != 1) // Direction is normal here. 1 = right and -1 = left.
            direction = {-1, 0};

        else if (IsKeyPressed(KEY_RIGHT) && direction.x != -1)
            direction = {1, 0};

        while (snake[0].x == food.x && snake[0].y == food.y) // while the snakes head is the same position as the food
        {
            Vector2 Grow = {snake[0].x + direction.x, snake[0].y + direction.y};
            snake.push_front(Grow);                                                                    // Skip the pop_back line to make it look like snake is growing(pause)
            food = {float(GetRandomValue(Cellcount - 1, 0)), float(GetRandomValue(Cellcount - 1, 0))}; // Each time the apple spawns in a random location(x,y)

            score += 1;
        }

        for (int i = 1; i < snake.size(); i++)
        {
            while (snake[i].x == food.x && snake[i].y == food.y) // If the food spawns in at any part of the snake, do the spawn code again.
            {
                food = {float(GetRandomValue(Cellcount - 1, 0)), float(GetRandomValue(Cellcount - 1, 0))};
            }
        }

        if (IsKeyPressed(KEY_R)) // Restart button for Gameover and not gameover
        {

            isRunning = true;
            snake = {{6, 9}, {5, 9}, {4, 9}};
            food = {5, 10};
            score = 0;
        }

        if (isRunning == true) // IF the game is running(snake movement and user input)
        {
            if (GetTime() - lastMoveTime >= 0.1)
            { // If the time elapsed since a movement is greater than or equal to 0.1 seconds, this block of code will execute.

                lastMoveTime = GetTime();

                Vector2 newhead = {snake[0].x + direction.x, snake[0].y + direction.y};

                snake.push_front(newhead); // Adds the newhead one block ahead

                snake.pop_back(); // Removes the last block of the snake aka the tail.

                for (int i = 1; i < snake.size(); i++)
                {
                    if (snake[0].x == snake[i].x && snake[0].y == snake[i].y) // If the snakes head touches any other part, gameover.
                    {

                        isRunning = false;
                    }
                    if (snake[0].x <= 0 || snake[0].x >= Cellcount - 1 || snake[0].y <= 0 || snake[0].y >= Cellcount - 1)
                    {
                        isRunning = false;
                    }
                }
            }
        }

        BeginDrawing();

        ClearBackground(black); // Clear first then draw on top

        DrawText(TextFormat("SCORE: %i", score), 10, 10, 30, DARKGRAY);

        if (isRunning == false)
        {
            DrawText("GAMEOVER", 40, 40, 20, RED);
            DrawText("PRESS R TO TRY AGAIN", 40, 70, 10, RED);
            score = 0;
        }

        DrawRectangle(food.x * Cellsize, food.y * Cellsize, Cellsize, Cellsize, RED);

        for (int i = 0; i < snake.size(); i++)
        {

            DrawRectangle(snake[i].x * Cellsize, snake[i].y * Cellsize, Cellsize, Cellsize, GREEN);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
