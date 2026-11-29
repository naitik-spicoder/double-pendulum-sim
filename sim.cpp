#include<iostream>
#include<raylib.h>
#include<cmath>
#include<vector>
#define g 9.8
#define m1 2//in kg
#define m2 2//in kg
#define WIDTH 900
#define HEIGHT 500
#define L1 2
#define L2 2

void Drawpend1(double theta1){

    Vector2 start_L1 = {WIDTH/2 , 0};
    Vector2 end_L1 = {(WIDTH/2) + L1*100*sin(theta1),L1*100*cos(theta1)};
    DrawLineEx(start_L1 ,end_L1 ,5, BLUE);
}

void Drawpend2(double theta1,double theta2){

    Vector2 start_L2 = {(WIDTH/2) + L1*100*sin(theta1),L1*100*cos(theta1)};
    Vector2 end_L2 = {
        (WIDTH/2) + L1*100*sin(theta1) + L2*100*sin(theta2),
        L1*100*cos(theta1) + L2*100*cos(theta2)

    };
    DrawLineEx(start_L2, end_L2,5, BLUE);


}


void DrawPend(double theta1,double theta2){
    
    Drawpend1(theta1);
    Drawpend2(theta1, theta2);

}

std::vector<double> Derivative(double theta1,double theta2,double omega1,double omega2){
    
    double deno = 2*m1 + m2 -m2*cos(2*(theta1 - theta2));

    double alpha1 = (-g*(2*m1 + m2)*sin(theta1) - m2*g*sin(theta1-2*theta2)-2*sin(theta1-theta2)*m2*(omega2*omega2*L2 + omega1*omega1*L1*cos(theta1-theta2)))/(L1*deno);
    
    double alpha2 = (2*sin(theta1-theta2)*(omega1*omega1*L1*(m1+m2)+g*(m1+m2)*cos(theta1)+omega2*omega2*L2*m2*cos(theta1-theta2)))/(L2*deno);

    //std::cout<<alpha2<<"\n";
    std::vector<double> deri_state = {omega1,omega2,alpha1,alpha2};

    return deri_state;
}

std::vector<double> calc_theta(std::vector<double> state , double dt){

    double theta1 = state[0];
    double theta2 = state[1];
    double omega1 = state[2];
    double omega2 = state[3];
    
    std::vector<double> deri_state1 = Derivative(theta1,theta2,omega1,omega2);

    std::vector<double> deri_state2 = Derivative(theta1 + 0.5*dt*deri_state1[0], theta2 + 0.5*dt*deri_state1[1],omega1 + 0.5*dt*deri_state1[2], omega2 + 0.5*dt*deri_state1[3]);

    std::vector<double> deri_state3 = Derivative(theta1 + 0.5*dt*deri_state2[0], theta2 + 0.5*dt*deri_state2[1],omega1 + 0.5*dt*deri_state2[2], omega2 + 0.5*dt*deri_state2[3]);

    std::vector<double> deri_state4 = Derivative(theta1 + 0.5*dt*deri_state3[0], theta2 + 0.5*dt*deri_state3[1],omega1 + 0.5*dt*deri_state3[2], omega2 + 0.5*dt*deri_state3[3]);

    double theta1_up = theta1 + (dt/6)*(deri_state1[0] + 2*deri_state2[0] + 2*deri_state3[0] + deri_state4[0]);
    double theta2_up = theta2 + (dt/6)*(deri_state1[1] + 2*deri_state2[1] + 2*deri_state3[1] + deri_state4[1]);
    double omega1_up = omega1 + (dt/6)*(deri_state1[2] + 2*deri_state2[2] + 2*deri_state3[2] + deri_state4[2]);
    double omega2_up = omega2 + (dt/6)*(deri_state1[3] + 2*deri_state2[3] + 2*deri_state3[3] + deri_state4[3]);


    std::vector<double> state_up = {theta1_up,theta2_up,omega1_up,omega2_up};
    return state_up;
}



int main(){
 
    InitWindow(WIDTH,HEIGHT,"gravity sim");
    SetTargetFPS(60);
    std::vector<double> state = {DEG2RAD*0,DEG2RAD*180,0.0,0.0};//{theta1,theta2,omega1,omega2}
    double dt  = 0.02;
    double theta1;
    double theta2;
    while(!WindowShouldClose()){
        ClearBackground(BLACK);
        std::vector<double> state_up = calc_theta(state,dt);
        BeginDrawing();
        DrawPend(state_up[0],state_up[1]);
        std::cout << state_up[0] << "\n";
        EndDrawing();
        state = state_up;
    }
 
    CloseWindow();
 
}
