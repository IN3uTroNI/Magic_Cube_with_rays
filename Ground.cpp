//
// Created by neutron on 07.12.2026.
//

#include "Ground.h"

#include <glm/fwd.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/gtc/type_ptr.hpp>

Ground::Ground(GLfloat centerPoint_[2], GLfloat color_[3]) {
    GLfloat newvertices[] = {
        -100.0f, -0.5f,  100.0f, color_[0], color_[1], color_[2],
        -100.0f, -0.5f, -100.0f, color_[0], color_[1], color_[2],
         100.0f, -0.5f, -100.0f, color_[0], color_[1], color_[2],
         100.0f, -0.5f,  100.0f, color_[0], color_[1], color_[2],
    };
    for (int i = 0; i < 24; i++) vertices[i] = newvertices[i];
}

void Ground::GroundBind() {


    // Generates Shader object using shaders default.vert and default.frag
    shader shaderProgram("src/ground.vert", "src/ground.frag");
    GroundShader = shaderProgram;


    // Generates Vertex Array Object and binds it
    GroundVAO.Bind();

    // Generates Vertex Buffer Object and links it to vertices
    VBO VBO1(vertices, sizeof(vertices));
    GroundVBO = VBO1;
    // Generates Element Buffer Object and links it to indices
    EBO EBO1(indices, sizeof(indices));
    GroundEBO = EBO1;
}

void Ground::GroundLink() {
    // Links VBO attributes such as coordinates and colors to VAO
    GroundVAO.LinkAttrib(GroundVBO, 0, 3, GL_FLOAT, 6 * sizeof(float), (void*)0);
    GroundVAO.LinkAttrib(GroundVBO, 1, 3, GL_FLOAT, 6 * sizeof(float), (void*)(3 * sizeof(float)));
}

void Ground::GroundUnbind() {
    // Unbinds VAO, VBO, EBO
    GroundVAO.Unbind();
    GroundVBO.Unbind();
    GroundEBO.Unbind();
}



void Ground::drawGround(const glm::vec3& lightPos, const glm::mat4& cubeModel,
                        const glm::vec3& boxMin, const glm::vec3& boxMax)
{
    GroundShader.Activate();

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 invCube = glm::inverse(cubeModel);

    glUniformMatrix4fv(glGetUniformLocation(GroundShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix4fv(glGetUniformLocation(GroundShader.ID, "cubeInvModel"), 1, GL_FALSE, glm::value_ptr(invCube));
    glUniform3fv(glGetUniformLocation(GroundShader.ID, "lightPos"), 1, glm::value_ptr(lightPos));
    glUniform3f(glGetUniformLocation(GroundShader.ID, "lightColor"), 1.0f, 1.0f, 1.0f);
    glUniform3fv(glGetUniformLocation(GroundShader.ID, "boxMin"), 1, glm::value_ptr(boxMin));
    glUniform3fv(glGetUniformLocation(GroundShader.ID, "boxMax"), 1, glm::value_ptr(boxMax));

    GroundVAO.Bind();
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

void Ground::GroundDelete() {
    // Delete's the square 'Ground'
    GroundShader.Delete();
    GroundVAO.Delete();
    GroundVBO.Delete();
    GroundEBO.Delete();
}

void Ground::GroundInit() {
    // Bind the square's VAO, VBO, EBO
    GroundBind();
    // Link the square
    GroundLink();
    // Unbind the square's VAO, VBO, EBO
    GroundUnbind();
}

shader &Ground::getGroundShader() {
    return GroundShader;
}