#include <NG1/buffer.hpp>
#include <glad/glad.h>
#include <iostream>

unsigned int _createBuffer() {
  unsigned int id;
  glCreateBuffers(1, &id);

  return id;
}

Buffer::Buffer() : id(_createBuffer()) {
#ifdef DEBUG
  std::clog << "Created buffer ID " << id << std::endl;
#endif
}

Buffer::~Buffer() {
#ifdef DEBUG
  std::clog << "Destroyed buffer ID " << id << std::endl;
#endif
  glDeleteBuffers(1, &id);
}
unsigned int Buffer::getId() const { return id; }

void _bufferStorage(unsigned int id, size_t size, const void *data,
                    BufferStorageFlags flags) {
  GLenum flagsEnum = 0;
  flagsEnum |= GL_DYNAMIC_STORAGE_BIT *
               static_cast<unsigned int>(flags & BufferStorageFlags::Dynamic);
  flagsEnum |= GL_MAP_WRITE_BIT *
               static_cast<unsigned int>(flags & BufferStorageFlags::Mappable);
  flagsEnum |=
      GL_MAP_PERSISTENT_BIT *
      static_cast<unsigned int>(flags & BufferStorageFlags::Persistent);
  flagsEnum |= GL_MAP_COHERENT_BIT *
               static_cast<unsigned int>(flags & BufferStorageFlags::Coherent);

  glNamedBufferStorage(id, size, data, flagsEnum);
#ifdef DEBUG
  std::clog << "Setup storage for Buffer ID " << id << std::endl;
#endif
}
void _bufferData(unsigned int id, size_t size, const void *data,
                 BufferUsageType usageType, BufferUsageFrequency frequency) {
  GLenum usageEnum = GL_STREAM_DRAW + 4 * static_cast<unsigned int>(frequency) +
                     static_cast<unsigned int>(usageType);
  glNamedBufferData(id, size, data, usageEnum);
#ifdef DEBUG
  std::clog << "Reallocated Buffer ID " << id << std::endl;
#endif

}
void _bufferSubData(unsigned int id, size_t offset, size_t size,
                    const void *data) {
  glNamedBufferSubData(id, offset, size, data);
}
