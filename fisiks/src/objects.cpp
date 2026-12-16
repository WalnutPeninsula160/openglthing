#include "objects.hpp"
#include "shaders.hpp"
#include <cstdint>
#include <cassert>

// data for ambient, diffuse, specular are expected to be of format GL_RGB and shiny is expected to be GL_RED
void initMaterial(MATERIAL *mat, void *ambient, void *diffuse, void *specular, void *shiny) {
	glGenTextures(4, mat);
	glBindTexture(GL_TEXTURE_2D, mat->ambient);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, );
}

GLuint newImageTextures(unsigned char *tex_data, GLsizei w, GLsizei h) {
	unsigned char magenta[4] = {255, 0, 255, 255};
	GLuint texture;
	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	if (tex_data)
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, tex_data);
	else {
		std::cerr << "Invalid texture data pointer. Using default magenta instead\n";
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, magenta);
	}
	glBindTexture(GL_TEXTURE_2D, 0);
	return texture;
}

template <typename T>
GLuint newColorTexture(std::vector<T> color, GLenum t) {
	GLuint texture;
	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, t, color);
	glBindTexture(GL_TEXTURE_2D, 0);
}

Object::Object(Program *shader, GLint _indices, GLsizei _instances, GLenum _mode) {
	if (!instances) {
		std::cerr << "Cannot initialize object with no instances\n";
		exit(-1);
	}
	models = std::vector<glm::mat4>(instances, glm::mat4(1.f));
	Normals = std::vector<glm::mat3>(instances, glm::mat3(1.f));
	indices = _indices;
	instances = _instances;
	mode = _mode;
}

Object::~Object() {}

void Object::initVertexData(Program *shader, GLsizeiptr siz, const void *data, GLenum usage) {
	shader->buffer_append_data(GL_ARRAY_BUFFER, siz, data, usage);
}

void Object::initElementData(Program *shader, GLsizeiptr siz, const void *data, GLenum usage, GLsizei elem_size) {
	count = siz / elem_size;
	indices_ptr = reinterpret_cast<void*>(shader->buffers[GL_ELEMENT_ARRAY_BUFFER].siz);
	shader->buffer_append_data(GL_ELEMENT_ARRAY_BUFFER, siz, data, usage);
}
