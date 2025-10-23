#include <NG1/mesh.hpp>
#include <glad/glad.h>
#include <iostream>

Mesh::Mesh(unsigned int indexCount, unsigned int firstIndex, int baseVertex)
    : indexCount(indexCount), firstIndex(firstIndex), baseVertex(baseVertex) {}

unsigned int Mesh::getIndexCount() { return indexCount; }
unsigned int Mesh::getFirstIndex() { return firstIndex; }
int Mesh::getBaseVertex() { return baseVertex; }

MeshManager::MeshManager(std::vector<Vertex3D> &vertices,
                         std::vector<unsigned int> &indices)
    : vbo(vertices), ebo(indices) {}

void MeshManager::addDrawCommand(Mesh &mesh,
                                 std::span<InstanceInfo> instances) {
  DrawElementsIndirectCommand command = {
      mesh.getIndexCount(), (unsigned int)instances.size(),
      mesh.getFirstIndex(), mesh.getBaseVertex(), baseInstance};
  mesh.setBaseInstance(baseInstance);
  totalInstances.insert(totalInstances.end(), instances.begin(),
                        instances.end());
  baseInstance += instances.size();
  drawCommands.push_back(command);
}
void MeshManager::generateBuffers() {
  indirect.reset(drawCommands);
  instancedBuffer.reset(totalInstances);
}
void MeshManager::multiDraw(VAO3DInstanced &vao) {
  vao.bindVBO(vbo);
  vao.bindEBO(ebo);
  vao.bindInstanceBuffer(instancedBuffer);
  glBindBuffer(GL_DRAW_INDIRECT_BUFFER, indirect.getBuffer()->getId());
  glMultiDrawElementsIndirect(GL_TRIANGLES, GL_UNSIGNED_INT, (void *)0,
                              drawCommands.size(),
                              sizeof(DrawElementsIndirectCommand));
  //std::clog << "--" << drawCommands.size() << std::endl;
}
void MeshManager::reset() {
  baseInstance = 0;
  totalInstances.clear();
  indirect.reset({});
  instancedBuffer.reset({});
  drawCommands.clear();
}
void MeshManager::updateInstancedBuffer(unsigned int offset,
                                        std::vector<InstanceInfo> &instances) {
  //std::clog << instancedBuffer.getBuffer()->getId() << std::endl;
  for (unsigned int i = 0; i < instances.size(); i++) {
    totalInstances[offset + i] = instances[i];
  }
  instancedBuffer.update(offset, instances);
}

Mesh MeshManagerBuilder::addMesh(std::vector<Vertex3D> &vertices,
                                 std::vector<unsigned int> &indices) {
  totalVertices.insert(totalVertices.end(), vertices.begin(), vertices.end());
  totalIndices.insert(totalIndices.end(), indices.begin(), indices.end());

  Mesh mesh(indices.size(), firstIndex, baseVertex);
  baseVertex += vertices.size();
  firstIndex += indices.size();
  return mesh;
}
MeshManager MeshManagerBuilder::generate() {
  return MeshManager(totalVertices, totalIndices);
}
unsigned int Mesh::getBaseInstance() { return baseInstance; }
void Mesh::setBaseInstance(unsigned int baseInstance) {
  this->baseInstance = baseInstance;
}
