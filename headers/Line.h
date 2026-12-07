//
// Created by neutron on 12/7/26.
//

#ifndef MYOPENGLPROJECT_LINE_H
#define MYOPENGLPROJECT_LINE_H

#include "EBO.h"
#include "shaderClass.h"
#include "VAO.h"
#include "VBO.h"
#include "glad/glad.h"


class Line {
public:
    GLfloat vertices[24];
    // Indices for vertices order
    GLuint indices[6] = {
        0, 1, 2,
        1, 2, 3

    };

    shader LineShader;
    VAO LineVAO;
    VBO LineVBO;
    EBO LineEBO;

    Line(GLfloat centerPoint_[12], GLfloat color_[3]);
    void LineBind();
    void LineLink();
    void LineUnbind();
    void drawLine();
    void LineDelete();
    void LineInit();
    shader &getLineShader();

};


#endif //MYOPENGLPROJECT_LINE_H
