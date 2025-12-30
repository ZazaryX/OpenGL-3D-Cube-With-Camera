#pragma once
#include "includes.h"

class Shader {
    GLuint id;

    static GLuint compileShader(const char* source, GLenum type) {
        GLuint shader = glCreateShader(type);
        glShaderSource(shader, 1, &source, nullptr);
        glCompileShader(shader);

        GLint success;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            char infoLog[512];
            glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        }
        return shader;
    }

public:
    Shader(const char* vertexSource, const char* fragmentSource) {
        GLuint vertex = compileShader(vertexSource, GL_VERTEX_SHADER);
        GLuint fragment = compileShader(fragmentSource, GL_FRAGMENT_SHADER);

        id = glCreateProgram();
        glAttachShader(id, vertex);
        glAttachShader(id, fragment);
        glLinkProgram(id);

        GLint success;
        glGetProgramiv(id, GL_LINK_STATUS, &success);
        if (!success) {
            char infoLog[512];
            glGetProgramInfoLog(id, 512, nullptr, infoLog);
        }

        glDeleteShader(vertex);
        glDeleteShader(fragment);
    }

    ~Shader() {
        glDeleteProgram(id);
    }

    void use() const {
        glUseProgram(id);
    }

    void setmat4(const char* name, const glm::mat4& mat) const {
        GLint location = glGetUniformLocation(id, name);
        glUniformMatrix4fv(location, 1, GL_FALSE, &mat[0][0]);
    }

    GLuint getID() const {
        return id;
    }
};

class VAO {
	GLuint id;
public:
	VAO() { glGenVertexArrays(1, &id); }
	~VAO() { glDeleteVertexArrays(1, &id); }
	void bind() const { glBindVertexArray(id); }
};

class VBO {
	GLuint id;
public:
	VBO(const void* data, size_t size) {
		glGenBuffers(1, &id);
		glBindBuffer(GL_ARRAY_BUFFER, id);
		glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);
	}
	~VBO() { glDeleteBuffers(1, &id); }
	void bind() const { glBindBuffer(GL_ARRAY_BUFFER, id); }
};

class EBO {
	GLuint id;
public:
	EBO(const void* data, size_t size) {
		glGenBuffers(1, &id);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, id);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);
	}
	~EBO() { glDeleteBuffers(1, &id); }
	void bind() const { glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, id); }
};

