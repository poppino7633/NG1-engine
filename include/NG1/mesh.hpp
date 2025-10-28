#include <NG1/state.hpp>

typedef struct {
  unsigned int count;
  unsigned int instanceCount;
  unsigned int firstIndex;
  int baseVertex;
  unsigned int baseInstance;
} DrawElementsIndirectCommand;
using IndirectBuffer =
    DynamicBuffer<DrawElementsIndirectCommand, BufferUsageType::Draw,
                  BufferUsageFrequency::Stream>;

class Mesh {
public:
  Mesh(unsigned int id, unsigned int indexCount, unsigned int firstIndex,
       int baseVertex, glm::vec2 uvScale);
  unsigned int getIndexCount();
  unsigned int getFirstIndex();
  int getBaseVertex();
  unsigned int getBaseInstance();
  void setBaseInstance(unsigned int baseInstance);
  unsigned int getId();
  glm::vec2 getUVScale();

private:
  const glm::vec2 uvScale;
  const unsigned int id;
  const unsigned int indexCount;
  const unsigned int firstIndex;
  const int baseVertex;
  unsigned int baseInstance;
};

using AlbedoTextures =
    Texture<TextureType::Texture2DArray, TextureFormat::SRGB8_ALPHA8>;

class MeshManager {
public:
  MeshManager(std::vector<Vertex3D> &vertices,
              std::vector<unsigned int> &indices, size_t meshCount,
              std::shared_ptr<AlbedoTextures> albedos);
  void addDrawCommand(Mesh &mesh, std::span<InstanceInfo> instances);
  void generateBuffers();
  void multiDraw(VAO3DInstanced &vao, State &state);
  void updateInstancedBuffer(unsigned int offset,
                             std::span<InstanceInfo> instances);
  void reset();

private:
  const size_t count;
  std::shared_ptr<AlbedoTextures> albedos;
  VBO3D vbo;
  EBO ebo;
  InstanceBuffer instanceBuffer;
  IndirectBuffer indirect;

  std::vector<InstanceInfo> totalInstances;
  std::vector<DrawElementsIndirectCommand> drawCommands;

  unsigned int baseInstance = 0;
};

class MeshManagerBuilder {
public:
  Mesh addMesh(const std::span<Vertex3D> vertices,
               const std::span<unsigned int> indices, PixelData2D albedo);
  MeshManager generate();
  void reset();

private:
  unsigned int meshCount = 0;
  std::vector<PixelData2D> albedos;
  std::vector<Vertex3D> totalVertices;
  std::vector<unsigned int> totalIndices;
  int baseVertex = 0;
  unsigned int firstIndex = 0;
};
