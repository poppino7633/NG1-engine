#include <NG1/state.hpp>
#include <glad/glad.h>

void State::bindVAO(std::shared_ptr<VAO> vao) {
  if(currentVAO == vao) return;
  currentVAO = vao;
  glBindVertexArray(vao->getId());
}
void State::useShaderProgram(std::shared_ptr<ShaderProgram> program) {
  if(currentProgram == program) return;
  currentProgram = program;
  glUseProgram(program->getId());
}
