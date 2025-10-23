#include <NG1/state.hpp>
#include <glad/glad.h>
#include <iostream>

void State::bindVAO(std::shared_ptr<VAO> vao) {
  if (currentVAO == vao)
    return;
  currentVAO = vao;
  glBindVertexArray(vao->getId());
}
void State::useShaderProgram(std::shared_ptr<ShaderProgram> program) {
  if (currentProgram == program)
    return;
  currentProgram = program;
  glUseProgram(program->getId());
}
  
void State::bindCamera(std::shared_ptr<Camera> camera) {
  if(currentCamera == camera) return;
  currentCamera = camera;
  glBindBufferBase(GL_UNIFORM_BUFFER, 1, camera->getUBO()->getBuffer()->getId());
}
