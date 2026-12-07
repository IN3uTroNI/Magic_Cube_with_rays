//
// Created by neutron on 14.11.2026.
//

#ifndef MYOPENGLPROJECT_CUBE_H
#define MYOPENGLPROJECT_CUBE_H
#define GLM_ENABLE_EXPERIMENTAL

#include <vector>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/vec3.hpp>
#include <glm/glm.hpp>

#include "EBO.h"
#include "shaderClass.h"
#include "VAO.h"
#include "VBO.h"


class Cube {
public:
    // The points
    GLfloat vertices[48];
    // Indices for vertices order
    GLuint indices[36] = {
        0, 1, 2,  2, 3, 0,   // front
        1, 5, 6,  6, 2, 1,   // right
        5, 4, 7,  7, 6, 5,   // back
        4, 0, 3,  3, 7, 4,   // left
        3, 2, 6,  6, 7, 3,   // top
        4, 5, 1,  1, 0, 4    // bottom
    };

    shader cubeShader;
    VAO cubeVAO;
    VBO cubeVBO;
    EBO cubeEBO;

    glm::mat4 modelMatrix = glm::mat4(1.0f);
    glm::vec3 boxMin, boxMax;


    Cube(GLfloat centerPoint_[2], GLfloat height_, GLfloat width_, GLfloat color_[3]);
    void Input(GLFWwindow* window);
    void cubeBind();
    void cubeLink();
    void cubeUnbind();
    void drawCube(float speed, const unsigned int width, const unsigned int height, glm::vec3 rotaiton);
    void cubeDelete();
    void cubeInit();
    void cubeUpdate();

    shader &getCubeShader();
    bool getCollision(GLfloat pointColl[2]);
    int getScore();
};

#endif //MYOPENGLPROJECT_CUBE_H
