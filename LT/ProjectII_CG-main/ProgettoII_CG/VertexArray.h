#pragma once

class VertexBuffer;
class VertexBufferLayout;

/**
 * @class VertexArray
 * @brief Wrapper per OpenGL Vertex Array Object (VAO).
 * * Il VAO memorizza lo stato delle chiamate a glVertexAttribPointer.
 * In pratica, ricorda quale VertexBuffer usare e come interpretare i suoi dati (Layout).
 */
class VertexArray {
private:
	unsigned int rendererID;
public:
	VertexArray();
	~VertexArray();

	/**
	 * @brief Collega un VertexBuffer a questo VAO usando un Layout specifico.
	 * * Questa funzione esegue le chiamate glEnableVertexAttribArray e glVertexAttribPointer.
	 * @param vb Il buffer contenente i dati.
	 * @param layout La descrizione della struttura dei dati.
	 */
	void addBuffer(const VertexBuffer& vb, const VertexBufferLayout& layout);

	void bind() const;
	void unbind() const;
};