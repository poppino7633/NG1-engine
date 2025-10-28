#include <NG1/buffer.hpp>
#include <NG1/vertex.hpp>
#include <glm/mat4x4.hpp>

using EBO = ConstBuffer<unsigned int>;
using VBO3D = ConstBuffer<Vertex3D>;

class VAO {
public:
  VAO();
  ~VAO();
  unsigned int getId();

private:
  unsigned int id;
};

class VAO3D {
public:
  VAO3D();
  void bindVBO(VBO3D &vbo);
  void bindEBO(EBO &ebo);
  std::shared_ptr<VAO> getVAO();

private:
  unsigned int currentVBO = 0;
  unsigned int currentEBO = 0;
  std::shared_ptr<VAO> vao = std::make_shared<VAO>();
};

struct UVScales {
  glm::vec2 albedo{1.0f, 1.0f};
};

struct InstanceInfo {
  glm::mat4 model;
  UVScales uvScales;
  unsigned int textureIndex;
};

using InstanceBuffer = DynamicBuffer<InstanceInfo, BufferUsageType::Draw,
                                     BufferUsageFrequency::Stream>;

class VAO3DInstanced {
public:
  VAO3DInstanced();
  void bindVBO(VBO3D &vbo);
  void bindEBO(EBO &ebo);
  void bindInstanceBuffer(InstanceBuffer &buffer);
  std::shared_ptr<VAO> getVAO();

private:
  unsigned int currentInstanced = 0;
  VAO3D vao;
};
