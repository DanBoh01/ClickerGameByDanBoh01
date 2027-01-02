#include "raylib.h"
#include <string>
#include <functional>
using namespace std;

class ProgressBar {
    
public:
    int PBx;
    int PBy;
    int PBw; //width
    int PBh; //height
    int PBp; //progress

    ProgressBar(){
        PBx = 0;
        PBy = 0;
        PBw = 200;
        PBh = 50;
        PBp = 0;
    }

    void Draw() {
        DrawRectangle(PBx, PBy, PBw, PBh, DARKGRAY); //Progress Bar Body
        DrawRectangle(PBx, PBy, PBp, PBh, GREEN); //Progress Bar Progress
    }

    void ResetCheck() {
        if (PBp > PBw) {
            PBp = 0;
        }
    }
};

class Button {
public:
    int Bx;
    int By;
    int Bw; //width
    int Bh; //height

    Button() {
        Bx = 0;
        By = 0;
        Bw = 50; //width
        Bh = 50;
    }

    function<void()> OnClick;

    void Action() { //testing
        if (OnClick) {
            OnClick();
        }
    }

    void DrawClickable() {
        DrawRectangle(Bx, By, Bw, Bh, DARKGRAY);
        if (GetMouseX() >= Bx &&
            GetMouseY() >= By &&
            GetMouseX() <= Bx + Bw &&
            GetMouseY() <= By + Bh) {
            DrawRectangle(Bx, By, Bw, Bh, GRAY);
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) == true) {
                DrawRectangle(Bx, By, Bw, Bh, LIGHTGRAY);

                Action();//okay it works! but theres another problem.
                //how to be able to put ANYTHING inside action?
            }
        }
    }

    void DrawPushable() {
        DrawRectangle(Bx, By, Bw, Bh, DARKGRAY);
        if (GetMouseX() >= Bx &&
            GetMouseY() >= By &&
            GetMouseX() <= Bx + Bw &&
            GetMouseY() <= By + Bh) {
            DrawRectangle(Bx, By, Bw, Bh, GRAY);
            if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) == true) {
                DrawRectangle(Bx, By, Bw, Bh, LIGHTGRAY);

                Action();//okay it works! but theres another problem.
                //how to be able to put ANYTHING inside action?
            }
        }
    }
};

int main()
{
    int WindowWidth = 800;
    int WindowHeight = 400;
    
    SetTargetFPS(30); // FPS Limit

    string ProgressBarSizeText = "0";
    string FPS = "FPS: " + to_string(GetFPS());
    InitWindow(WindowWidth, WindowHeight, "DanBoh01 Clicker");

    ProgressBar pb1;
    Button button1;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        
        
        
        pb1.PBx = 0;
        pb1.PBy = 70;
        pb1.PBw = WindowWidth;
        pb1.PBh = 50;

        pb1.Draw();
        
        DrawText("DanBoh01 Clicker!", 280, 20, 30, DARKGRAY);
        DrawText(FPS.c_str(), 10, 10, 15, DARKGRAY);

        //button 1 engine start 

        
        button1.Bx = 300;
        button1.By = 200;
        button1.Bw = WindowWidth - (300 * 2); //width
        button1.Bh = 50;

        button1.DrawPushable();

        button1.OnClick = [&]() {
            ProgressBarSizeText = to_string(pb1.PBp);

            pb1.PBp = pb1.PBp + 1;

            pb1.ResetCheck();
        };

        int buttonsizeX = WindowWidth - (300 * 2);
        //buton 1 engine end

        //button 2 engine start
        DrawRectangle(300, 300, WindowWidth - (300 * 2), 50, DARKBLUE);
        if (GetMouseX() >= 300 &&
            GetMouseY() >= 300 &&
            GetMouseX() <= 300 + buttonsizeX &&
            GetMouseY() <= 350) {
            DrawRectangle(300, 300, buttonsizeX, 50, DARKGREEN);
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) == true) {
                DrawRectangle(300, 300, buttonsizeX, 50, GREEN);

                ProgressBarSizeText = to_string(pb1.PBp);

                pb1.PBp = pb1.PBp + 1;

                pb1.ResetCheck();
            }
        }
        //button 2 engine end
        DrawText(ProgressBarSizeText.c_str(), 10, 80, 30, BLACK);
        FPS = "FPS: " + to_string(GetFPS());

        //Button(700, 300, 50, 50); // the button

        EndDrawing();
    }

    CloseWindow();
    return 0;
}