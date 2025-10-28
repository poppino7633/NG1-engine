#include <NG1/mesh.hpp>
#include <transform.hpp>

class Quad {
public:
  Quad(MeshManagerBuilder& meshManagerBuilder, MaterialData materialData = {}); 
  void addCommands(MeshManager& meshManager);
  void updateInstances(MeshManager& meshManager);
  std::vector<Transform> transforms;
  std::vector<InstanceInfo> getInstanceInfo();
  Mesh getMesh();
private:
  Mesh mesh;
};
