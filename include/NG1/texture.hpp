#pragma once
#include <cmath>
#include <cstdlib>
#include <memory>
#include <stdexcept>

enum class PixelFormat { RGB, RGBA };

enum class TextureFormat { RGB8, SRGB8, RGBA8, SRGB8_ALPHA8 };

constexpr bool matchFormats(PixelFormat pixelFormat,
                            TextureFormat textureFormat);

struct PixelData2D {
  PixelFormat format;
  size_t width = 0;
  size_t height = 0;
  std::shared_ptr<unsigned char> data = nullptr;
};

enum class TextureType {
  Texture1D,
  Texture2D,
  Texture3D,
  Texture1DArray,
  Texture2DArray,
  TextureRectangle,
  Cubemap,
  CubemapArray,
  TextureBuffer,
  Texture2DMultisample,
  Texture2DMultisampleArray
};
constexpr bool textureHasSComponent(TextureType type);
constexpr bool textureHasTComponent(TextureType type);
constexpr bool textureHasRComponent(TextureType type);
constexpr bool textureCanMipmap(TextureType type) {
  return (type == TextureType::Texture2D) ||
         (type == TextureType::Texture2DArray);
}

template <TextureType Type> class TextureParameters {
public:
  enum class Wrap {
    ClampToEdge,
    Repeat,
  };
  enum class Filter {

  };
  TextureParameters(unsigned int id);
  void setWrap();
  void setFilter(Filter filter);

private:
  const unsigned int id;
};

template <TextureType Type>
TextureParameters<Type>::TextureParameters(unsigned int id) : id(id) {}

template <TextureType Type>
void TextureParameters<Type>::setFilter(Filter filter) {}

unsigned int _createTexture(TextureType type);
void _bindTexture(unsigned int unit, unsigned int id);
void _deleteTexture(unsigned int id);
void _generateMipmaps(unsigned int id);

class GenericTexture {
public:
  virtual unsigned int getId() const = 0;
};

template <TextureType Type> class BaseTexture : public GenericTexture {
protected:
  const unsigned int id = _createTexture(Type);

public:
  ~BaseTexture();
  unsigned int getId() const;
  TextureParameters<Type> parameters = {id};
  void generateMipmaps()
    requires(textureCanMipmap(Type));

protected:
};

template <TextureType Type> unsigned int BaseTexture<Type>::getId() const {
  return id;
}

template <TextureType Type> BaseTexture<Type>::~BaseTexture() {
  _deleteTexture(id);
}

template <TextureType Type>
void BaseTexture<Type>::generateMipmaps()
  requires(textureCanMipmap(Type))
{
  _generateMipmaps(id);
}

// Empty template to be specialized later
template <TextureType Type, TextureFormat InternalFormat> class Texture {};

void _textureStorage2D(unsigned int id, size_t levels,
                       TextureFormat internalFormat, size_t width,
                       size_t height);
void _textureSubImage2D(unsigned int id, size_t level, size_t offsetX,
                        size_t offsetY, size_t width, size_t height,
                        PixelFormat format, const unsigned char *data);

template <TextureFormat InternalFormat>
class Texture<TextureType::Texture2D, InternalFormat>
    : public BaseTexture<TextureType::Texture2D> {
public:
  Texture(size_t width, size_t height);
  Texture(PixelData2D data);

  void update(size_t offsetX, size_t offsetY, PixelData2D data);

private:
  const size_t width;
  const size_t height;
};

template <TextureFormat InternalFormat>
Texture<TextureType::Texture2D, InternalFormat>::Texture(size_t width,
                                                         size_t height)
    : width(width), height(height) {
  _textureStorage2D(id, 1, InternalFormat, width, height);
}

template <TextureFormat InternalFormat>
Texture<TextureType::Texture2D, InternalFormat>::Texture(PixelData2D data)
    : width(data.width), height(data.height) {
  _textureStorage2D(id, 10, InternalFormat, data.width, data.height);
  update(0, 0, data);
}

template <TextureFormat InternalFormat>
void Texture<TextureType::Texture2D, InternalFormat>::update(size_t offsetX,
                                                             size_t offsetY,
                                                             PixelData2D data) {
  if (!matchFormats(data.format, InternalFormat)) {
    throw std::runtime_error("Assigned pixel data of wrong format to texture!");
  }
  _textureSubImage2D(id, 0, offsetX, offsetY, data.width, data.height,
                     data.format, data.data.get());
}

void _textureStorage3D(unsigned int id, size_t levels,
                       TextureFormat internalFormat, size_t width,
                       size_t height, size_t depth);
void _textureSubImage3D(unsigned int id, size_t level, size_t offsetX,
                        size_t offsetY, size_t offsetZ, size_t width,
                        size_t height, size_t depth, PixelFormat format,
                        const unsigned char *data);

template <TextureFormat InternalFormat>
class Texture<TextureType::Texture2DArray, InternalFormat>
    : public BaseTexture<TextureType::Texture2DArray> {
public:
  Texture(size_t count, size_t width, size_t height);
  void update(size_t index, size_t offsetX, size_t offsetY, PixelData2D data);

private:
  const size_t count;
  const size_t width;
  const size_t height;
};

template <TextureFormat InternalFormat>
Texture<TextureType::Texture2DArray, InternalFormat>::Texture(size_t count,
                                                              size_t width,
                                                              size_t height)
    : count(count), width(width), height(height) {
  _textureStorage3D(id, (unsigned int)std::log(std::min(width, height)),
                    InternalFormat, width, height, count);
}

template <TextureFormat InternalFormat>
void Texture<TextureType::Texture2DArray, InternalFormat>::update(
    size_t index, size_t offsetX, size_t offsetY, PixelData2D data) {
  _textureSubImage3D(id, 0, offsetX, offsetY, index, data.width, data.height, 1,
                     data.format, data.data.get());
}
