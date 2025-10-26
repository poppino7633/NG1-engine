#include <NG1/state.hpp>
#include <glad/glad.h>
#include <iostream>

void State::bindVAO(std::shared_ptr<VAO> vao) {
  if (currentVAO == vao)
    return;
#ifdef DEBUG
  std::clog << "Bound VAO ID " << vao->getId() << std::endl;
#endif
  currentVAO = vao;
  glBindVertexArray(vao->getId());
}
void State::useShaderProgram(std::shared_ptr<ShaderProgram> program) {
  if (currentProgram == program)
    return;
#ifdef DEBUG
  std::clog << "Using Shader Program ID " << program->getId() << std::endl;
#endif
  currentProgram = program;
  glUseProgram(program->getId());
}

void State::bindCamera(std::shared_ptr<Camera> camera) {
  if (currentCamera == camera)
    return;
#ifdef DEBUG
  std::clog << "Bound Camera with UBO ID "
            << camera->getUBO()->getBuffer()->getId() << std::endl;
#endif
  currentCamera = camera;
  glBindBufferBase(GL_UNIFORM_BUFFER, 1,
                   camera->getUBO()->getBuffer()->getId());
}

void State::bindTexture(unsigned int unit,
                        std::shared_ptr<GenericTexture> texture) {
  if(textures[unit] == texture) return;
#ifdef DEBUG
  std::clog << "Bound Texture ID " << texture->getId() << " to unit " << unit
            << std::endl;
#endif
  textures[unit] = texture;
  glBindTextureUnit(unit, texture->getId());
}
