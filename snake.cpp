#include <iostream>
#include <string>
#include <vector>
#include <deque>
#include "raylib.h"

using namespace std;
const int Cellsize = 30; //Initialize varaibles used to make the screen
const int Cellcount = 25;
int main(){

int Screen = Cellsize * Cellcount; //Screen size.

Color black{0,0,0,255}; 

InitWindow(Screen,Screen,"Snake"); //This is what creates the window
SetTargetFPS(60); 

while (!WindowShouldClose()){ //This is the main game loop where everything goes down
    BeginDrawing();

    ClearBackground(black);

    Vector2 food = {5,10};

    DrawRectangle(food.x * Cellsize, food.y * Cellsize, Cellsize, Cellsize, RED);

    

    deque<Vector2> snake = { {6,9}, {5,9}, {4,9}};


    for(size_t i = 0; i < snake.size(); i++){

    DrawRectangle(snake[i].x * Cellsize, snake[i].y * Cellsize, Cellsize, Cellsize, GREEN);

        Vector2 newbody = {snake[i].x + 20, snake[i].y + 20};
    }

    EndDrawing();
    }

    CloseWindow();

    return 0;
}




