#ifndef SHADER_H
#define SHADER_H

#include <gl/glew.h>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>

class Shader {
public:
    GLuint ProgramID;

    // Конструктор: загрузка и сборка программы 
    Shader(const char* vertexPath, const char* fragmentPath) {
        std::string vCode = readFile(vertexPath);
        std::string fCode = readFile(fragmentPath);

        const char* vShaderSource = vCode.c_str();
        const char* fShaderSource = fCode.c_str();

        // Компиляция [cite: 117]
        GLuint vertex = compile(vShaderSource, GL_VERTEX_SHADER, "VERTEX");
        GLuint fragment = compile(fShaderSource, GL_FRAGMENT_SHADER, "FRAGMENT");

        // Линковка [cite: 135]
        ProgramID = glCreateProgram();
        glAttachShader(ProgramID, vertex);
        glAttachShader(ProgramID, fragment);
        glLinkProgram(ProgramID);
        validate(ProgramID, "PROGRAM");

        glDeleteShader(vertex);
        glDeleteShader(fragment);
    }

    void activate() { glUseProgram(ProgramID); }

    // Пересылка uniform в одну строку 
    void setRGBA(const std::string& name, float r, float g, float b, float a) {
        glUniform4f(glGetUniformLocation(ProgramID, name.c_str()), r, g, b, a);
    }

private:
    // Чтение файла 
    std::string readFile(const char* path) {
        std::ifstream file(path);
        std::stringstream ss;
        ss << file.rdbuf();
        return ss.str();
    }

    // Внутренний метод для компиляции и проверки ошибок [cite: 194, 195]
    GLuint compile(const char* source, GLenum type, std::string name) {
        GLuint shader = glCreateShader(type);
        glShaderSource(shader, 1, &source, NULL);
        glCompileShader(shader);
        validate(shader, name);
        return shader;
    }

    // Проверка статуса (как в методичке) [cite: 196, 197, 198]
    void validate(GLuint element, std::string type) {
        GLint success;
        GLchar infoLog[1024];

        if (type != "PROGRAM") {
            glGetShaderiv(element, GL_COMPILE_STATUS, &success);
            if (!success) {
                glGetShaderInfoLog(element, 1024, NULL, infoLog);
                std::cout << "ОШИБКА_КОМПИЛЯЦИИ_" << type << ":\n" << infoLog << std::endl;
            }
        }
        else {
            glGetProgramiv(element, GL_LINK_STATUS, &success);
            if (!success) {
                glGetProgramInfoLog(element, 1024, NULL, infoLog);
                std::cout << "ОШИБКА_ЛИНКОВКИ_ПРОГРАММЫ:\n" << infoLog << std::endl;
            }
        }
    }
};
#endif