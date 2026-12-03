#ifndef _SHADERS_H
#define _SHADERS_H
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
// standard library include
#include <iostream>
#include <vector>
#include <unordered_map>
// other includes
#include "objects.hpp"


class Object;

typedef struct {
	GLsizei siz;
	GLuint id;
} buffer_t;

typedef struct {
	GLuint id;
	void *data_ptr;
	void *func_ptr;
} uniform_t;

class Program {
	private:
	public:
		std::unordered_map<GLenum, buffer_t> buffers;
		size_t vertex_size;
		GLuint shader_program, VAO, framebuffer {};
		GLsizei width, height;
		std::vector<uniform_t> uniform_ids;
		std::vector<glm::mat4> model;
		std::vector<glm::mat3> Normalize;
		glm::mat4 projection, view;
		Program(std::vector<GLenum> buffers);
		Program(std::vector<Glenum> buffers, bool framebuffer);
		~Program();
		void compile_shader(const char *source, GLenum type);
		void buffer_data(GLenum buffer_type, GLsizeiptr siz, const void *data, GLenum usage);
		void buffer_append_data(GLenum buffer_type, GLsizeiptr siz, const void *data, GLenum usage);
		void configure_VA_attribs(std::vector<GLuint> locations, std::vector<GLenum> types, std::vector<GLint> sizes, std::vector<GLboolean> normalized, std::vector<GLsizei> strides, std::vector<const void*> pointers, std::vector<size_t> num_attribs);
		void framebuffer(GLsizei w, GLsizei h, glm::mat4 *projection);
		void framebuffer_texture(GLenum target, GLint internal_format, GLenum format, GLenum type, GLenum attachment);
		void framebuffer_renderbuffer(GLenum target, GLenum internal_format, GLenum attachment);
		void draw_object(Object *obj);
		void draw_sequential_objects(Object *objs[]);
		void draw_objects(Object *objs[]);
};
#endif
