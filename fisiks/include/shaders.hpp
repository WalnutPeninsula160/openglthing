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

struct buffer_t {
	GLsizei siz {};
	GLuint id {};
};

struct framebuffer_t {
	GLuint fbo {};
	GLuint tex {};
	GLuint rbo {};
};

class Program {
	private:
	public:
		std::unordered_map<GLenum, buffer_t> buffers;
		framebuffer_t framebuffer;
		size_t vertex_size;
		GLuint shader_program, VAO;
		GLsizei width, height;
		void *uniform_callback = nullptr;
		std::vector<glm::mat4> model;
		std::vector<glm::mat3> Normalize;
		std::vector<GLint> uniform_locs;
		glm::mat4 projection, view;
		Program(std::vector<GLenum> buffers);
		~Program();
		void compile_shader(const char *source, GLenum type);
		void buffer_data(GLenum buffer_type, GLsizeiptr siz, const void *data, GLenum usage);
		void buffer_append_data(GLenum buffer_type, GLsizeiptr siz, const void *data, GLenum usage);
		void config_VA_attribs(std::vector<GLenum> types, std::vector<GLint> sizes, std::vector<GLboolean> normalized, std::vector<GLsizei> strides, std::vector<const void*> pointers);
		void config_uniforms(std::vector<GLint> locs, std::vector<void*> ptrs);
		void config_framebuffer(GLsizei w, GLsizei h, glm::mat4 *projection);
		void config_framebuffer_texture(GLenum target, GLint internal_format, GLenum format, GLenum type, GLenum attachment);
		void config_framebuffer_renderbuffer(GLenum target, GLenum internal_format, GLenum attachment);
		void draw_object(Object *obj);
		void draw_sequential_objects(Object *objs[]);
		void draw_objects(Object *objs[]);
};
#endif
