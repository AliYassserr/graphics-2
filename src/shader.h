#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

class Shader {
public:
    unsigned int ID;

    Shader(const char* vertexPath, const char* fragmentPath) {
        std::string vCode = readFile(vertexPath);
        std::string fCode = readFile(fragmentPath);
        unsigned int vs = compile(GL_VERTEX_SHADER, vCode.c_str(), "VERTEX");
        unsigned int fs = compile(GL_FRAGMENT_SHADER, fCode.c_str(), "FRAGMENT");
        ID = glCreateProgram();
        glAttachShader(ID, vs);
        glAttachShader(ID, fs);
        glLinkProgram(ID);
        int ok;
        char log[1024];
        glGetProgramiv(ID, GL_LINK_STATUS, &ok);
        if (!ok) {
            glGetProgramInfoLog(ID, 1024, nullptr, log);
            std::cout << "LINK ERROR\n" << log << std::endl;
        }
        glDeleteShader(vs);
        glDeleteShader(fs);
    }

    void use() const { glUseProgram(ID); }

    void setInt(const std::string& n, int v) const {
        glUniform1i(glGetUniformLocation(ID, n.c_str()), v);
    }
    void setFloat(const std::string& n, float v) const {
        glUniform1f(glGetUniformLocation(ID, n.c_str()), v);
    }
    void setVec3(const std::string& n, const glm::vec3& v) const {
        glUniform3fv(glGetUniformLocation(ID, n.c_str()), 1, &v[0]);
    }
    void setMat4(const std::string& n, const glm::mat4& m) const {
        glUniformMatrix4fv(glGetUniformLocation(ID, n.c_str()), 1, GL_FALSE, &m[0][0]);
    }

private:
    static std::string readFile(const char* path) {
        std::ifstream f(path);
        if (!f.is_open()) {
            std::cout << "CANNOT OPEN " << path << std::endl;
            return "";
        }
        std::stringstream ss;
        ss << f.rdbuf();
        return ss.str();
    }

    static unsigned int compile(GLenum type, const char* src, const char* label) {
        unsigned int id = glCreateShader(type);
        glShaderSource(id, 1, &src, nullptr);
        glCompileShader(id);
        int ok;
        char log[1024];
        glGetShaderiv(id, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            glGetShaderInfoLog(id, 1024, nullptr, log);
            std::cout << label << " COMPILE ERROR\n" << log << std::endl;
        }
        return id;
    }
};