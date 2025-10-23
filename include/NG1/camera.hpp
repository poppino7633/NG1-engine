#include <NG1/buffer.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/mat4x4.hpp>

class Camera {
public:
  struct Matrices {
    glm::mat4 view;
    glm::mat4 proj;
  } matrices;
  glm::mat4 getViewMatrix();
  void setViewMatrix(glm::mat4 viewMatrix);
  glm::mat4 getProjMatrix();
  void setProjMatrix(glm::mat4 proj);
  const SingleBuffer<Matrices>* getUBO(); 


private:
  void updateUBO();
  std::unique_ptr<SingleBuffer<Matrices>> ubo = std::make_unique<SingleBuffer<Matrices>>();
};

class CameraPerspective {
public:
  CameraPerspective(float FOV, float ratio, float nearPlane, float farPlane);
  glm::mat4 getViewMatrix();
  std::shared_ptr<Camera> getCamera();
  void setViewMatrix(glm::mat4 viewMatrix);
  void setFOV(float fov);
  void setRatio(float ratio);
  void setNearPlane(float nearPlane);
  void setFarPlane(float farPlane);

private:
  void updateProj();

  float fov;
  float ratio;
  float nearPlane;
  float farPlane;
  std::shared_ptr<Camera> camera = std::make_shared<Camera>();
};

class CameraOrthographic {
public:
  CameraOrthographic(glm::vec2 bottomLeft, glm::vec2 topRight, float nearPlane,
                     float farPlane);
  glm::mat4 getViewMatrix();
  void setViewMatrix(glm::mat4 viewMatrix);
  void setBottomLeft(glm::vec2 bottomLeft);
  void setTopRight(glm::vec2 topRight);
  void setNearPlane(float nearPlane);
  void setFarPlane(float farPlane);

private:
  void updateProj();

  glm::vec2 bottomLeft;
  glm::vec2 topRight;
  float nearPlane;
  float farPlane;
  Camera camera;
};
