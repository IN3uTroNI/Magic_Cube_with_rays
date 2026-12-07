#ifndef SHADER_CLASS_H
#define SHADER_CLASS_H

#include <glad/glad.h>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <cerrno>

std::string get_file_contents(const char* filename);

class shader {
    public:
        GLuint ID;


        // Default constructor with zero info
        shader() : ID(0) {}


        shader(const char* vertextFile, const char* fragmentFile);

        void Activate();
        void Delete();
};


#endif