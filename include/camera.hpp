#pragma once 

// standard C++ includes
#include <array>
// glm includes
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"

struct Camera {
	glm::mat4 view;
	glm::vec3 position;
	glm::vec3 target;
	glm::vec3 vec_backward;
	glm::vec3 vec_right;
	glm::vec3 vec_up;
	float roll;
	float pitch;
	float yaw;
};

Camera new_camera(Camera *camera, std::array<float, 3> pos, std::array<float, 3> target);

void move_camera(Camera *camera, glm::vec3 direction);

void rotate_camera(Camera *camera, float delta_roll, float delta_pitch, float delta_yaw);

void rotate_camera_around_target(Camera *camera, glm::vec3 plane, float theta);
