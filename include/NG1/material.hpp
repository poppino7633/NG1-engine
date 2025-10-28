#include <NG1/texture.hpp>
#include <glm/vec3.hpp>

struct SimpleMaterial {
  glm::vec3 albedo;
  float metallic;
  float roughness;
  float ao;
};

using AlbedoTextureArray =
    Texture<TextureType::Texture2DArray, TextureFormat::SRGB8_ALPHA8>;

using AlbedoTexture =
    Texture<TextureType::Texture2D, TextureFormat::SRGB8_ALPHA8>;

struct TextureArrayMaterial {
  std::shared_ptr<AlbedoTextureArray> albedos;
};

struct TextureMaterial {
  std::shared_ptr<AlbedoTexture> albedo;
};

struct MaterialData {
  PixelData2D albedo;
};
