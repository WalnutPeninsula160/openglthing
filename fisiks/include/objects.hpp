#ifndef _OBJECTS_H
#define _OBJECTS_H
// glfw and opengl include
#define GLFW_INCLUDE_NONE
#include <glad/glad.h>
#include <GLFW/glfw3.h>
// stbi include
#define STB_IMAGE_IMPLEMENTATION
//#include "stb_image.h"
// glm include
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
// standard library innclude
#include <iostream>
#include <vector>
// other include
#include "shaders.hpp"

struct TEX_PARAMI {
	GLenum pname;
	GLint param;
};

struct TEX_INIT {
	void *data = nullptr;
	bool pixage;
};

struct MATERIAL {
	GLuint ambient;
	GLuint diffuse;
	GLuint specular;
	GLuint shiny;
};

void initMaterial(MATERIAL *mat, TEX_INIT ambient, TEX_INIT diffuse, TEX_INIT specular, TEX_INIT shiny);

GLuint imageTexture(void *tex_data, GLsizei w, GLsizei h, GLint internalformat, GLenum format, GLenum type);
GLuint colorTexture(void *color, GLint internalformat, GLenum format, GLenum type);

class Program;

class Object {
	private:
	//
	public:
		std::vector<glm::mat4> models;
		std::vector<glm::mat3> Normals;
		MATERIAL *material;
		GLsizei count {};
		GLint first {};
		void *indices_ptr = nullptr;
		void *uniforms_callback = nullptr;
		size_t indices {}, instances {};
		GLenum mode, index_type;
		Object(Program *shader, GLint indices, GLsizei instances, GLenum );
		~Object();
		void initVertexData(Program *shader, GLsizeiptr siz, const void *data, GLenum usage);
		void initElementData(Program *shader, GLsizeiptr siz, const void *data, GLenum usage, GLsizei elem_size);
		inline void calculate_Normal_mat() {
			Normals.resize(models.size());
			for (size_t i {}; i < Normals.size(); i++)
				Normals.at(i) = glm::mat3(glm::transpose(glm::inverse(models.at(i))));
		}
};
#endif
