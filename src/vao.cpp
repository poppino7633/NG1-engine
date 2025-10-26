#include <NG1/vao.hpp>
#include <glad/glad.h>
#include <iostream>

void _setupVAOInstancedMat4(unsigned int id, unsigned int attrib,
                            unsigned int binding, unsigned int divisor = 1) {

  for (int i = 0; i < 4; i++) {
    glEnableVertexArrayAttrib(id, attrib + i);
    glVertexArrayAttribFormat(id, attrib + i, 4, GL_FLOAT, GL_FALSE,
                              i * sizeof(glm::vec4));
    glVertexArrayAttribBinding(id, attrib + i, binding);
  }

  glVertexArrayBindingDivisor(id, binding, divisor);
}

VAO::VAO() {
  glCreateVertexArrays(1, &id);
#ifdef DEBUG
  std::clog << "Created VAO ID " << id << std::endl;
#endif
}
VAO::~VAO() {
#ifdef DEBUG
  std::clog << "Destroyed VAO ID " << id << std::endl;
#endif
  glDeleteVertexArrays(1, &id);
}

unsigned int VAO::getId() { return id; }

VAO3D::VAO3D() : vao(std::make_shared<VAO>()) {

  unsigned int id = vao->getId();

  glEnableVertexArrayAttrib(id, 0);
  glEnableVertexArrayAttrib(id, 1);
  glEnableVertexArrayAttrib(id, 2);

  glVertexArrayAttribFormat(id, 0, 3, GL_FLOAT, GL_FALSE,
                            offsetof(Vertex3D, position));
  glVertexArrayAttribFormat(id, 1, 3, GL_FLOAT, GL_FALSE,
                            offsetof(Vertex3D, normal));
  glVertexArrayAttribFormat(id, 2, 2, GL_FLOAT, GL_FALSE,
                            offsetof(Vertex3D, uv));

  glVertexArrayAttribBinding(id, 0, 0);
  glVertexArrayAttribBinding(id, 1, 0);
  glVertexArrayAttribBinding(id, 2, 0);
}

void VAO3D::bindVBO(VBO3D &vbo) {
  if (vbo.getBuffer()->getId() == currentVBO)
    return;
  currentVBO = vbo.getBuffer()->getId();
  glVertexArrayVertexBuffer(vao->getId(), 0, vbo.getBuffer()->getId(), 0,
                            sizeof(Vertex3D));
}

void VAO3D::bindEBO(EBO &ebo) {
  if (ebo.getBuffer()->getId() == currentEBO)
    return;
  currentEBO = ebo.getBuffer()->getId();
  glVertexArrayElementBuffer(vao->getId(), ebo.getBuffer()->getId());
}

std::shared_ptr<VAO> VAO3D::getVAO() { return vao; }

VAO3DInstanced::VAO3DInstanced() : vao(VAO3D()) {
  unsigned int id = vao.getVAO()->getId();

  _setupVAOInstancedMat4(id, 3, 1);

  glEnableVertexArrayAttrib(id, 7);
  glVertexArrayAttribFormat(id, 7, 2, GL_FLOAT, GL_FALSE,
                            offsetof(InstanceInfo, uvScale));
  glVertexArrayAttribBinding(id, 7, 1);

  glEnableVertexArrayAttrib(id, 8);
  glVertexArrayAttribIFormat(id, 8, 1, GL_UNSIGNED_INT,
                             offsetof(InstanceInfo, textureIndex));
  glVertexArrayAttribBinding(id, 8, 1);
}
void VAO3DInstanced::bindVBO(VBO3D &vbo) { vao.bindVBO(vbo); }
void VAO3DInstanced::bindEBO(EBO &ebo) { vao.bindEBO(ebo); }
void VAO3DInstanced::bindInstanceBuffer(InstanceBuffer &buffer) {
  if (currentInstanced == buffer.getBuffer()->getId())
    return;
  currentInstanced = buffer.getBuffer()->getId();
  glVertexArrayVertexBuffer(vao.getVAO()->getId(), 1,
                            buffer.getBuffer()->getId(), 0, sizeof(InstanceInfo));
}

std::shared_ptr<VAO> VAO3DInstanced::getVAO() { return vao.getVAO(); }
