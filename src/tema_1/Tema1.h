#pragma once

#include "components/simple_scene.h"
#include "components/text_renderer.h"
#include "header_list.h"
#define RANDURI_MATRICE 8
#define COLOANE_MATRICE 17
#define NR_PATRATE_STATUS_BAR 10
#define RANDURI_BREAKOUT 5
#define COLOANE_BREAKOUT 12
#define BRICK_LENGTH 1
#define BRICK_WIDTH 2
#define NUM_BRICK_TYPES 7

namespace m1
{
    class ArcadeMachine : public gfxc::SimpleScene
    {
    public:
        ArcadeMachine();
        ~ArcadeMachine();

        void Init() override;

    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;

    protected:
        float cx, cy;
        glm::mat3 modelMatrix;
        float translateX, translateY;
        float scaleX, scaleY;
        float angularStep;
        int moveSpeed = 3;
        float camera_width;
        float camera_height;
        //dimensiunea ferestrei logice
        float logicalWidth;
        float logicalHeight;
        //dimensiunea matricei 
        float dimensiune_patrat_matrice;
        std::string matrix_mesh[RANDURI_MATRICE][COLOANE_MATRICE];
        std::string status_bar_mesh[NR_PATRATE_STATUS_BAR];
        float brick_scale[RANDURI_BREAKOUT][COLOANE_BREAKOUT];
        //mesh colorat
        std::string start_button_color;
        //punct start in spatiul logic pe X
        float START_X;
        float START_Y;
        //dimensiune frame obiect
        float frame_object_width;
        float frame_object_height;
        //dimensiune frame fereastra
        float window_frame_width;
        float window_frame_height;
        //dimensiune frame matrice
        float matrix_frame_width;
        float matrix_frame_height;
        //pozitie start matrice
        float start_matrix_X;
        float start_matrix_Y;
        //pentru square side
        float squareSide;
        //variabile pentru logica de dragging
        bool punPatrat;
        //boolean pentru a da start joc
        bool start;
        std::string NumeMesh;
        float coordMouseX;
        float coordMouseY;
        float start_status_bar_X;
        int no_placed_squares;
        bool connected_matrix;
        //variabile pentru BREAKOUT
        std::vector<std::string> BRICK_COLORS;
        std::string matrix_breakout[RANDURI_MATRICE][COLOANE_MATRICE];
        //pentru animatia de scalare a caramizii
        std::vector<float> explodingX;
        std::vector<float> explodingY;
        std::vector<float> explodingScale;
        float brick_hit[RANDURI_MATRICE][COLOANE_MATRICE];
        bool gameWon;
        bool gameLost;
        bool showEndScreen;
        float move_platform_x;
        float move_ball_x;
        float move_ball_y;
        bool start_ball_movement;
        int raza_minge;
        float viteza_minge;
        int centru_minge_X;
        int centru_minge_Y;
        float vx;
        float vy;
        bool ballLaunched = false;
        bool lost_round;
        int lifes;
        int score;
        bool lost_game;
        int brick_point;
        TextRenderer* textRenderer;
        //camera shake
        float shakeTime;
        float shakeIntensity;
    };
}

bool IsMatrixConnected(std::string mat[RANDURI_MATRICE][COLOANE_MATRICE]);
int BallTouchPlatform(float brick_X, float brick_Y, float brickWidth, float brickHeight,
    float circle_X, float circle_Y, float circleRadius);
int BallTouchBrick(float brick_X, float brick_Y, float brickWidth, float brickHeight,
    float circle_X, float circle_Y, float circleRadius);