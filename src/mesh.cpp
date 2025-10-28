#include <NG1/mesh.hpp>
#include <glad/glad.h>
#include <iostream>

Mesh::Mesh(unsigned int id, unsigned int indexCount, unsigned int firstIndex,
           int baseVertex, glm::vec2 uvScale)
    : uvScale(uvScale), id(id), indexCount(indexCount), firstIndex(firstIndex),
      baseVertex(baseVertex) {}

unsigned int Mesh::getIndexCount() { return indexCount; }
unsigned int Mesh::getFirstIndex() { return firstIndex; }
int Mesh::getBaseVertex() { return baseVertex; }
unsigned int Mesh::getId() { return id; }
glm::vec2 Mesh::getUVScale() { return uvScale; }

MeshManager::MeshManager(std::vector<Vertex3D> &vertices,
                         std::vector<unsigned int> &indices, size_t meshCount,
                         std::shared_ptr<AlbedoTextures> albedos)
    : count(meshCount), albedos(albedos), vbo(vertices), ebo(indices) {}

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
  instanceBuffer.reset(totalInstances);
}
void MeshManager::multiDraw(VAO3DInstanced &vao, State &state) {
  vao.bindVBO(vbo);
  vao.bindEBO(ebo);
  vao.bindInstanceBuffer(instanceBuffer);
  state.bindTexture(1, albedos);
  glBindBuffer(GL_DRAW_INDIRECT_BUFFER, indirect.getBuffer()->getId());
  glMultiDrawElementsIndirect(GL_TRIANGLES, GL_UNSIGNED_INT, (void *)0,
                              drawCommands.size(),
                              sizeof(DrawElementsIndirectCommand));
}
void MeshManager::reset() {
  baseInstance = 0;
  totalInstances.clear();
  indirect.reset({});
  instanceBuffer.reset({});
  drawCommands.clear();
}
void MeshManager::updateInstancedBuffer(unsigned int offset,
                                        std::span<InstanceInfo> instances) {
  for (unsigned int i = 0; i < instances.size(); i++) {
    totalInstances[offset + i] = instances[i];
  }
  instanceBuffer.update(offset, instances);
}

Mesh MeshManagerBuilder::addMesh(std::span<Vertex3D> vertices,
                                 std::span<unsigned int> indices,
                                 PixelData2D albedo) {
  totalVertices.insert(totalVertices.end(), vertices.begin(), vertices.end());
  totalIndices.insert(totalIndices.end(), indices.begin(), indices.end());
  albedos.push_back(albedo);

  glm::vec2 uvScale = {albedo.width / 1024.0f, albedo.height / 1024.0f};
  Mesh mesh(meshCount, indices.size(), firstIndex, baseVertex, uvScale);
  meshCount++;
  baseVertex += vertices.size();
  firstIndex += indices.size();
  return mesh;
}
MeshManager MeshManagerBuilder::generate() {
  auto albedosTexture = std::make_shared<AlbedoTextures>(meshCount, 1024, 1024);
  for (size_t i = 0; i < albedos.size(); i++) {
    albedosTexture->update(i, 0, 0, albedos[i]);
  }
  albedosTexture->generateMipmaps();
  return MeshManager(totalVertices, totalIndices, meshCount, albedosTexture);
}
void MeshManagerBuilder::reset() {
  albedos.clear();
  totalVertices.clear();
  totalIndices.clear();
  meshCount = 0;
  baseVertex = 0;
  firstIndex = 0;
}
unsigned int Mesh::getBaseInstance() { return baseInstance; }
void Mesh::setBaseInstance(unsigned int baseInstance) {
  this->baseInstance = baseInstance;
}
