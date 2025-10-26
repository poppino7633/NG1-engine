#include <glad/glad.h>
#include <primitives/quad.hpp>
#include <iostream>

std::array<Vertex3D, 4> vertices = {
    Vertex3D{{0.5f, 0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
    {{0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
    {{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
    {{-0.5f, 0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
};

std::array<unsigned int, 6> indices = {0, 1, 3, 1, 2, 3};

Quad::Quad(MeshManagerBuilder &meshManagerBuilder, PixelData2D albedo)
    : mesh(meshManagerBuilder.addMesh(vertices, indices, albedo)) {

}
void Quad::addCommands(MeshManager &meshManager) {
  std::vector<InstanceInfo> instances = getInstanceInfo();
  meshManager.addDrawCommand(mesh, instances);
}
void Quad::updateInstances(MeshManager& meshManager) {
  std::vector<InstanceInfo> info = getInstanceInfo();
  meshManager.updateInstancedBuffer(mesh.getBaseInstance(), info);
}

Mesh Quad::getMesh() { return mesh; }
std::vector<InstanceInfo> Quad::getInstanceInfo() {
  std::vector<glm::mat4> modelMatrices = Transform::toMatrixArray(transforms);
  std::vector<InstanceInfo> instances(modelMatrices.size());
  for (size_t i = 0; i < instances.size(); i++) {
    instances[i].model = modelMatrices[i];
    instances[i].textureIndex = mesh.getId();
    instances[i].uvScale = mesh.getUVScale();
  }
  return instances;
}
