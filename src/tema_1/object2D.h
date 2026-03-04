#pragma once

#include <string>
#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"


namespace object2D
{

    // Create square with given bottom left corner, length and color
    Mesh* CreateSquare(const std::string& name, glm::vec3 leftBottomCorner, float length, glm::vec3 color, bool fill = false);
    Mesh* CreateRectangle(const std::string& name, glm::vec3 leftBottomCorner, float length, float width, glm::vec3 color, bool fill = false);
    Mesh* CreateTurret(const std::string& name, glm::vec3 leftBottomCorner, bool fill = false);
    Mesh* CreateEngine(const std::string& name, glm::vec3 leftBottomCorner, bool fill = false);
    Mesh* CreateBumper(const std::string& name, glm::vec3 leftBottomCorner, bool fill = false);
    Mesh* CreateStartButton(const std::string& name, glm::vec3 leftBottomCorner, float length, glm::vec3 color, bool fill = false);
    Mesh* CreateBall(const std::string& name, glm::vec3 leftBottomCorner, bool fill = false);
    Mesh* CreateHeart(const std::string& name, glm::vec3 corner, bool fill);
}
