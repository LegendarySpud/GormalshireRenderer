#ifndef CAMERA_H
#define CAMERA_H

#include "glad/glad.h"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

enum Camera_Movement {
  FORWARD,
  BACKWARD,
  LEFT,
  RIGHT  
};

class Camera {
public:
  glm::vec3 pos;
  glm::vec3 front;
  glm::vec3 up;
  glm::vec3 right;
  glm::vec3 world_up;
  
  float yaw;
  float pitch;
  float fov;
  
  Camera(glm::vec3 a_pos = glm::vec3(0.0f, 0.0f, 0.0f), float a_yaw = -90.0f, float a_pitch = 0.0f, glm::vec3 a_up = glm::vec3(0.0f, 1.0f, 0.0f)) : front(glm::vec3(0.0f, 0.0f, -1.0f)), fov(45.0f)
  {
    pos = a_pos;
    world_up = a_up;
    yaw = a_yaw;
    pitch = a_pitch;
    updateVectors();
  }
               
  glm::mat4 GetViewMatrix()
  {
    return glm::lookAt(pos, pos + front, up);
  }
               
  void updateVectors()
    {
        front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        front.y = sin(glm::radians(pitch));
        front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
        front = glm::normalize(front);
        // also re-calculate the Right and Up vector
        right = glm::normalize(glm::cross(front, world_up));  // normalize the vectors, because their length gets closer to 0 the more you look up or down which results in slower movement.
        up    = glm::normalize(glm::cross(right, front));
    }
};
#endif
