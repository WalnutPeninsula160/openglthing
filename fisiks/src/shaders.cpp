#include "shaders.hpp"
#include <cassert>

#define UNIFORM_VIEWPOS_LOC glGetUniformLocation(shader_program, "viewPos")
#define UNIFORM_AMBIENT_LOC glGetUniformLocation(shader_program, "material.ambient")
#define UNIFORM_DIFFUSE_LOC glGetUniformLocation(shader_program, "material.diffuse")
#define UNIFORM_SPECULAR_ID glGetUniformLocation(shader_program, "material.specular")
#define UNIFORM_GLOSS_ID glGetUniformLocation(shader_program, "material.gloss")
#define UNIFORM_TEX_ID glGetUniformLocationb(shader_program, "TEX")

char *read_file(const char *path) { 
	FILE *file = std::fopen(path, "rb");
	char *result;
	long file_size;
	size_t bytes_read;
	if (!file) {
		std::cerr << "Could not open file: " << path << '\n';
		return NULL;
	}
	std::fseek(file, 0, SEEK_END);
	file_size = std::ftell(file);
	if (-1 == file_size) {
		std::cerr << "Could not get size of file: " << path << "t\n";
		std::fclose(file);
		return NULL;
	}
	result = new char[file_size + 1];
	std::rewind(file);
	bytes_read = std::fread(result, sizeof(char), file_size, file);
	std::fclose(file);
	if (file_size != bytes_read) {
		std::cerr << "Could not read file: " << path << "\n";
		return NULL;
	}
	result[file_size] = '\0';
	return result;
}

Program::Program(std::vector<GLenum> Buffers) {
	shader_program = glCreateProgram();
	glGenVertexArrays(1, &VAO);
	for (GLenum buffer : Buffers)
		buffers.insert({buffer, {0,0}});
}

void Program::config_framebuffer(GLsizei w, GLsizei h, glm::mat4 *projection) {
	width = w;
	height = h;
	// new projection matrix
	if (projection)
		*projection = glm::perspective(glm::radians(45.f), (float)w/(float)h, 0.1f, 100.f);
}

void Program::config_framebuffer_texture(GLenum target, GLint internal_format, GLenum format, GLenum type, GLenum attachment) {
	glBindFramebuffer(GL_FRAMEBUFFER, framebuffer.fbo);
	// create the framebuffers texture
	glGenTextures(1, &framebuffer.tex);
	glBindTexture(GL_TEXTURE_2D, framebuffer.tex);
	glTexImage2D(GL_TEXTURE_2D, 0, internal_format, width, height, 0, format, type, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glBindTexture(GL_TEXTURE_2D, 0);
	// attach framebuffer texture
	glFramebufferTexture2D(GL_FRAMEBUFFER, attachment, GL_TEXTURE_2D, framebuffer.tex, 0);
	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
		std::cerr << "Could not properly configure framebuffer texture\n";
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Program::config_framebuffer_renderbuffer(GLenum target, GLenum internal_format, GLenum attachment) {
	glBindFramebuffer(GL_FRAMEBUFFER, framebuffer.fbo);
	// create the framebuffer render buffer
	glGenRenderbuffers(1, &framebuffer.rbo);
	glBindRenderbuffer(GL_RENDERBUFFER, framebuffer.rbo);
	glRenderbufferStorage(GL_RENDERBUFFER, internal_format, width, height);
	glBindRenderbuffer(GL_RENDERBUFFER, 0);
	// attach the render buffer
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, attachment, GL_RENDERBUFFER, framebuffer.fbo);
}

Program::~Program() {}

void Program::compile_shader(const char *path, GLenum type) {
	GLint shader_object;
	char *source;
	int success {};
	char info[1024];
	source = read_file(path);
	if (!source) {
		std::cerr << "Could not read file: " << path << '\n';
		return;
	}
	shader_object = glCreateShader(type);
	glShaderSource(shader_object, 1, &source, NULL);
	glCompileShader(shader_object);
	glGetShaderiv(shader_object, GL_COMPILE_STATUS, &success);
	if (!success) {
		glGetShaderInfoLog(shader_object, 1024, NULL, info);
		std::cerr << "Could not copmile shader at " << path << "\nError: \n" << info << '\n';
	}
	glAttachShader(shader_program, shader_object);
	glLinkProgram(shader_program);
	glGetProgramiv(shader_program, GL_LINK_STATUS, &success);
	if (!success) {
		glGetProgramInfoLog(shader_program, 1024, NULL, info);
		std::cerr << "Could not link shader program\nError:\n" << info << '\n';
	}
	glDeleteShader(shader_object);
}

void Program::buffer_data(GLenum buffer_type, GLsizeiptr siz, const void *data, GLenum usage) {
	if (!buffers.contains(buffer_type)) {
		buffers.insert({buffer_type, {0,0}});
		glGenBuffers(1, &buffers[buffer_type].id);
	}
	glBindBuffer(buffer_type, buffers[buffer_type].id);
	glBufferData(buffer_type, siz, data, usage);
	glBindBuffer(buffer_type, 0);
	buffers[buffer_type].siz = siz;
}

void Program::buffer_append_data(GLenum buffer_type, GLsizeiptr siz, const void *data, GLenum usage) {
	GLuint new_buffer;
	if (!buffers.contains(buffer_type)) {
		buffers.insert({buffer_type, {0,0}});
		glGenBuffers(1, &buffers[buffer_type].id);
		glBindBuffer(buffer_type, buffers[buffer_type].id);
		glBufferData(buffer_type, siz, data, usage); 
		glBindBuffer(buffer_type, 0);
		buffers[buffer_type].siz = siz;
		return;
	}
	glGenBuffers(1, &new_buffer);
	glBindBuffer(buffer_type, new_buffer);
	glBufferData(buffer_type, buffers[buffer_type].id + siz, nullptr, usage);
	glBindBuffer(GL_COPY_READ_BUFFER, buffers[buffer_type].id);
	glBindBuffer(GL_COPY_WRITE_BUFFER, new_buffer);
	glCopyBufferSubData(GL_COPY_READ_BUFFER, GL_COPY_WRITE_BUFFER, 0, 0, buffers[buffer_type].siz);
	glBindBuffer(GL_COPY_READ_BUFFER, 0);
	glBindBuffer(GL_COPY_WRITE_BUFFER, 0);
	glBufferSubData(buffer_type, buffers[buffer_type].siz, siz, data);
	buffers[buffer_type].id = new_buffer;
	glBindBuffer(buffer_type, 0);
	buffers[buffer_type].siz += siz;
}

// vertex attribute locations are expected to be in numerical order (0, 1, 2, 3, ...)
void Program::configure_VA_attribs(std::vector<GLenum> types, std::vector<GLint> sizes, std::vector<GLboolean> normalized, std::vector<GLsizei> strides, std::vector<const void*> pointers) {
	assert(types.size() == sizes.size());
	assert(sizes.size() == normalized.size());
	assert(normalized.size() == strides.size());
	assert(strides.size() == pointers.size());
	vertex_size = 0;
	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, buffers[GL_ARRAY_BUFFER].id);
	for (size_t i {}; i < types.size(); i++) {
		vertex_size += sizes[i];
		glVertexAttribPointer(i, types[i], sizes[i], normalized[i], strides[i], pointers[i]);
		glEnableVertexAttribArray(i);
	}
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(VAO);
}

void Program::draw_object(Object *obj) {
	glBindVertexArray(VAO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffers[GL_ELEMENT_ARRAY_BUFFER].id);
	// use program and pass uniforms
	glUseProgram(shader_program);
	glUniform3fv(glGetUniformLocation(shader_program, "viewPos"), uniforms.at(0).data_ptr);
	glUniform3fv(glGetUniformLocation(shader_program, "material.ambient"), uniforms.at(1).data_ptr);
	glUniform3fv(glGetUniformLocation(shader_program, "material.diffuse"), uniforms.at(MAT_DIFFUSE_ID).data);
	// actually draw the object
	if (obj->instances > 1) {
		glDrawElementsInstanced(obj->mode, obj->indices, obj->index_type, obj->indices_ptr, obj->instances);
	} else {
		glDrawElements(obj->mode, obj->indices, obj->index_type, obj->indices_ptr);
	}
	glBindVertexArray(0);
}
