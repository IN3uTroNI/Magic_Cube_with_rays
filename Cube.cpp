//
// Created by neutron on 14.11.2026.
//

#include "headers/Cube.h"
#include "headers/Colors.h"
#include <memory>

#include <iostream>
#include <ostream>
#include <glm/fwd.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


Cube::Cube(GLfloat centerPoint_[2], GLfloat height_, GLfloat width_, GLfloat color_[3]) {
    GLfloat newVert[48] = {
        centerPoint_[0] - (width_/2), centerPoint_[1] - (height_/2),  (width_/2),    colors::red[0], colors::red[1], colors::red[2],            // Front lower left
        centerPoint_[0] + (width_/2), centerPoint_[1] - (height_/2),  (width_/2),    colors::red[0], colors::red[1], colors::red[2],            // Front lower right
        centerPoint_[0] + (width_/2), centerPoint_[1] + (height_/2),  (width_/2),    colors::green[0], colors::green[1], colors::green[2],      // Front upper right
        centerPoint_[0] - (width_/2), centerPoint_[1] + (height_/2),  (width_/2),    colors::green[0], colors::green[1], colors::green[2],      // Front upper left
        centerPoint_[0] - (width_/2), centerPoint_[1] - (height_/2), -(width_/2),    colors::yellow[0], colors::yellow[1], colors::yellow[2],   // Back lower left
        centerPoint_[0] + (width_/2), centerPoint_[1] - (height_/2), -(width_/2),    colors::yellow[0], colors::yellow[1], colors::yellow[2],   // Back lower right
        centerPoint_[0] + (width_/2), centerPoint_[1] + (height_/2), -(width_/2),    colors::blue[0], colors::blue[1], colors::blue[2],                          // Back upper right
        centerPoint_[0] - (width_/2), centerPoint_[1] + (height_/2), -(width_/2),    colors::blue[0], colors::blue[1], colors::blue[2]                           // Back upper left
    };

    for (int i = 0; i < 48; i++) {
        vertices[i] = newVert[i];
    }

    boxMin = glm::vec3(centerPoint_[0] - width_/2, centerPoint_[1] - height_/2, -width_/2);
    boxMax = glm::vec3(centerPoint_[0] + width_/2, centerPoint_[1] + height_/2,  width_/2);



}

void Cube::cubeBind() {


    // Generates Shader object using shaders default.vert and default.frag
    shader shaderProgram("src/default.vert", "src/default.frag");
    cubeShader = shaderProgram;

    // Generates Vertex Array Object and binds it
    cubeVAO.Bind();

    // Generates Vertex Buffer Object and links it to vertices
    VBO VBO1(vertices, sizeof(vertices));
    cubeVBO = VBO1;
    // Generates Element Buffer Object and links it to indices
    EBO EBO1(indices, sizeof(indices));
    cubeEBO = EBO1;
}

void Cube::cubeLink() {
    // Links VBO attributes such as coordinates and colors to VAO
    cubeVAO.LinkAttrib(cubeVBO, 0, 3, GL_FLOAT, 6 * sizeof(float), (void*)0);
    cubeVAO.LinkAttrib(cubeVBO, 1, 3, GL_FLOAT, 6 * sizeof(float), (void*)(3 * sizeof(float)));
}

void Cube::cubeUnbind() {
    // Unbinds VAO, VBO, EBO
    cubeVAO.Unbind();
    cubeVBO.Unbind();
    cubeEBO.Unbind();
}

void Cube::drawCube(float speed, const unsigned int width, const unsigned int height, glm::vec3 rotaiton) {


    // Tell OpenGL which Shader Program we want to use
    cubeShader.Activate();

    // Initializes matrices so they are not the null matrix
    glm::mat4 model = glm::mat4(1.0f);

    // Assigns different transformations to each matrix
    model = glm::rotate(model, (float)glfwGetTime() * speed, rotaiton);

    modelMatrix = model;

    // Outputs the matrices into the Vertex Shader
    int modelLoc = glGetUniformLocation(cubeShader.ID, "model");
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));



    // Bind the VAO so OpenGL knows to use it
    cubeVAO.Bind();
    // Draw primitives, number of indices, datatype of indices, index of indices
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
}

void Cube::cubeDelete() {
    // Delete's the square 'Cube'
    cubeShader.Delete();
    cubeVAO.Delete();
    cubeVBO.Delete();
    cubeEBO.Delete();
}

void Cube::cubeInit() {
    // Bind the square's VAO, VBO, EBO
    cubeBind();
    // Link the square
    cubeLink();
    // Unbind the square's VAO, VBO, EBO
    cubeUnbind();
}

/*
void Cube::Input(GLFWwindow* window) {
    float speed = 0.02f;
    std::cout << "Colldown: " << cooldown << " score: " << *score << std::endl;
    if (cooldown != 0) {
        cooldown--;
    }
    if ((glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) && (vertices[0] <= 0.6f)) { // right
        for (int i = 0; i < sizeof(vertices)/sizeof(vertices[0]); i+=6) {
            vertices[i] += speed;
        }
    }
    if ((glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) && (vertices[12] >= -0.6f)) { // left
        for (int i = 0; i < sizeof(vertices)/sizeof(vertices[0]); i+=6) {
            vertices[i] -= speed;
        }
    }
    if ((glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) && (cooldown == 0)) {
        bullets.push_back(*new Bullet(vertices[0], vertices[1] + 0.0111f, spawner, *score));
        bullets[bullets.size() - 1].bulletInit();
        cooldown = 50;
    }

    std::vector<GLfloat> pos;
    for (int i = 0; i < bullets.size(); i++) {
        bullets[i].bulletMove();
        bullets[i].bulletDraw();
        if (bullets[i].getCollision()) {
            bullets[i].bulletDelete();
            pos = {bullets[i].getPosition()[0], bullets[i].getPosition()[1]};
            bullets.erase(bullets.begin() + i);
            particles.push_back(*new Particles(pos));
            particles[particles.size() - 1].partInit();
        }
    }
    for (int i = 0; i < particles.size(); i++) {
        if (particles[i].partGetDuration() == 0) {
            particles[i].partDelete();
            particles.erase(particles.begin() + i);
        } else {
            particles[i].partMove();
            particles[i].partDraw();
        }
    }


    cubeUpdate();
}
*/

void Cube::cubeUpdate() {
    cubeVBO.Bind();
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    cubeVBO.Unbind();
}

bool Cube::getCollision(GLfloat pointColl[2]) {
    return pointColl[0] >= vertices[6]  &&   // left
           pointColl[0] <= vertices[12] &&   // right
           pointColl[1] >= vertices[7]  &&   // bottom
           pointColl[1] <= vertices[1];      // top
}


shader &Cube::getCubeShader() {
    return cubeShader;
}



int Cube::getScore() {
    return 0;
}
