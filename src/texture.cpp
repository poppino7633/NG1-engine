#include <NG1/texture.hpp>
#include <glad/glad.h>
#include <iostream>

constexpr bool matchFormats(PixelFormat pixelFormat, TextureFormat textureFormat) {

  switch (pixelFormat) {
  case PixelFormat::RGB:
    return (textureFormat == TextureFormat::RGB8) ||
           (textureFormat == TextureFormat::SRGB8) ||
           (textureFormat == TextureFormat::RGBA8) ||
           (textureFormat == TextureFormat::SRGB8_ALPHA8);
  case PixelFormat::RGBA:
    return (textureFormat == TextureFormat::RGBA8) ||
           (textureFormat == TextureFormat::SRGB8_ALPHA8);
  default:
    return 0;
  }
}



unsigned int _createTexture(TextureType type) {
  unsigned int id;
#ifdef DEBUG
  std::string debugTexType;
#endif
  switch (type) {
  case TextureType::Texture2D:
#ifdef DEBUG
    debugTexType = "Texture2D";
#endif
    glCreateTextures(GL_TEXTURE_2D, 1, &id);
    break;
  case TextureType::Texture2DArray:
#ifdef DEBUG
    debugTexType = "Texture2DArray";
#endif
    glCreateTextures(GL_TEXTURE_2D_ARRAY, 1, &id);
    break;
  default:
    throw;
  }
#ifdef DEBUG
  std::clog << "Created " << debugTexType << " ID " << id << std::endl;
#endif
  if(textureCanMipmap(type)) {
    glTextureParameteri(id, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTextureParameteri(id, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  }
  return id;
}
void _bindTexture(unsigned int unit, unsigned int id) {
  glBindTextureUnit(unit, id);
}
void _deleteTexture(unsigned int id) {
  glDeleteTextures(1, &id);
#ifdef DEBUG
  std::clog << "Destroyed Texture ID " << id << std::endl;
#endif
}
void _generateMipmaps(unsigned int id) { glGenerateTextureMipmap(id); }

GLenum internalFormatToGLEnum(TextureFormat internalFormat) {
  switch (internalFormat) {
  case TextureFormat::RGB8:
    return GL_RGB8;
    break;
  case TextureFormat::SRGB8:
    return GL_SRGB8;
    break;
  case TextureFormat::RGBA8:
    return GL_RGBA8;
    break;
  case TextureFormat::SRGB8_ALPHA8:
    return GL_SRGB8_ALPHA8;
    break;
  default:
    throw;
  }
}

GLenum formatToGLEnum(PixelFormat format) {
  switch (format) {
  case PixelFormat::RGB:
    return GL_RGB;
    break;
  case PixelFormat::RGBA:
    return GL_RGBA;
    break;
  default:
    throw;
  }
}

void _textureStorage2D(unsigned int id, size_t levels,
                       TextureFormat internalFormat, size_t width,
                       size_t height) {
  glTextureStorage2D(id, levels, internalFormatToGLEnum(internalFormat), width,
                     height);
}
void _textureSubImage2D(unsigned int id, size_t level, size_t offsetX,
                        size_t offsetY, size_t width, size_t height,
                        PixelFormat format, const unsigned char *data) {
  glTextureSubImage2D(id, level, offsetX, offsetY, width, height,
                      formatToGLEnum(format), GL_UNSIGNED_BYTE, data);
}

void _textureStorage3D(unsigned int id, size_t levels,
                       TextureFormat internalFormat, size_t width,
                       size_t height, size_t depth) {
  glTextureStorage3D(id, levels, internalFormatToGLEnum(internalFormat), width,
                     height, depth);
}
void _textureSubImage3D(unsigned int id, size_t level, size_t offsetX,
                        size_t offsetY, size_t offsetZ, size_t width,
                        size_t height, size_t depth, PixelFormat format,
                        const unsigned char *data) {
  glTextureSubImage3D(id, level, offsetX, offsetY, offsetZ, width, height,
                      depth, formatToGLEnum(format), GL_UNSIGNED_BYTE, data);
}
