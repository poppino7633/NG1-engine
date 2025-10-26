#pragma once
#include <NG1/camera.hpp>
#include <NG1/shader.hpp>
#include <NG1/texture.hpp>
#include <NG1/vao.hpp>
#include <map>
#include <memory>

class State {
public:
  void bindVAO(std::shared_ptr<VAO> vao);
  void useShaderProgram(std::shared_ptr<ShaderProgram> program);
  void bindCamera(std::shared_ptr<Camera> camera);
  void bindTexture(unsigned int unit, std::shared_ptr<GenericTexture> texture);

private:
  std::map<unsigned int, std::shared_ptr<GenericTexture>> textures;
  std::shared_ptr<ShaderProgram> currentProgram;
  std::shared_ptr<VAO> currentVAO;
  std::shared_ptr<Camera> currentCamera;
};
