#include <cstdlib>

enum class PixelFormat { RGB, RGBA };

enum class TextureFormat { RGB8, SRGB8, RGBA8, SRGBA8_ALPHA8 };

constexpr bool matchFormats(PixelFormat pixelFormat,
                            TextureFormat textureFormat);

template <PixelFormat Format> struct PixelData2D {
  size_t width;
  size_t height;
  unsigned char *data;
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
constexpr bool textureCanMipmap(TextureType type);

template <TextureType Type> class TextureParameters {
public:
  enum class Wrap {

  };
  TextureParameters(unsigned int id);
  void setWrap();
  void setFilter();

private:
  const unsigned int id;
};

unsigned int _createTexture(TextureType type);
void _bindTexture(unsigned int unit, unsigned int id);
void _deleteTexture(unsigned int id);
void _generateMipmaps(unsigned int id);

template <TextureType Type> class GenericTexture {
protected:
  const unsigned int id = _createTexture(Type);

public:
  ~GenericTexture();
  TextureParameters<TextureType::Texture2D> parameters = {id};
  void bind(unsigned int unit);
  void generateMipmaps()
    requires(textureCanMipmap(Type));

protected:
};

template <TextureType Type> GenericTexture<Type>::~GenericTexture() {
  _deleteTexture(id);
}

template <TextureType Type> void GenericTexture<Type>::bind(unsigned int unit) {
  _bindTexture(unit, id);
}
template <TextureType Type>
void GenericTexture<Type>::generateMipmaps()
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
// Using just one level for 2D textures for now, unsure whether it will be
// useful later but can be easily replaced with another parameter in the
// constructor and update functions
template <TextureFormat InternalFormat>
class Texture<TextureType::Texture2D, InternalFormat>
    : public GenericTexture<TextureType::Texture2D> {
public:
  Texture(size_t width, size_t height);

  template <PixelFormat Format>
  void update(size_t offsetX, size_t offsetY, PixelData2D<Format> data)
    requires(matchFormats(Format, InternalFormat));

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
template <PixelFormat Format>
void Texture<TextureType::Texture2D, InternalFormat>::update(
    size_t offsetX, size_t offsetY, PixelData2D<Format> data)
  requires(matchFormats(Format, InternalFormat))
{
  _textureSubImage2D(id, 0, offsetX, offsetY, data.width, data.height, Format,
                     data.data);
}
