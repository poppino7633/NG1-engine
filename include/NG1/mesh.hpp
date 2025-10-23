#include <NG1/state.hpp>
#include <NG1/vao.hpp>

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
  Mesh(unsigned int indexCount, unsigned int firstIndex, int baseVertex);
  unsigned int getIndexCount();
  unsigned int getFirstIndex();
  int getBaseVertex();
  unsigned int getBaseInstance();
  void setBaseInstance(unsigned int baseInstance);

private:
  unsigned int indexCount;
  unsigned int firstIndex;
  int baseVertex;
  unsigned int baseInstance;
};

class MeshManager {
public:
  MeshManager(std::vector<Vertex3D> &vertices,
              std::vector<unsigned int> &indices);
  void addDrawCommand(Mesh &mesh, std::span<InstanceInfo> instances);
  void generateBuffers();
  void multiDraw(VAO3DInstanced &vao);
  void updateInstancedBuffer(unsigned int offset,
                             std::span<InstanceInfo> instances);
  void reset();

private:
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
               const std::span<unsigned int> indices);
  MeshManager generate();

private:
  std::vector<Vertex3D> totalVertices;
  std::vector<unsigned int> totalIndices;
  int baseVertex = 0;
  unsigned int firstIndex = 0;
};
