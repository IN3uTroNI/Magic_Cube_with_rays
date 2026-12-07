//
// Created by neutron on 12/7/26.
//

#include "headers/Line.h"

#include <GLFW/glfw3.h>
#include <glm/vec3.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

Line::Line(GLfloat centerPoint_[12], GLfloat color_[3]) {
    GLfloat newVert[] = {
        centerPoint_[0], centerPoint_[1], centerPoint_[2], color_[0], color_[1], color_[2],
        centerPoint_[3], centerPoint_[4], centerPoint_[5], color_[0], color_[1], color_[2],
        centerPoint_[6], centerPoint_[7], centerPoint_[8], color_[0], color_[1], color_[2],
        centerPoint_[9], centerPoint_[10], centerPoint_[11], color_[0], color_[1], color_[2],
    };

    for (int i = 0; i < 24; i++)
        vertices[i] = newVert[i];
}


void Line::LineBind() {

    // Generates Shader object using shaders default.vert and default.frag
    shader shaderProgram("src/default.vert", "src/default.frag");
    LineShader = shaderProgram;

    // Generates Vertex Array Object and binds it
    LineVAO.Bind();

    // Generates Vertex Buffer Object and links it to vertices
    VBO VBO1(vertices, sizeof(vertices));
    LineVBO = VBO1;
    // Generates Element Buffer Object and links it to indices
    EBO EBO1(indices, sizeof(indices));
    LineEBO = EBO1;
}

void Line::LineLink() {
    // Links VBO attributes such as coordinates and colors to VAO
    LineVAO.LinkAttrib(LineVBO, 0, 3, GL_FLOAT, 6 * sizeof(float), (void*)0);
    LineVAO.LinkAttrib(LineVBO, 1, 3, GL_FLOAT, 6 * sizeof(float), (void*)(3 * sizeof(float)));
}

void Line::LineUnbind() {
    // Unbinds VAO, VBO, EBO
    LineVAO.Unbind();
    LineVBO.Unbind();
    LineEBO.Unbind();
}


void Line::drawLine() {


    // Tell OpenGL which Shader Program we want to use
    LineShader.Activate();

    // Initializes matrices so they are not the null matrix
    glm::mat4 model = glm::mat4(1.0f);

    // Assigns different transformations to each matrix
    model = glm::rotate(model, (float)glfwGetTime() * 0, glm::vec3(1.0f, 1.0f, 1.0f));

    // Outputs the matrices into the Vertex Shader
    int modelLoc = glGetUniformLocation(LineShader.ID, "model");
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));


    // Bind the VAO so OpenGL knows to use it
    LineVAO.Bind();
    // Draw primitives, number of indices, datatype of indices, index of indices
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

void Line::LineDelete() {
    // Delete's the square 'Line'
    LineShader.Delete();
    LineVAO.Delete();
    LineVBO.Delete();
    LineEBO.Delete();
}

void Line::LineInit() {
    // Bind the square's VAO, VBO, EBO
    LineBind();
    // Link the square
    LineLink();
    // Unbind the square's VAO, VBO, EBO
    LineUnbind();
}


shader &Line::getLineShader() {
    return LineShader;
}
