#include <NG1/texture.hpp>
#include <glm/vec3.hpp>

struct SimpleMaterial {
  glm::vec3 albedo;
  float metallic;
  float roughness;
  float ao;
};

using AlbedoTexture = Texture<TextureType::Texture2D, TextureFormat::SRGB8_ALPHA8>;

struct TextureMaterial {
   
};
