#include <NG1/vao.hpp>
#include <glad/glad.h>
#include <iostream>

template <typename T>
void setupVAOAttrib(unsigned int id, unsigned int attrib, unsigned int binding,
                    size_t offset);

template <>
void setupVAOAttrib<glm::mat4>(unsigned int id, unsigned int attrib,
                               unsigned int binding, size_t offset) {

  for (int i = 0; i < 4; i++) {
    glEnableVertexArrayAttrib(id, attrib + i);
    glVertexArrayAttribFormat(id, attrib + i, 4, GL_FLOAT, GL_FALSE,
                              offset + i * sizeof(glm::vec4));
    glVertexArrayAttribBinding(id, attrib + i, binding);
  }
}

template <>
void setupVAOAttrib<unsigned int>(unsigned int id, unsigned int attrib,
                                  unsigned int binding, size_t offset) {
  glEnableVertexArrayAttrib(id, attrib);
  glVertexArrayAttribIFormat(id, attrib, 1, GL_UNSIGNED_INT, offset);
  glVertexArrayAttribBinding(id, attrib, binding);
}

template <>
void setupVAOAttrib<glm::vec2>(unsigned int id, unsigned int attrib,
                               unsigned int binding, size_t offset) {
  glEnableVertexArrayAttrib(id, attrib);
  glVertexArrayAttribFormat(id, attrib, 2, GL_FLOAT, GL_FALSE, offset);
  glVertexArrayAttribBinding(id, attrib, binding);
}
template <>
void setupVAOAttrib<glm::vec3>(unsigned int id, unsigned int attrib,
                               unsigned int binding, size_t offset) {
  glEnableVertexArrayAttrib(id, attrib);
  glVertexArrayAttribFormat(id, attrib, 3, GL_FLOAT, GL_FALSE, offset);
  glVertexArrayAttribBinding(id, attrib, binding);
}
template <>
void setupVAOAttrib<glm::vec4>(unsigned int id, unsigned int attrib,
                               unsigned int binding, size_t offset) {
  glEnableVertexArrayAttrib(id, attrib);
  glVertexArrayAttribFormat(id, attrib, 4, GL_FLOAT, GL_FALSE, offset);
  glVertexArrayAttribBinding(id, attrib, binding);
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

  setupVAOAttrib<glm::vec3>(id, 0, 0, offsetof(Vertex3D, position));
  setupVAOAttrib<glm::vec3>(id, 1, 0, offsetof(Vertex3D, normal));
  setupVAOAttrib<glm::vec2>(id, 2, 0, offsetof(Vertex3D, uv));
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

  glVertexArrayBindingDivisor(id, 1, 1);
  setupVAOAttrib<glm::mat4>(id, 3, 1, offsetof(InstanceInfo, model));

  setupVAOAttrib<glm::vec2>(id, 7, 1, offsetof(InstanceInfo, uvScales.albedo));

  setupVAOAttrib<unsigned int>(id, 8, 1, offsetof(InstanceInfo, textureIndex));
}
void VAO3DInstanced::bindVBO(VBO3D &vbo) { vao.bindVBO(vbo); }
void VAO3DInstanced::bindEBO(EBO &ebo) { vao.bindEBO(ebo); }
void VAO3DInstanced::bindInstanceBuffer(InstanceBuffer &buffer) {
  if (currentInstanced == buffer.getBuffer()->getId())
    return;
  currentInstanced = buffer.getBuffer()->getId();
  glVertexArrayVertexBuffer(vao.getVAO()->getId(), 1,
                            buffer.getBuffer()->getId(), 0,
                            sizeof(InstanceInfo));
}

std::shared_ptr<VAO> VAO3DInstanced::getVAO() { return vao.getVAO(); }
