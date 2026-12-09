#include "Shader.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>

Shader::Shader(const std::string& vertexPath, const std::string& fragmentPath)
{
    // Legge il codice sorgente dai file
    std::string vertexSource = parseShader(vertexPath);
    std::string fragmentSource = parseShader(fragmentPath);

    // Crea e linka il programma
    Id = createShader(vertexSource, fragmentSource);
}

Shader::~Shader()
{
    glDeleteProgram(Id);
}

void Shader::bind() const
{
    glUseProgram(Id);
}

void Shader::unbind() const
{
    glUseProgram(0);
}

void Shader::setUniform1i(const std::string& name, int value)
{
    glUniform1i(getUniformLocation(name), value);
}

void Shader::setUniform1f(const std::string& name, float value)
{
    glUniform1f(getUniformLocation(name), value);
}

void Shader::setUniform3f(const std::string& name, const glm::vec3& vector)
{
    glUniform3f(getUniformLocation(name), vector.x, vector.y, vector.z);
}

void Shader::setUniform4f(const std::string& name, const glm::vec4& vector)
{
    glUniform4f(getUniformLocation(name), vector.x, vector.y, vector.z, vector.w);
}

void Shader::setUniformMat4f(const std::string& name, const glm::mat4& matrix)
{
    glUniformMatrix4fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(matrix));
}

int Shader::getUniformLocation(const std::string& name) const
{
    // Cerca nella cache
    if (uniformCache.find(name) != uniformCache.end())
        return uniformCache[name];

    // Se non c'è, chiedi a OpenGL
    int location = glGetUniformLocation(Id, name.c_str());

    // Warning opzionale: utile per debuggare typo nei nomi delle variabili
    if (location == -1)
        std::cout << "Warning: uniform '" << name << "' doesn't exist!" << std::endl;

    // Salva nella cache
    uniformCache[name] = location;
    return location;
}

std::string Shader::parseShader(const std::string& filePath)
{
    std::ifstream stream(filePath);
    if (!stream.is_open()) {
        std::cerr << "ERRORE::SHADER::FILE_NOT_SUCCESFULLY_READ: " << filePath << std::endl;
        return "";
    }

    std::stringstream ss;
    ss << stream.rdbuf();
    return ss.str();
}

unsigned int Shader::compileShader(unsigned int type, const std::string& source)
{
    unsigned int id = glCreateShader(type);
    const char* src = source.c_str();
    glShaderSource(id, 1, &src, nullptr);
    glCompileShader(id);

    // Gestione errori di compilazione
    int result;
    glGetShaderiv(id, GL_COMPILE_STATUS, &result);
    if (result == GL_FALSE)
    {
        int length;
        glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length);
        char* message = (char*)_malloca(length * sizeof(char));
        glGetShaderInfoLog(id, length, &length, message);

        std::string typeStr = (type == GL_VERTEX_SHADER ? "VERTEX" : "FRAGMENT");
        std::cout << "Failed to compile " << typeStr << " shader!" << std::endl;
        std::cout << message << std::endl;

        glDeleteShader(id);
        return 0;
    }

    return id;
}

unsigned int Shader::createShader(const std::string& vertexShader, const std::string& fragmentShader)
{
    unsigned int program = glCreateProgram();
    unsigned int vs = compileShader(GL_VERTEX_SHADER, vertexShader);
    unsigned int fs = compileShader(GL_FRAGMENT_SHADER, fragmentShader);

    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);
    glValidateProgram(program); // Opzionale, utile per debug

    // Controllo errori di Linking
    int success;
    char infoLog[512];
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(program, 512, NULL, infoLog);
        std::cout << "ERRORE::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }

    // Gli shader compilati intermedi possono essere eliminati dopo il linking
    glDeleteShader(vs);
    glDeleteShader(fs);

    return program;
}