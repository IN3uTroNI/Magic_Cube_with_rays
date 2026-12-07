//
// Created by neutron on 07.12.2026.
//

#include "LightRays.h"
#include <glm/gtc/type_ptr.hpp>

void LightRays::init() {
    rayShader = shader("src/default.vert", "src/default.frag");

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    // 8 lines * 2 points * 6 floats
    glBufferData(GL_ARRAY_BUFFER, 16 * 6 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void LightRays::draw(Camera& camera, const glm::vec3& lightPos, const glm::mat4& cubeModel,
                     const GLfloat* cubeVerts, float groundY) {
    GLfloat data[16 * 6];
    int count = 0;   // number of points written

    for (int i = 0; i < 8; i++) {
        glm::vec3 local(cubeVerts[i * 6], cubeVerts[i * 6 + 1], cubeVerts[i * 6 + 2]);
        glm::vec3 corner = glm::vec3(cubeModel * glm::vec4(local, 1.0f));

        glm::vec3 dir = corner - lightPos;
        if (dir.y >= -1e-4f) continue;            // ray never goes down, or does it

        float t = (groundY - lightPos.y) / dir.y; // where the ray meets the ground plane hopefuly
        glm::vec3 hit = lightPos + dir * t;

        const glm::vec3 col(1.0f, 0.9f, 0.2f);    // yellow
        GLfloat* p = &data[count * 6];
        p[0] = lightPos.x; p[1] = lightPos.y; p[2] = lightPos.z; p[3] = col.x; p[4] = col.y; p[5] = col.z;
        p[6] = hit.x;      p[7] = hit.y;      p[8] = hit.z;      p[9] = col.x; p[10] = col.y; p[11] = col.z;
        count += 2;
    }
    if (count == 0) return;

    rayShader.Activate();
    camera.Matrix(45.0f, 0.1f, 500.0f, rayShader, "camMatrix");
    glm::mat4 model(1.0f);
    glUniformMatrix4fv(glGetUniformLocation(rayShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, count * 6 * sizeof(float), data);
    glDrawArrays(GL_LINES, 0, count);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void LightRays::lightDelete() {
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    rayShader.Delete();
}