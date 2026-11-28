#include<iostream>
#include<raylib.h>
#include<cmath>
#include<vector>
#define g 9.8
#define mass 50//in kg
#define WIDTH 900
#define HEIGHT 500
#define L1 200
#define L2 200

void Drawpend1(float theta1){

    Vector2 start_L1 = {WIDTH/2 , 0};
    Vector2 end_L1 = {(WIDTH/2) + L1*sinf(DEG2RAD*theta1),L1*cosf(DEG2RAD*theta1)};
    DrawLineEx(start_L1 ,end_L1 ,5, BLUE);
}

void Drawpend2(float theta1,float theta2){

    Vector2 start_L2 = {(WIDTH/2) + L1*sinf(DEG2RAD*theta1),L1*cosf(DEG2RAD*theta1)};
    Vector2 end_L2 = {
        (WIDTH/2) + L1*sinf(DEG2RAD*theta1) + L2*sinf(DEG2RAD*theta2),
        L1*cosf(DEG2RAD*theta1) + L2*cosf(DEG2RAD*theta2)

    };
    DrawLineEx(start_L2, end_L2,5, BLUE);


}


void DrawPend(float theta1,float theta2){
    
    Drawpend1(theta1);
    Drawpend2(theta1, theta2);

}

float Rotate(float theta2){
    
    theta2 += 1;
    return theta2;
}


int main(){
 
    InitWindow(WIDTH,HEIGHT,"gravity sim");
    SetTargetFPS(60);
    float theta2 = 0;
    while(!WindowShouldClose()){
        ClearBackground(BLACK);
        BeginDrawing();
        theta2 = Rotate(theta2);
        DrawPend(45,theta2);
        EndDrawing();
    }
 
    CloseWindow();
 
}
