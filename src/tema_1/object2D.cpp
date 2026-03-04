#include "object2D.h"

#include <vector>
#include <cmath>
#include "core/engine.h"
#include "utils/gl_utils.h"


Mesh* object2D::CreateSquare(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float length,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length, 0, 0), color),
        VertexFormat(corner + glm::vec3(length, length, 0), color),
        VertexFormat(corner + glm::vec3(0, length, 0), color)
    };

    Mesh* square = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2, 3 };

    if (!fill) {
        square->SetDrawMode(GL_LINE_LOOP);
    }
    else {
        // Draw 2 triangles. Add the remaining 2 indices
        indices.push_back(0);
        indices.push_back(2);
    }

    square->InitFromData(vertices, indices);
    return square;
}

Mesh* object2D::CreateRectangle(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float length, float width,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(width, 0, 0), color),
        VertexFormat(corner + glm::vec3(width, length, 0), color),
        VertexFormat(corner + glm::vec3(0, length, 0), color)
    };

    Mesh* square = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2, 3 };

    if (!fill) {
        square->SetDrawMode(GL_LINE_LOOP);
    }
    else {
        // Draw 2 triangles. Add the remaining 2 indices
        indices.push_back(0);
        indices.push_back(2);
    }

    square->InitFromData(vertices, indices);
    return square;
}

Mesh* object2D::CreateTurret(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    bool fill)
{
    glm::vec3 color1 = glm::vec3(1.0f, 0.6f, 0.0f);
    glm::vec3 color2 = glm::vec3(0.3f, 0.3f, 0.3f);
    glm::vec3 color3 = glm::vec3(0.5f, 0.2f, 0.8f);
    //pentru semicerc
    int start = 1;
    float unghi = 180.0f;
    float raza = 0.5f;
    unsigned int vertex_count = 0;
    //pentru restul
    glm::vec3 corner = leftBottomCorner;
    float block_size = 1;
    float cannon_height = 3;
    float margin_from_left = 0.1;
    float margin_from_right = 0.9;
    float peak_height = 0.5;
    glm::vec3 arc_center = corner + glm::vec3(0.5f, 1.0f, 0);

    std::vector<VertexFormat> vertices =
    {
        //patratul de la baza
        VertexFormat(corner, color1),
        VertexFormat(corner + glm::vec3(block_size, 0, 0), color1),
        VertexFormat(corner + glm::vec3(block_size, block_size, 0), color1),
        VertexFormat(corner + glm::vec3(0, block_size, 0), color1),
        //dreptunghiul
        VertexFormat(corner + glm::vec3(margin_from_left, block_size, 0), color2),
        VertexFormat(corner + glm::vec3(margin_from_right, block_size, 0), color2),
        VertexFormat(corner + glm::vec3(margin_from_right, block_size + cannon_height, 0), color2), // 4: dreapta-sus (1, 3)
        VertexFormat(corner + glm::vec3(margin_from_left, block_size + cannon_height, 0), color2),  // 5: stânga-sus (0, 3)
        //trapezul varful
        VertexFormat(corner + glm::vec3(margin_from_left, block_size + cannon_height, 0), color3),
        VertexFormat(corner + glm::vec3(margin_from_right, block_size + cannon_height, 0), color3),
        VertexFormat(corner + glm::vec3(block_size, block_size + cannon_height + peak_height, 0), color3), // 4: dreapta-sus (1, 3)
        VertexFormat(corner + glm::vec3(0, block_size + cannon_height + peak_height, 0), color3)
    };

    unsigned int center_index = vertices.size();
    vertices.push_back(VertexFormat(arc_center, color3));

    Mesh* Turret = new Mesh(name);
    std::vector<unsigned int> indices;

    if (!fill) {
        Turret->SetDrawMode(GL_LINE_LOOP);
    }
    else {
        // Draw 2 triangles. Add the remaining 2 indices
        indices = { 0, 1, 2,
                    0, 2, 3,
                    4, 5, 6,
                    4, 6, 7,
                    8, 9, 10,
                    8, 10, 11 };
        Turret->SetDrawMode(GL_TRIANGLES);
    }
    for (float i = 0.0f; i <= unghi; i += 1.0f) {
        float x = arc_center.x + raza * cosf(glm::radians(i));
        float y = arc_center.y + raza * sinf(glm::radians(i));
        vertices.push_back(VertexFormat(glm::vec3(x, y, 3), color3));
        indices.push_back(center_index);
        indices.push_back(center_index + vertex_count);
        indices.push_back(center_index + vertex_count + 1);
        vertex_count++;
    }

    Turret->InitFromData(vertices, indices);
    return Turret;
}

Mesh* object2D::CreateEngine(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;
    glm::vec3 color1 = glm::vec3(1.0f, 0.6f, 0.0f);
    glm::vec3 color2 = glm::vec3(1.0f, 0.3f, 0.0f);
    glm::vec3 color3 = glm::vec3(0.5f, 0.2f, 0.8f);

    float block_size = 1;
    float cannon_height = 3;
    float margin_from_left = 0.1;
    float margin_from_right = 0.9;
    float peak_height = 0.5;
    float flame_height = -0.6;
    std::vector<VertexFormat> vertices =
    {
        //patratul de la baza
         VertexFormat(corner, color1),
         VertexFormat(corner + glm::vec3(block_size, 0, 0), color1),
         VertexFormat(corner + glm::vec3(block_size, block_size, 0), color1),
         VertexFormat(corner + glm::vec3(0, block_size, 0), color1),

         //flacarile 
          VertexFormat(corner + glm::vec3(margin_from_left, 0 , 0), color2),
          VertexFormat(corner + glm::vec3(margin_from_right, 0, 0), color2),
          VertexFormat(corner + glm::vec3(margin_from_left, flame_height, 0), color2),
          //triunghi2 de la flacari
          VertexFormat(corner + glm::vec3(margin_from_left, 0 , 0), color2),
          VertexFormat(corner + glm::vec3(margin_from_right, 0, 0), color2),
          VertexFormat(corner + glm::vec3(margin_from_right - 0.3, flame_height - 0.1, 0), color2),
          //t3
          VertexFormat(corner + glm::vec3(margin_from_left, 0 , 0), color2),
          VertexFormat(corner + glm::vec3(margin_from_right, 0, 0), color2),
          VertexFormat(corner + glm::vec3(margin_from_right - 0.6, flame_height - 0.2, 0), color2),
          //t4
          VertexFormat(corner + glm::vec3(margin_from_left, 0 , 0), color2),
          VertexFormat(corner + glm::vec3(margin_from_right, 0, 0), color2),
          VertexFormat(corner + glm::vec3(margin_from_right, flame_height, 0), color2),

    };

    Mesh* engine = new Mesh(name);
    std::vector<unsigned int> indices;

    if (!fill) {
        engine->SetDrawMode(GL_LINE_LOOP);
    }
    else {
        // Draw 2 triangles. Add the remaining 2 indices
        indices = { 0, 1, 2,
                    0, 2, 3,
                    4, 5, 6,
                    7, 8 ,9,
                    10, 11, 12,
                    13, 14, 15
        };
    }

    engine->InitFromData(vertices, indices);
    return engine;
}

Mesh* object2D::CreateBumper(
    const std::string& name,
    glm::vec3 corner,
    bool fill)
{
    glm::vec3 color = glm::vec3(0.5f, 0.2f, 0.8f);
    int start = 1;
    float block_size = 1.0f;
    float unghi = 180.0f;
    float raza = 1.5f;


    glm::vec3 arc_center = corner + glm::vec3(0.5f, 1.0f, 0);

    unsigned int vertex_count = 0;

    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;


    glm::vec3 colorBase = glm::vec3(0.9f, 0.9f, 0.9f);
    glm::vec3 colorArc = glm::vec3(0.5f, 0.2f, 0.8f);

    vertices.push_back(VertexFormat(corner, colorBase));
    vertices.push_back(VertexFormat(corner + glm::vec3(block_size, 0, 0), colorBase));
    vertices.push_back(VertexFormat(corner + glm::vec3(block_size, block_size, 0), colorBase));
    vertices.push_back(VertexFormat(corner + glm::vec3(0, block_size, 0), colorBase));

    //primul triunghi
    indices.push_back(0); indices.push_back(1); indices.push_back(2);
    //al doilea
    indices.push_back(0); indices.push_back(2); indices.push_back(3);

    unsigned int center_index = vertices.size();
    vertices.push_back(VertexFormat(arc_center, color));

    for (float i = 0.0f; i <= unghi; i += 1.0f) {
        // Conversia corectă: folosim i ca float pentru glm::radians
        float x = arc_center.x + raza * cosf(glm::radians(i));
        float y = arc_center.y + raza * sinf(glm::radians(i));
        vertices.push_back(VertexFormat(glm::vec3(x, y, 0), color));
        indices.push_back(center_index);
        indices.push_back(center_index + vertex_count);
        indices.push_back(center_index + vertex_count + 1);

        vertex_count++;
    }

    Mesh* bumper = new Mesh(name);

    bumper->InitFromData(vertices, indices);
    return bumper;
}

Mesh* object2D::CreateStartButton(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float length,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length / 2, 0, 0), color),
        VertexFormat(corner + glm::vec3(length / 2, length, 0), color),
        VertexFormat(corner + glm::vec3(0, length, 0), color),
        //triunghi 1
        VertexFormat(corner + glm::vec3(length / 2, length / 2, 0), color),
        VertexFormat(corner + glm::vec3(length , length, 0), color),
        VertexFormat(corner + glm::vec3(length / 2, length, 0), color),
        //triunghi2
        VertexFormat(corner + glm::vec3(length / 2, length / 2, 0), color),
        VertexFormat(corner + glm::vec3(length , 0, 0), color),
        VertexFormat(corner + glm::vec3(length / 2, 0, 0), color),



    };

    Mesh* square = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2, 3, 4, 5 ,6,7,8,9 };

    if (!fill) {
        square->SetDrawMode(GL_LINE_LOOP);
    }
    else {
        // Draw 2 triangles. Add the remaining 2 indices
        indices = {
        0, 1, 2,   // triunghi 1 (partea de jos a dreptunghiului)
        0, 2, 3,   // triunghi 2 (partea de sus)
        4, 5, 6,    // triunghiul 
        7, 8, 9
        };

    }

    square->InitFromData(vertices, indices);
    return square;
}

Mesh* object2D::CreateBall(
    const std::string& name,
    glm::vec3 corner,
    bool fill)
{
    glm::vec3 color = glm::vec3(0.2f, 0.2f, 0.8f);
    int start = 1;
    float unghi = 360.0f;
    float raza_minge = 20.0f;


    glm::vec3 arc_center = corner + glm::vec3(0.5f, 1.0f, 0);

    unsigned int vertex_count = 0;

    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;


    glm::vec3 colorBase = glm::vec3(0.9f, 0.9f, 0.9f);
    glm::vec3 colorArc = glm::vec3(0.5f, 0.2f, 0.8f);





    unsigned int center_index = vertices.size();
    vertices.push_back(VertexFormat(arc_center, color));

    for (float i = 0.0f; i <= unghi; i += 1.0f) {
        float x = arc_center.x + raza_minge * cosf(glm::radians(i));
        float y = arc_center.y + raza_minge * sinf(glm::radians(i));
        vertices.push_back(VertexFormat(glm::vec3(x, y, 0), color));
        indices.push_back(center_index);
        indices.push_back(center_index + vertex_count);
        indices.push_back(center_index + vertex_count + 1);
        vertex_count++;
    }

    Mesh* ball = new Mesh(name);

    ball->InitFromData(vertices, indices);
    return ball;
}



Mesh* object2D::CreateHeart(const std::string& name, glm::vec3 corner, bool fill)
{
    float r = 20.0f;
    glm::vec3 color = glm::vec3(1, 0, 0);

    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    // centrele celor doua cercuri
    glm::vec3 c1 = corner + glm::vec3(-r * 0.7f, 0, 0);
    glm::vec3 c2 = corner + glm::vec3(r * 0.7f, 0, 0);

    // varful de jos al inimii
    glm::vec3 bottom = corner + glm::vec3(0, -r * 2.0f, 0);

    unsigned int index_start = 0;


    unsigned int center1 = vertices.size();
    vertices.push_back(VertexFormat(c1, color));

    for (float deg = 0; deg <= 180; deg += 5) {
        float rad = glm::radians(deg);
        float x = c1.x + r * cos(rad);
        float y = c1.y + r * sin(rad);
        vertices.push_back(VertexFormat(glm::vec3(x, y, 0), color));

        if (deg > 0)
        {
            indices.push_back(center1);
            indices.push_back(center1 + (deg / 5));
            indices.push_back(center1 + (deg / 5) + 1);
        }
    }


    unsigned int center2 = vertices.size();
    vertices.push_back(VertexFormat(c2, color));

    for (float deg = 0; deg <= 180; deg += 5) {
        float rad = glm::radians(deg);
        float x = c2.x + r * cos(rad);
        float y = c2.y + r * sin(rad);
        vertices.push_back(VertexFormat(glm::vec3(x, y, 0), color));

        if (deg > 0)
        {
            indices.push_back(center2);
            indices.push_back(center2 + (deg / 5));
            indices.push_back(center2 + (deg / 5) + 1);
        }
    }

    glm::vec3 p_left = c1 + glm::vec3(-r, 0, 0);
    glm::vec3 p_right = c2 + glm::vec3(r, 0, 0);

    unsigned int tri_start = vertices.size();
    vertices.push_back(VertexFormat(p_left, color));
    vertices.push_back(VertexFormat(p_right, color));
    vertices.push_back(VertexFormat(bottom, color));

    indices.push_back(tri_start);
    indices.push_back(tri_start + 1);
    indices.push_back(tri_start + 2);

    Mesh* heart = new Mesh(name);
    heart->InitFromData(vertices, indices);
    return heart;
}
