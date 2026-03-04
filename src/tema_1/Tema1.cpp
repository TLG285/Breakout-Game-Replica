#include "Tema1.h"

#include <vector>
#include <iostream>
#include <queue> // Include queue for BFS


using namespace std;
using namespace m1;


/*
 *  To find out more about `FrameStart`, `Update`, `FrameEnd`
 *  and the order in which they are called, see `world.cpp`.
 */


ArcadeMachine::ArcadeMachine()
{
}


ArcadeMachine::~ArcadeMachine()
{
}


void ArcadeMachine::Init()
{
    glm::ivec2 resolution = window->GetResolution();
    auto camera = GetSceneCamera();
    punPatrat = 0;
    start = 0;
    connected_matrix = 0;
    no_placed_squares = 0;
    logicalWidth = (float)resolution.x;
    logicalHeight = (float)resolution.y;
    move_platform_x = 0;
    move_ball_x = 0;
    move_ball_y = 0;
    start_ball_movement = 0;
    raza_minge = 20.0f;;
    viteza_minge = 8;
    lifes = 3;
    lost_game = 0;
    lost_round = 0;
    score = 0;
    brick_point = 20;
    dimensiune_patrat_matrice = 70.0f;
    shakeTime = 0.0f;
    shakeIntensity = 0.0f;
    // Setăm camera inițial la dimensiunea logică
    camera->SetOrthographic(0, logicalWidth, 0, logicalHeight, 0.01f, 400);
    camera->SetPosition(glm::vec3(0, 0, 50));
    camera->SetRotation(glm::vec3(0, 0, 0));
    camera->Update();
    GetCameraInput()->SetActive(false);

    // Ensure camera_width/height are initialized to the initial view extents
    camera_width = logicalWidth;
    camera_height = logicalHeight;

    glm::vec3 corner = glm::vec3(0, 0, 0);
    squareSide = 80;
    START_X = 10.0f;
    gameWon = false;
    gameLost = false;
    showEndScreen = false;
    //dimensiuni pentru frame-ul de la matricea de construit
    frame_object_width = 120;
    frame_object_height = 80;

    //variabile frame fereastra
    glm::vec3 color_window_frame = glm::vec3(0, 0.6, 0.6);
    window_frame_width = 190;
    window_frame_height = 110;
    explodingX.clear();
    explodingY.clear();
    explodingScale.clear();
    //variabile frame matrice
    float frame_square_Side = 1;
    glm::vec3 color_small_frame = glm::vec3(0, 0.8, 0.5);
    glm::vec3 COLOR_GREEN = glm::vec3(0, 1, 0);
    glm::vec3 COLOR_BLUE = glm::vec3(0.0f, 0.0f, 1.0f);
    glm::vec3 COLOR_RED = glm::vec3(1.0f, 0.0f, 0.0f);
    glm::vec3 COLOR_PURPLE = glm::vec3(0.5f, 0.2f, 0.8f);
    glm::vec3 COLOR_GRAY = glm::vec3(0.5f, 0.5f, 0.5f);
    glm::vec3 COLOR_ORANGE = glm::vec3(1.0f, 0.5f, 0.0f);
    matrix_frame_width = 150;
    matrix_frame_height = 80;

    translateX = 0;
    translateY = 0;

    scaleX = 1;
    scaleY = 1;

    angularStep = 0;
    //init start button color
    start_button_color = "start_button_green";


    Mesh* square1_green = object2D::CreateSquare("square1_green", corner, squareSide, COLOR_GREEN, true);
    AddMeshToList(square1_green);
    //start pentru bara de sus:
    Mesh* start_button_red = object2D::CreateStartButton("start_button_red", corner, squareSide, COLOR_RED, true);
    AddMeshToList(start_button_red);
    Mesh* start_button_green = object2D::CreateStartButton("start_button_green", corner, squareSide, COLOR_GREEN, true);
    AddMeshToList(start_button_green);
    //patrat pentru matrice;
    Mesh* matrix_square = object2D::CreateSquare("matrix_square", corner, frame_square_Side, glm::vec3(0, 0, 1), true);
    AddMeshToList(matrix_square);
    //frame pentru obiecte
    Mesh* frame_object = object2D::CreateRectangle("frame_object", corner, frame_object_height, frame_object_width, glm::vec3(0, 1, 0));
    AddMeshToList(frame_object);
    //frame pentru matrice
    Mesh* frame_matrix = object2D::CreateRectangle("frame_matrix", corner, matrix_frame_height, matrix_frame_width, color_small_frame);
    AddMeshToList(frame_matrix);
    //frame pentru fereastra
    Mesh* frame_window = object2D::CreateRectangle("frame_window", corner, window_frame_height, window_frame_width, color_window_frame);
    AddMeshToList(frame_window);

    Mesh* rectangle = object2D::CreateSquare("rectangle", corner + glm::vec3(0, 0, 2), frame_square_Side, glm::vec3(1, 1, 0), true);
    AddMeshToList(rectangle);

    Mesh* turret = object2D::CreateTurret("turret", corner + glm::vec3(0, 0, 1), true);
    AddMeshToList(turret);

    Mesh* engine = object2D::CreateEngine("engine", corner + glm::vec3(0, 0, 2), true);
    AddMeshToList(engine);

    Mesh* bumper = object2D::CreateBumper("bumper", corner + glm::vec3(0, 0, 2), true);
    AddMeshToList(bumper);

    for (int i = 0; i < RANDURI_MATRICE; i++) {
        for (int j = 0; j < COLOANE_MATRICE; j++) {
            matrix_mesh[i][j] = "matrix_square";
        }
    }

    for (int i = 0; i < NR_PATRATE_STATUS_BAR; ++i)
    {
        status_bar_mesh[i] = "square1_green";
    }


    //breakout init

    Mesh* blue_brick = object2D::CreateRectangle("blue_brick", corner, BRICK_LENGTH, BRICK_WIDTH, COLOR_BLUE, true);
    AddMeshToList(blue_brick);

    Mesh* green_brick = object2D::CreateRectangle("green_brick", corner, BRICK_LENGTH, BRICK_WIDTH, COLOR_GREEN, true);
    AddMeshToList(green_brick);

    Mesh* red_brick = object2D::CreateRectangle("red_brick", corner, BRICK_LENGTH, BRICK_WIDTH, COLOR_RED, true);
    AddMeshToList(red_brick);

    Mesh* orange_brick = object2D::CreateRectangle("orange_brick", corner, BRICK_LENGTH, BRICK_WIDTH, COLOR_ORANGE, true);
    AddMeshToList(orange_brick);

    Mesh* purple_brick = object2D::CreateRectangle("purple_brick", corner, BRICK_LENGTH, BRICK_WIDTH, COLOR_PURPLE, true);
    AddMeshToList(purple_brick);

    Mesh* gray_brick = object2D::CreateRectangle("gray_brick", corner, BRICK_LENGTH, BRICK_WIDTH, COLOR_GRAY, true);
    AddMeshToList(gray_brick);

    Mesh* ball = object2D::CreateBall("ball", corner + glm::vec3(0, 0, 2), true);
    AddMeshToList(ball);

    Mesh* heart = object2D::CreateHeart("heart", corner + glm::vec3(0, 0, 2), true);
    AddMeshToList(heart);

    BRICK_COLORS = {
         "blue_brick",
         "green_brick",
         "red_brick",
         "orange_brick",
         "purple_brick",
         "gray_brick",
         "gol"
    };


    for (int i = 0; i < RANDURI_BREAKOUT; i++) {
        for (int j = 0; j < COLOANE_BREAKOUT; j++) {
            int color_index = (i + j) % NUM_BRICK_TYPES;
            if (color_index == 6) {
                color_index = 1;
            }
            matrix_breakout[i][j] = BRICK_COLORS[color_index];
        }
    }


    textRenderer = new TextRenderer(window->props.selfDir, window->props.resolution.x, window->props.resolution.y);

    textRenderer->Load("assets/fonts/Minecraft.ttf", 48);

    for (int i = 0; i < RANDURI_BREAKOUT; i++)
        for (int j = 0; j < COLOANE_BREAKOUT; j++)
            brick_scale[i][j] = 1.0f;


}


void ArcadeMachine::FrameStart()
{
    // Clears the color buffer (using the previously set color) and depth buffer
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::ivec2 resolution = window->GetResolution();
    // Sets the screen area where to draw
    glViewport(0, 0, resolution.x, resolution.y);
}


void ArcadeMachine::Update(float deltaTimeSeconds)
{
    cx = 4;
    cy = 6;
    glm::ivec2 resolution = window->GetResolution();


    const float BLOCK_HEIGHT_RESPONSIVE = logicalHeight / 4.0f;

    // Factor de scalare
    const float SCALE_FACTOR = BLOCK_HEIGHT_RESPONSIVE / frame_object_height;
    // Coordonata Y curentă pentru desenare
    float current_Y = logicalHeight - BLOCK_HEIGHT_RESPONSIVE;

    // matricea
    start_matrix_X = 600.0f;
    start_matrix_Y = logicalHeight - 400.0f;
    const float spatiu_matrice = 30.0f;
    const float SQUARE_SIDE_MATRIX = 40.0f;



    if (!start) {

        //frame pt obiecte
        for (int i = 0; i < 4; i++) {
            modelMatrix = glm::mat3(1);
            modelMatrix *= transform2D::Translate(START_X, current_Y);
            modelMatrix *= transform2D::Scale(SCALE_FACTOR, SCALE_FACTOR);
            RenderMesh2D(meshes["frame_object"], shaders["VertexColor"], modelMatrix);
            current_Y -= BLOCK_HEIGHT_RESPONSIVE;
        }

        //frame fereastra
        float scale_window_frame = 10;
        modelMatrix = glm::mat3(1);
        modelMatrix *= transform2D::Translate(START_X, 0);
        modelMatrix *= transform2D::Scale(scale_window_frame, scale_window_frame);
        RenderMesh2D(meshes["frame_window"], shaders["VertexColor"], modelMatrix);


        //frame matrice
        current_Y = 20;
        modelMatrix = glm::mat3(1);
        modelMatrix *= transform2D::Translate(START_X + 500, current_Y);
        modelMatrix *= transform2D::Scale(SCALE_FACTOR * 2.7, SCALE_FACTOR * 2.7);
        RenderMesh2D(meshes["frame_matrix"], shaders["VertexColor"], modelMatrix);

        //linia de patrate pentru status bar
        const float spatiu_dintre_patrate = 50.0f;
        float START_Y_HORIZONTAL = logicalHeight - 100.0f;
        start_status_bar_X = 500.0f;


        for (int i = 0; i < NR_PATRATE_STATUS_BAR; ++i)
        {
            modelMatrix = glm::mat3(1);
            modelMatrix *= transform2D::Translate(start_status_bar_X, START_Y_HORIZONTAL);
            RenderMesh2D(meshes[status_bar_mesh[i]], shaders["VertexColor"], modelMatrix);

            start_status_bar_X += squareSide + spatiu_dintre_patrate;
        }

        modelMatrix = glm::mat3(1);
        modelMatrix *= transform2D::Translate(start_status_bar_X, START_Y_HORIZONTAL);
        RenderMesh2D(meshes[start_button_color], shaders["VertexColor"], modelMatrix);



        for (int i = 0; i < RANDURI_MATRICE; i++) {
            for (int j = 0; j < COLOANE_MATRICE; j++) {
                modelMatrix = glm::mat3(1);
                modelMatrix *= transform2D::Translate(start_matrix_X, start_matrix_Y - dimensiune_patrat_matrice);
                if (matrix_mesh[i][j] == "matrix_square") {
                    modelMatrix *= transform2D::Translate(10, 10);
                    modelMatrix *= transform2D::Scale(50, 50);
                }
                else {
                    modelMatrix *= transform2D::Scale(dimensiune_patrat_matrice, dimensiune_patrat_matrice);
                }
                RenderMesh2D(meshes[matrix_mesh[i][j]], shaders["VertexColor"], modelMatrix);
                start_matrix_X += SQUARE_SIDE_MATRIX + spatiu_matrice;
            }
            start_matrix_Y = start_matrix_Y - SQUARE_SIDE_MATRIX - spatiu_matrice;
            start_matrix_X = 600.0f;
        }
        //resetam coordonatele matricei, pentru a le folosi ulterior
        start_matrix_X = 600.0f;
        start_matrix_Y = logicalHeight - 400.0f;

        //render the square
        modelMatrix = glm::mat3(1);
        modelMatrix *= transform2D::Translate(180, 80);
        modelMatrix *= transform2D::Scale(80, 80);
        RenderMesh2D(meshes["rectangle"], shaders["VertexColor"], modelMatrix);

        //render the turrete
        modelMatrix = glm::mat3(1);
        modelMatrix *= transform2D::Translate(200, 550);
        modelMatrix *= transform2D::Scale(50, 50);
        RenderMesh2D(meshes["turret"], shaders["VertexColor"], modelMatrix);

        //render the engine
        modelMatrix = glm::mat3(1);
        modelMatrix *= transform2D::Translate(180, 350);
        modelMatrix *= transform2D::Scale(80, 80);
        RenderMesh2D(meshes["engine"], shaders["VertexColor"], modelMatrix);

        //render the bumper
        modelMatrix = glm::mat3(1);
        modelMatrix *= transform2D::Translate(180, 810);
        modelMatrix *= transform2D::Scale(80, 80);
        RenderMesh2D(meshes["bumper"], shaders["VertexColor"], modelMatrix);

        if (punPatrat)
        {
            float half_square_size = 35;
            float GAME_OBJECT_SCALE = 100.0f;
            modelMatrix = glm::mat3(1);
            modelMatrix *= transform2D::Translate(coordMouseX - half_square_size, coordMouseY - half_square_size);
            modelMatrix *= transform2D::Scale(dimensiune_patrat_matrice, dimensiune_patrat_matrice);
            RenderMesh2D(meshes[NumeMesh], shaders["VertexColor"], modelMatrix);
        }

        connected_matrix = IsMatrixConnected(matrix_mesh);
        if (no_placed_squares > NR_PATRATE_STATUS_BAR || connected_matrix == 0) {
            start_button_color = "start_button_red";
        }
        else {
            start_button_color = "start_button_green";
        }



    }
    else {
        // render for breakout
        float offset = 2.0f;
        int platform_width = 0;
        int platform_height = 0;
        int min_i = 99, min_j = 99;
        int max_i = -1, max_j = -1;
        int i_for_max_height = 0;

        int score_coord = 20;


        // camera shake
        float shakeX = 0.0f, shakeY = 0.0f;

        if (shakeTime > 0.0f) {

            shakeTime -= deltaTimeSeconds;

            // random intre -1 si +1
            float rx = (rand() % 200 - 100) / 100.f;
            float ry = (rand() % 200 - 100) / 100.f;

            shakeX = rx * shakeIntensity;
            shakeY = ry * shakeIntensity;

            // fade out
            shakeIntensity *= 0.9f;
        }

        glm::mat3 cameraShakeMatrix = glm::mat3(1);
        cameraShakeMatrix *= transform2D::Translate(shakeX, shakeY);



        //meniul de restart
        if (showEndScreen) {
            std::string text = gameWon ? "YOU WON!" : "YOU LOST!";
            glm::vec3 color = gameWon ? glm::vec3(0, 1, 0) : glm::vec3(1, 0, 0);

            // titlu
            textRenderer->RenderText(
                text,
                camera_width / 2 - 400,
                camera_height / 4 + 50,
                3.0f,
                color
            );

            // scorul
            std::string scorStr = "Final Score: " + std::to_string(score);
            textRenderer->RenderText(
                scorStr,
                camera_width / 2 - 150,
                camera_height / 2 - 20,
                0.7f,
                glm::vec3(1, 1, 1)
            );

            textRenderer->RenderText(
                "RESTART",
                camera_width / 2 - 110,
                camera_height - camera_height / 4,
                0.7f,
                glm::vec3(1, 1, 1)
            );
            return;
        }

        std::string scorText = "Score: " + std::to_string(score);
        textRenderer->RenderText(scorText, score_coord, score_coord, 0.60f, glm::vec3(0, 1, 0));

        for (int i = 0; i < lifes; i++) {
            modelMatrix = glm::mat3(1);
            modelMatrix *= transform2D::Translate(logicalWidth - (i + 1) * 50.0f - 20.0f, logicalHeight - 20.0f);
            modelMatrix *= transform2D::Scale(0.8, 0.8);
            RenderMesh2D(meshes["heart"], shaders["VertexColor"], modelMatrix);
        }

        //am folosti coordonatele minime si maxime pentru a calcula latimea si inaltimea platformei
        for (int i = 0; i < RANDURI_MATRICE; i++) {
            for (int j = 0; j < COLOANE_MATRICE; j++) {
                if (matrix_mesh[i][j] != "matrix_square") {
                    if (i < min_i) {
                        min_i = i;
                    }
                    if (j < min_j) {
                        min_j = j;
                    }
                    if (i > max_i) {
                        max_i = i;
                    }
                    if (j > max_j) {
                        max_j = j;
                        i_for_max_height = i;
                    }
                }
            }
        }
        platform_height = (max_i - min_i + 1) * SQUARE_SIDE_MATRIX;
        platform_width = (max_j - min_j + 1) * SQUARE_SIDE_MATRIX;

        float start_platform_X = logicalWidth / 2 - ((float)platform_width / 2) + move_platform_x;
        float platform_base_Y = logicalHeight / 20;
        float start_platform_Y = platform_base_Y + platform_height;
        //cout << platform_height << " " << platform_width << "\n";
        //randare platforma
        for (int i = min_i; i < max_i + 1; i++) {
            for (int j = min_j; j < max_j + 1; j++) {
                if (matrix_mesh[i][j] != "matrix_square") {
                    modelMatrix = glm::mat3(1);
                    modelMatrix *= transform2D::Translate(start_platform_X, start_platform_Y);
                    modelMatrix *= transform2D::Scale(SQUARE_SIDE_MATRIX, SQUARE_SIDE_MATRIX);
                    RenderMesh2D(meshes[matrix_mesh[i][j]], shaders["VertexColor"], modelMatrix);
                }
                start_platform_X += SQUARE_SIDE_MATRIX;
            }
            start_platform_Y = start_platform_Y - SQUARE_SIDE_MATRIX;
            start_platform_X = logicalWidth / 2 - ((float)platform_width / 2) + move_platform_x;
        }

        //logica pentru minge
        //cout << "height este " << platform_height<<"\n";
        float ball_start_Y = platform_base_Y + platform_height + SQUARE_SIDE_MATRIX + SQUARE_SIDE_MATRIX / 2 + move_ball_y;
        float ball_start_X = logicalWidth / 2 + move_ball_x;

        // lansarea mingii
        if (!ballLaunched && start_ball_movement) {
            float angle = glm::radians(45.0f);
            vx = cos(angle) * viteza_minge;
            vy = sin(angle) * viteza_minge;
            ballLaunched = true;
        }

        // miscarea mingii dupa lansare
        if (ballLaunched) {
            move_ball_x += vx;
            move_ball_y += vy;
        }

        // RENDER MINGE
        modelMatrix = glm::mat3(1);
        modelMatrix *= transform2D::Translate(ball_start_X, ball_start_Y);
        RenderMesh2D(meshes["ball"], shaders["VertexColor"], modelMatrix);
        float start_brick_X = 0;
        float start_brick_Y = logicalHeight - logicalHeight / 8;
        int BRICK_SPACING = 5;
        int BRICK_SCALE = 78;
        int BRICK_WIDTH_TOTAL = BRICK_WIDTH * BRICK_SCALE + BRICK_SPACING;
        int BRICK_LENGTH_TOTAL = BRICK_LENGTH * BRICK_SCALE + BRICK_SPACING;

        //resize la caramizi
        for (int k = 0; k < explodingX.size(); ++k) {
            if (explodingScale[k] > 0.0f) {
                modelMatrix = glm::mat3(1);
                modelMatrix *= transform2D::Translate(explodingX[k], explodingY[k]);
                modelMatrix *= transform2D::Scale(explodingScale[k] * BRICK_SCALE, explodingScale[k] * BRICK_SCALE);
                RenderMesh2D(meshes["gray_brick"], shaders["VertexColor"], modelMatrix);

                explodingScale[k] -= 0.05f;
                if (explodingScale[k] < 0.0f) explodingScale[k] = 0.0f;
            }
        }




        for (int i = 0; i < RANDURI_BREAKOUT; i++) {
            for (int j = 0; j < COLOANE_BREAKOUT; j++) {
                int hit = BallTouchBrick(start_brick_X, start_brick_Y,
                    BRICK_WIDTH_TOTAL, BRICK_LENGTH_TOTAL,
                    ball_start_X, ball_start_Y, raza_minge);

                if (hit > 0 && matrix_breakout[i][j] != "gol")
                {
                    switch (hit)
                    {
                    case 1: // LEFT
                        vx = -fabs(vx);
                        ball_start_X = start_brick_X - raza_minge - offset;
                        break;

                    case 2: // RIGHT
                        vx = fabs(vx);
                        ball_start_X = start_brick_X + BRICK_WIDTH_TOTAL + raza_minge + offset;
                        break;

                    case 3: // TOP
                        vy = fabs(vy);
                        ball_start_Y = start_brick_Y + BRICK_LENGTH_TOTAL + raza_minge + offset;
                        break;

                    case 4: // BOTTOM
                        vy = -fabs(vy);
                        ball_start_Y = start_brick_Y - raza_minge - offset;
                        break;

                    case 5: // CORNER
                        vx = -vx;
                        vy = -vy;
                        break;
                    }

                    //sincronizare pozitie minge
                    move_ball_x = ball_start_X - logicalWidth / 2;
                    move_ball_y = ball_start_Y - (platform_base_Y + platform_height + SQUARE_SIDE_MATRIX + SQUARE_SIDE_MATRIX / 2);
                    // Logica caramizi rezistente
                    for (int k = 0; k < BRICK_COLORS.size(); k++) {
                        if (matrix_breakout[i][j] == BRICK_COLORS[k] && k < BRICK_COLORS.size() - 1) {
                            matrix_breakout[i][j] = BRICK_COLORS[k + 1]; // trece la urmatoarea culoare
                            score += brick_point * k;
                            //shake pt spargerea caramizii
                            shakeTime = 0.15f;
                            shakeIntensity = 5.0f;
                            //adaugam coordonatele caramizii sparte pentru animatie
                            if (k + 1 == BRICK_COLORS.size() - 1) {
                                explodingX.push_back(start_brick_X);
                                explodingY.push_back(start_brick_Y);
                                explodingScale.push_back(1.0f);
                            }

                            break;
                        }
                    }
                    // cout << "mingea a spart un brick\n";
                }
                modelMatrix = glm::mat3(1);
                modelMatrix *= transform2D::Translate(start_brick_X, start_brick_Y);
                modelMatrix *= transform2D::Scale(BRICK_SCALE, BRICK_SCALE);
                RenderMesh2D(meshes[matrix_breakout[i][j]], shaders["VertexColor"], cameraShakeMatrix * modelMatrix);
                start_brick_X += BRICK_WIDTH_TOTAL;
            }
            start_brick_Y -= BRICK_LENGTH_TOTAL;
            start_brick_X = 0;
        }
        // conditia ca mingea sa loveasca platforma
        start_platform_Y = platform_base_Y + SQUARE_SIDE_MATRIX;

        int hitType = BallTouchPlatform(
            start_platform_X, start_platform_Y,
            platform_width, platform_height,
            ball_start_X, ball_start_Y, raza_minge);

        if (ballLaunched)
        {
            switch (hitType)
            {
            case 0:
                break;

            case 1: // stanga
                cout << "atinge partea stanga a platformei\n";
                vx = -fabs(vx);
                ball_start_X = start_platform_X - raza_minge - offset;
                break;

            case 2: // dreapta
                cout << "atinge partea dreapta a platformei\n";
                vx = fabs(vx);
                ball_start_X = start_platform_X + platform_width + raza_minge + offset;
                break;

            case 3: // sus
                cout << "atinge partea superioara a platformei\n";
                vy = fabs(vy);
                ball_start_Y = start_platform_Y + platform_height + raza_minge + offset;
                break;

            case 4: // jos
                cout << "atinge partea inferioara a platformei\n";
                vy = -fabs(vy);
                ball_start_Y = start_platform_Y - raza_minge - offset;
                break;

            }
        }


        //coliziuni cu peretii
        // dreapta        
        if (ball_start_X + raza_minge >= logicalWidth) {
            vx = -fabs(vx);
            ball_start_X = logicalWidth - raza_minge - offset;
        }
        // stanga
        if (ball_start_X - raza_minge <= 0) {
            vx = fabs(vx);
            ball_start_X = raza_minge + offset;
        }
        // Sus
        if (ball_start_Y + raza_minge >= logicalHeight) {
            vy = -fabs(vy);
            ball_start_Y = logicalHeight - raza_minge - offset;
        }
        // Jos
        if (ball_start_Y - raza_minge <= 0) {
            ballLaunched = false;
            start_ball_movement = false;
            vx = 0;
            vy = 0;
            move_platform_x = 0;
            move_ball_x = 0;
            move_ball_y = 0;
            lifes -= 1;
            shakeTime = 0.25f;
            shakeIntensity = 10.0f;
            if (lifes == 0) {
                lifes = 3;
                gameLost = true;
                showEndScreen = true;

            }

        }


        //logica pentru joc castigat
        bool allDestroyed = true;

        for (int i = 0; i < RANDURI_BREAKOUT; i++) {
            for (int j = 0; j < COLOANE_BREAKOUT; j++) {

                if (matrix_breakout[i][j] != "gol") {
                    allDestroyed = false;
                    break;
                }
            }
        }
        if (allDestroyed) {
            gameWon = true;
            showEndScreen = true;
            lifes = 3;
            ballLaunched = false;
            start_ball_movement = false;
            vx = 0;
            vy = 0;
            move_platform_x = 0;
            move_ball_x = 0;
            move_ball_y = 0;
        }

    }

}


void ArcadeMachine::FrameEnd()
{
}


/*
 *  These are callback functions. To find more about callbacks and
 *  how they behave, see `input_controller.h`.
 */


void ArcadeMachine::OnInputUpdate(float deltaTime, int mods)
{
    int viteza = 1000;
    if (window->KeyHold(GLFW_KEY_RIGHT)) {
        move_platform_x += viteza * deltaTime;
        if (!start_ball_movement) {
            move_ball_x += viteza * deltaTime;
        }

    }
    if (window->KeyHold(GLFW_KEY_LEFT)) {
        move_platform_x -= viteza * deltaTime;
        if (!start_ball_movement) {
            move_ball_x -= viteza * deltaTime;
        }

    }

}


void ArcadeMachine::OnKeyPress(int key, int mods)
{
    if (key == GLFW_KEY_SPACE && start == 1) {
        //start match
        start_ball_movement = 1;
    }
}


void ArcadeMachine::OnKeyRelease(int key, int mods)
{
    // Add key release event

}


void ArcadeMachine::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    // Add mouse move event
    if (punPatrat) {
        glm::ivec2 resolution = window->GetResolution();
        coordMouseX = (float)mouseX * camera_width / resolution.x;
        coordMouseY = camera_height - (float)mouseY * camera_height / resolution.y;
    }
}


void ArcadeMachine::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{

    glm::ivec2 resolution = window->GetResolution();

    coordMouseX = (float)mouseX * camera_width / resolution.x;
    coordMouseY = camera_height - (float)mouseY * camera_height / resolution.y;

    const float BLOCK_HEIGHT_RESPONSIVE = camera_height / 4.0f;
    const float SCALE_FACTOR = BLOCK_HEIGHT_RESPONSIVE / frame_object_height;

    float frameX = START_X;
    float frameY = logicalHeight - BLOCK_HEIGHT_RESPONSIVE;
    if (button == GLFW_MOUSE_BUTTON_RIGHT) {


        float margineSus = logicalHeight / 4;
        float margineJos = margineSus - 30;
        float margineStanga = logicalWidth / 2 - 110;
        float margineDreapta = margineStanga + 170;

        if (coordMouseX > margineStanga && coordMouseX < margineDreapta &&
            coordMouseY > margineJos && coordMouseY < margineSus && showEndScreen) {
            showEndScreen = 0;
            start = 0;
            score = 0;
            move_platform_x = 0;
            move_ball_x = 0;
            move_ball_y = 0;
            for (int i = 0; i < RANDURI_BREAKOUT; i++) {
                for (int j = 0; j < COLOANE_BREAKOUT; j++) {
                    int color_index = (i + j) % NUM_BRICK_TYPES;
                    if (color_index == 6) {
                        color_index = 1;
                    }
                    matrix_breakout[i][j] = BRICK_COLORS[color_index];
                }
            }

        }


        for (int i = 0; i < 4; ++i) {
            float frameTop = frameY + frame_object_height * SCALE_FACTOR;
            float frameBottom = frameY;
            float frameRight = frameX + frame_object_width * SCALE_FACTOR;
            float frameLeft = frameX;

            if (coordMouseX > frameLeft && coordMouseX < frameRight &&
                coordMouseY > frameBottom && coordMouseY < frameTop) {
                punPatrat = 1;
                switch (i) {
                case 0: NumeMesh = "bumper"; cout << "sunt in primul cadran\n"; break;
                case 1: NumeMesh = "turret"; cout << "sunt in al doilea cadran\n"; break;
                case 2: NumeMesh = "engine"; cout << "sunt in al treilea cadran\n"; break;
                case 3: NumeMesh = "rectangle"; cout << "sunt in al patrulea cadran\n"; break;
                }
                break;
            }
            frameY -= BLOCK_HEIGHT_RESPONSIVE;
        }
    }
}

void ArcadeMachine::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    glm::ivec2 resolution = window->GetResolution();
    float half_square_size = 35;
    //cout << "codul pentru buton e" << button << "\n";
    coordMouseX = (float)mouseX * camera_width / resolution.x;
    coordMouseY = camera_height - (float)mouseY * camera_height / resolution.y;


    float frameLeft = 600.0f;
    float frameTop = logicalHeight - 400.0f;
    float frameRight = frameLeft + dimensiune_patrat_matrice * COLOANE_MATRICE;
    float frameBottom = frameTop - dimensiune_patrat_matrice * RANDURI_MATRICE;

    if (button == GLFW_MOUSE_BUTTON_RIGHT && punPatrat) {
        punPatrat = 0;
        if (coordMouseX >= frameLeft && coordMouseX < frameRight &&
            coordMouseY <= frameTop && coordMouseY > frameBottom) {

            int i = (int)((frameTop - coordMouseY) / dimensiune_patrat_matrice);

            int j = (int)((coordMouseX - frameLeft) / dimensiune_patrat_matrice);

            if (i >= 0 && i < RANDURI_MATRICE && j >= 0 && j < COLOANE_MATRICE) {
                //cout << "se va pune pe pozitiile din matrice: i=" << i << " col=" << j << "\n";
                if (matrix_mesh[i][j] == "matrix_square" && NumeMesh == "rectangle") {
                    matrix_mesh[i][j] = NumeMesh;

                    if (no_placed_squares < NR_PATRATE_STATUS_BAR && status_bar_mesh[NR_PATRATE_STATUS_BAR - no_placed_squares - 1] == "square1_green") {
                        status_bar_mesh[NR_PATRATE_STATUS_BAR - no_placed_squares - 1] = "empty";
                    }
                    no_placed_squares++;

                }
                /*     cout << "s-a pus elementul in matrice.\n";*/
            }
            else {
                cout << "Index out of range: i=" << i << " col=" << j << "\n";
            }
        }
    }

    if (button == GLFW_MOUSE_BUTTON_MIDDLE) {
        if (coordMouseX >= frameLeft && coordMouseX < frameRight &&
            coordMouseY <= frameTop && coordMouseY > frameBottom) {

            int i = (int)((frameTop - coordMouseY) / dimensiune_patrat_matrice);
            int j = (int)((coordMouseX - frameLeft) / dimensiune_patrat_matrice);

            if (i >= 0 && i < RANDURI_MATRICE && j >= 0 && j < COLOANE_MATRICE) {
                if (matrix_mesh[i][j] != "matrix_square") {
                    matrix_mesh[i][j] = "matrix_square";
                    no_placed_squares--;
                    if (no_placed_squares < NR_PATRATE_STATUS_BAR && status_bar_mesh[NR_PATRATE_STATUS_BAR - no_placed_squares - 1] == "empty") {
                        status_bar_mesh[NR_PATRATE_STATUS_BAR - no_placed_squares - 1] = "square1_green";
                    }

                }
            }
            else {
                cout << "Index out of range: i=" << i << " col=" << j << "\n";
            }
        }
    }

    if (button == GLFW_MOUSE_BUTTON_RIGHT) {
        float frameLeft = start_status_bar_X;
        float frameTop = logicalHeight - 20.0f;
        float frameRight = frameLeft + 80.0f;
        float frameBottom = frameTop - 80.0f;
        //cout << "pe X avem: " << frameLeft << " " << frameRight << "\n";
        //cout << "pe Y avem: " << frameBottom << " " << frameTop << "\n";
        //cout << "coordonatele mouse-ului sunt: " << coordMouseX << " " << coordMouseY << "\n"; 
        if (coordMouseX >= frameLeft && coordMouseX < frameRight &&
            coordMouseY <= frameTop && coordMouseY > frameBottom) {

            //cout << "am apasat pe start\"n";
            if (start_button_color == "start_button_green") {
                start = 1;
            }

        }
    }


}


void ArcadeMachine::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}


void ArcadeMachine::OnWindowResize(int width, int height)
{
    glm::ivec2 resolution = window->GetResolution();

    float current_aspect_ratio = (float)width / (float)height;
    float logical_aspect_ratio = logicalWidth / logicalHeight;

    if (current_aspect_ratio > logical_aspect_ratio) {

        camera_height = logicalHeight;
        camera_width = logicalHeight * current_aspect_ratio;
    }
    else {
        camera_width = logicalWidth;
        camera_height = logicalWidth / current_aspect_ratio;
    }
    auto camera = GetSceneCamera();
    camera->SetOrthographic(0, camera_width, 0, camera_height, 0.01f, 400);

    glViewport(0, 0, width, height);
}


bool IsMatrixConnected(std::string mat[RANDURI_MATRICE][COLOANE_MATRICE]) {
    int total = 0;
    int si = -1, sj = -1;
    for (int i = 0; i < RANDURI_MATRICE; ++i) {
        for (int j = 0; j < COLOANE_MATRICE; ++j) {
            if (mat[i][j] != "matrix_square") {
                ++total;
                if (si == -1) { si = i; sj = j; }
            }
        }
    }

    if (total <= 1) return true;

    bool visited[RANDURI_MATRICE][COLOANE_MATRICE] = {};
    std::queue<std::pair<int, int>> q;
    q.push({ si, sj });
    visited[si][sj] = true;
    int count = 0;

    const int di[4] = { -1, 1, 0, 0 };
    const int dj[4] = { 0, 0, -1, 1 };

    while (!q.empty()) {
        auto p = q.front(); q.pop();
        int i = p.first, j = p.second;
        if (mat[i][j] != "matrix_square") ++count;

        for (int d = 0; d < 4; ++d) {
            int ni = i + di[d], nj = j + dj[d];
            if (ni >= 0 && ni < RANDURI_MATRICE && nj >= 0 && nj < COLOANE_MATRICE && !visited[ni][nj]) {
                if (mat[ni][nj] != "matrix_square") {
                    visited[ni][nj] = true;
                    q.push({ ni, nj });
                }
            }
        }
    }
    return count == total;
}

//brick_X, brick_Y – colt stanga - jos al dreptunghiului
//brickWidth, brickHeight – latimea și inaltimea dreptunghiului
//circle_X, circle_Y – centrul bilei

int BallTouchPlatform(float brick_X, float brick_Y, float brickWidth, float brickHeight,
    float circle_X, float circle_Y, float circleRadius)
{
    // Normalize rectangle coords
    float rectLeft = std::min(brick_X, brick_X + brickWidth);
    float rectRight = std::max(brick_X, brick_X + brickWidth);
    float rectBottom = std::min(brick_Y, brick_Y + brickHeight);
    float rectTop = std::max(brick_Y, brick_Y + brickHeight);

    // Closest point to circle (no clamp function)
    float close_X = circle_X;
    float close_Y = circle_Y;

    if (circle_X < rectLeft)        close_X = rectLeft;
    else if (circle_X > rectRight)  close_X = rectRight;

    if (circle_Y < rectBottom)      close_Y = rectBottom;
    else if (circle_Y > rectTop)    close_Y = rectTop;

    float dx = close_X - circle_X;
    float dy = close_Y - circle_Y;

    float distSq = dx * dx + dy * dy;

    if (distSq > circleRadius * circleRadius)
        return 0; // no hit


    // Determine hit side
    bool isLeft = (close_X == rectLeft);
    bool isRight = (close_X == rectRight);
    bool isTop = (close_Y == rectTop);
    bool isBottom = (close_Y == rectBottom);

    // LEFT / RIGHT first
    if (isLeft)  return 1;
    if (isRight) return 2;

    // TOP / BOTTOM
    if (isTop)    return 3;
    if (isBottom) return 4;

    return 0;
}

int BallTouchBrick(float brick_X, float brick_Y, float brickWidth, float brickHeight,
    float circle_X, float circle_Y, float circleRadius)
{
    float rectLeft = std::min(brick_X, brick_X + brickWidth);
    float rectRight = std::max(brick_X, brick_X + brickWidth);
    float rectBottom = std::min(brick_Y, brick_Y + brickHeight);
    float rectTop = std::max(brick_Y, brick_Y + brickHeight);

    float close_X = circle_X;
    float close_Y = circle_Y;

    if (circle_X < rectLeft) close_X = rectLeft;
    else if (circle_X > rectRight) close_X = rectRight;

    if (circle_Y < rectBottom) close_Y = rectBottom;
    else if (circle_Y > rectTop) close_Y = rectTop;

    float dx = close_X - circle_X;
    float dy = close_Y - circle_Y;

    float distSq = dx * dx + dy * dy;

    if (distSq > circleRadius * circleRadius)
        return 0;

    bool isLeft = (close_X == rectLeft);
    bool isRight = (close_X == rectRight);
    bool isTop = (close_Y == rectTop);
    bool isBottom = (close_Y == rectBottom);

    // corner
    if ((isLeft || isRight) && (isTop || isBottom))
        return 5;

    if (close_X > rectLeft && close_X < rectRight)
    {
        if (isTop) return 3;
        if (isBottom) return 4;
    }

    if (close_Y > rectBottom && close_Y < rectTop)
    {
        if (isLeft) return 1;
        if (isRight) return 2;
    }

    return 0;
}
