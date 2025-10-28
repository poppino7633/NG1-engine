#include <NG1/mesh.hpp>
#include <glad/glad.h>
#include <iostream>

Mesh::Mesh(unsigned int id, unsigned int indexCount, unsigned int firstIndex,
           int baseVertex, UVScales uvScales)
    : uvScales(uvScales), id(id), indexCount(indexCount),
      firstIndex(firstIndex), baseVertex(baseVertex) {}

unsigned int Mesh::getIndexCount() { return indexCount; }
unsigned int Mesh::getFirstIndex() { return firstIndex; }
int Mesh::getBaseVertex() { return baseVertex; }
unsigned int Mesh::getId() { return id; }
UVScales Mesh::getUVScales() { return uvScales; }

MeshManager::MeshManager(std::vector<Vertex3D> &vertices,
                         std::vector<unsigned int> &indices, size_t meshCount,
                         TextureArrayMaterial materials)
    : count(meshCount), materials(materials), vbo(vertices), ebo(indices) {}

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
  state.bindTexture(1, materials.albedos);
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

constexpr int maxTextureSize = 1024;

Mesh MeshManagerBuilder::addMesh(std::span<Vertex3D> vertices,
                                 std::span<unsigned int> indices,
                                 MaterialData materialData) {
  totalVertices.insert(totalVertices.end(), vertices.begin(), vertices.end());
  totalIndices.insert(totalIndices.end(), indices.begin(), indices.end());
  totalMaterialData.push_back(materialData);

  UVScales uvScales = {{materialData.albedo.width / (float)maxTextureSize,
                        materialData.albedo.height / (float)maxTextureSize}};
  Mesh mesh(meshCount, indices.size(), firstIndex, baseVertex, uvScales);
  meshCount++;
  baseVertex += vertices.size();
  firstIndex += indices.size();
  return mesh;
}
MeshManager MeshManagerBuilder::generate() {
  TextureArrayMaterial materials = {
      std::make_shared<AlbedoTextureArray>(meshCount, 1024, 1024)};
  for (size_t i = 0; i < totalMaterialData.size(); i++) {
    materials.albedos->update(i, 0, 0, totalMaterialData[i].albedo);
  }
  materials.albedos->generateMipmaps();
  return MeshManager(totalVertices, totalIndices, meshCount, materials);
}
void MeshManagerBuilder::reset() {
  totalMaterialData.clear();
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
