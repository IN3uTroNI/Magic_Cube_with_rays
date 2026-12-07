//
// Created by neutron on 07.12.2026.
//

#ifndef MYOPENGLPROJECT_GROUND_H
#define MYOPENGLPROJECT_GROUND_H
#include "glad/glad.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/vec3.hpp>
#include <glm/glm.hpp>

#include "EBO.h"
#include "shaderClass.h"
#include "VAO.h"



class Ground {
    public:
        // The points
        GLfloat vertices[24];
        // Indices for vertices order
        GLuint indices[6] = {
            0, 1, 2,
            2, 3, 0
        };

        shader GroundShader;
        VAO GroundVAO;
        VBO GroundVBO;
        EBO GroundEBO;

        Ground(GLfloat centerPoint_[2], GLfloat color_[3]);
        void GroundBind();
        void GroundLink();
        void GroundUnbind();
        void drawGround(const glm::vec3& lightPos, const glm::mat4& cubeModel, const glm::vec3& boxMin, const glm::vec3& boxMax);
        void GroundDelete();
        void GroundInit();
        shader &getGroundShader();
};


#endif //MYOPENGLPROJECT_GROUND_H
