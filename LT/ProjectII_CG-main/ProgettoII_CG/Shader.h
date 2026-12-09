#pragma once
#include <string>
#include <unordered_map>
#include <glm/glm.hpp>

class Shader {
protected:
	unsigned int Id; // OpenGL Program ID

private:
	std::string filePath; // Per debug
	// Cache: Nome Uniform -> Location ID
	mutable std::unordered_map<std::string, int> uniformCache;

public:
	// Carica, compila e linka vertex & fragment shader
	Shader(const std::string& vertexPath, const std::string& fragmentPath);
	virtual ~Shader();

	void bind() const;   // glUseProgram(Id)
	void unbind() const; // glUseProgram(0)

	// --- Uniform Setters ---
	// Overload per i vari tipi di dati (int, float, vec3, mat4)
	void setUniform1i(const std::string& name, int value);
	void setUniform1f(const std::string& name, float value);
	void setUniform3f(const std::string& name, const glm::vec3& vector);
	void setUniform4f(const std::string& name, const glm::vec4& vector);
	void setUniformMat4f(const std::string& name, const glm::mat4& matrix);

protected:
	// Cerca la location nella cache, se manca chiama OpenGL e salva il risultato
	int getUniformLocation(const std::string& name) const;

private:
	// Funzioni helper interne per la lettura file e compilazione
	unsigned int compileShader(unsigned int type, const std::string& source);
	unsigned int createShader(const std::string& vertexShader, const std::string& fragmentShader);
	std::string parseShader(const std::string& filePath);
};