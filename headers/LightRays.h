#ifndef MYOPENGLPROJECT_LIGHTRAYS_H
#define MYOPENGLPROJECT_LIGHTRAYS_H

#include <glad/glad.h>
#include <glm/glm.hpp>
#include "shaderClass.h"
#include "Camera.h"

class LightRays {
public:
    shader rayShader;
    GLuint vao = 0, vbo = 0;

    void init();
    // cubeVerts = Cube::vertices (6 floats per vertex, 8 vertices)
    void draw(Camera& camera, const glm::vec3& lightPos, const glm::mat4& cubeModel,
              const GLfloat* cubeVerts, float groundY);
    void lightDelete();
};

#endif