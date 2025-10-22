#pragma once
#include <map>
#include <NG1/vao.hpp>
#include <NG1/shader.hpp>
#include <memory>

class State {
public:
  void bindVAO(std::shared_ptr<VAO> vao);
  void useShaderProgram(std::shared_ptr<ShaderProgram> program);

private:
  std::shared_ptr<ShaderProgram> currentProgram;
  std::shared_ptr<VAO> currentVAO;
};
