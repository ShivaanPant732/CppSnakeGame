#include <iostream>
#include <string>
#include <vector>
#include <deque>
#include "raylib.h"

using namespace std;
const int Cellsize = 30; //Initialize varaibles used to make the screen
const int Cellcount = 25;
int main(){
cout << "Hello";
int Screen = Cellsize * Cellcount; //Screen size.

Color black{0,0,0,255}; 

InitWindow(Screen,Screen,"Snake"); //This is what creates the window
SetTargetFPS(60); 

Vector2 food = {5,10};

Vector2 direction{1,0};

double lastMoveTime{0}; //Initialize last time the snake moved with a double variable.

deque<Vector2> snake = { {6,9}, {5,9}, {4,9}}; 


while (!WindowShouldClose()){ //This is the main game loop where movement and user input executions go down

    if(IsKeyPressed(KEY_UP) && direction.y != 1 ) 
        direction = {0,-1};

else if(IsKeyPressed(KEY_DOWN) && direction.y != -1)
        direction = {0,1};

else if(IsKeyPressed(KEY_LEFT) && direction.x != 1)
        direction = {-1,0};

else if(IsKeyPressed(KEY_RIGHT) && direction.x != -1)
        direction = {1,0};

if(snake[0].x == food.x && snake[0].y == food.y){
    Vector2 Grow = {snake[0].x + direction.x ,snake[0].y + direction.y};
        snake.push_front(Grow); //Skip the pop_back line to make it look like snake is growing(pause)
food = { float(GetRandomValue(0, Cellcount)), float(GetRandomValue(Cellcount, 0))};


}


    if(GetTime() - lastMoveTime >= 0.1){ //If the time elapsed since a movement is greater than or equal to 0.1 seconds, this block of code will execute.

    lastMoveTime = GetTime();
        
    Vector2 newhead = {snake[0].x + direction.x, snake[0].y + direction.y};



        
        snake.push_front(newhead); //Adds the newhead one block ahead

        snake.pop_back(); //Removes the last block of the snake aka the tail.



    
        
    }
    

    BeginDrawing();
    ClearBackground(black); //Clear first, then draw on top

    

    DrawRectangle(food.x * Cellsize, food.y * Cellsize, Cellsize, Cellsize, RED);

    

    

    
    

    for(int i = 0; i < snake.size(); i++){

    DrawRectangle(snake[i].x * Cellsize, snake[i].y * Cellsize, Cellsize, Cellsize, GREEN);


    

        
        

    }

    EndDrawing();
}

CloseWindow();
return 0;
}




