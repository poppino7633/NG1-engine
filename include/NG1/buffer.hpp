#pragma once
#include <cstdlib>
#include <memory>
#include <span>
#include <vector>

unsigned int _createBuffer();

class Buffer {
public:
  Buffer();
  ~Buffer();
  unsigned int getId() const;

private:
  const unsigned int id;
};

enum class BufferStorageFlags {
  None = 0,
  Dynamic = 1 << 0,
  Mappable = 1 << 1,
  Persistent = 1 << 2,
  Coherent = 1 << 3
};
constexpr BufferStorageFlags operator|(BufferStorageFlags a,
                                       BufferStorageFlags b) noexcept {
  return static_cast<BufferStorageFlags>(static_cast<unsigned>(a) |
                                         static_cast<unsigned>(b));
}

constexpr BufferStorageFlags operator&(BufferStorageFlags a,
                                       BufferStorageFlags b) noexcept {
  return static_cast<BufferStorageFlags>(static_cast<unsigned>(a) &
                                         static_cast<unsigned>(b));
}
constexpr bool hasFlag(BufferStorageFlags flags,
                       BufferStorageFlags bit) noexcept {
  return (flags & bit) != BufferStorageFlags::None;
}

void _bufferStorage(unsigned int id, size_t size, const void *data,
                    BufferStorageFlags flags);

enum class BufferUsageType { Draw = 0, Read = 1, Copy = 2 };
enum class BufferUsageFrequency { Stream = 0, Static = 1, Dynamic = 2 };
void _bufferData(unsigned int id, size_t size, const void *data,
                 BufferUsageType usageType, BufferUsageFrequency frequency);


void _bufferSubData(unsigned int id, size_t offset, size_t size,
                    const void *data);

template <typename T> class BufferUpdater {
public:
  BufferUpdater(unsigned int id) : id(id) {}
  void update(size_t offset, std::span<T> data) const {
    _bufferSubData(id, offset * sizeof(T), data.size_bytes(), data.data());
  }

private:
  const unsigned int id;
};

template <typename T, BufferUsageType Usage, BufferUsageFrequency Frequency>
class BufferReallocator {
public:
  BufferReallocator(unsigned int id) : id(id) {}
  void reallocate(size_t count, const T *data) const {
    _bufferData(id, count * sizeof(T), data, Usage, Frequency);
  }

private:
  const unsigned int id;
};

template <typename T> class ConstBuffer {
public:
  ConstBuffer(std::span<T> data) {
    _bufferStorage(buffer->getId(), data.size_bytes(), data.data(),
                   BufferStorageFlags::None);
  }
  const Buffer *getBuffer() const { return buffer.get(); }

private:
  const std::unique_ptr<const Buffer> buffer = std::make_unique<const Buffer>();
};

template <typename T> class StaticBuffer {
public:
  StaticBuffer(size_t count);
  StaticBuffer(std::span<T> data);
  const Buffer *getBuffer() const { return buffer.get(); }
  void update(size_t offset, std::span<T> data) {
    updater.update(offset, data);
  }

private:
  const std::unique_ptr<const Buffer> buffer = std::make_unique<const Buffer>();
  const BufferUpdater<T> updater;
};

template <typename T>
StaticBuffer<T>::StaticBuffer(size_t count) : updater(buffer->getId()) {
  _bufferStorage(buffer->getId(), count * sizeof(T), nullptr,
                 BufferStorageFlags::Dynamic);
}
template <typename T>
StaticBuffer<T>::StaticBuffer(std::span<T> data) : updater(buffer->getId()) {
  _bufferStorage(buffer->getId(), data.size_bytes(), data.data(),
                 BufferStorageFlags::Dynamic);
}

template <typename T> class SingleBuffer {
public:
  SingleBuffer();
  SingleBuffer(T data);
  const Buffer *getBuffer() const { return buffer.get(); }
  void update(T data);

private:
  const std::unique_ptr<const Buffer> buffer = std::make_unique<const Buffer>();
  const BufferUpdater<T> updater;
};

template <typename T>
SingleBuffer<T>::SingleBuffer() : updater(buffer->getId()) {
  _bufferStorage(buffer->getId(), sizeof(T), nullptr,
                 BufferStorageFlags::Dynamic);
}
template <typename T>
SingleBuffer<T>::SingleBuffer(T data) : updater(buffer->getId()) {
  _bufferStorage(buffer->getId(), sizeof(T), &data,
                 BufferStorageFlags::Dynamic);
}
template <typename T> void SingleBuffer<T>::update(T data) {
  std::vector<T> arr = {data};
  updater.update(0, arr);
}

template <typename T, BufferUsageType Usage, BufferUsageFrequency Frequency>
class DynamicBuffer {
public:
  DynamicBuffer();
  DynamicBuffer(size_t count);
  DynamicBuffer(std::span<T> data);
  const Buffer *getBuffer() const { return buffer.get(); }
  void update(size_t offset, std::span<T> data) {
    updater.update(offset, data);
  }
  void reset(std::span<T> data) {
    reallocator.reallocate(data.size(), data.data());
  }

private:
  const std::unique_ptr<const Buffer> buffer = std::make_unique<const Buffer>();
  const BufferUpdater<T> updater;
  const BufferReallocator<T, Usage, Frequency> reallocator;
};

template <typename T, BufferUsageType Usage, BufferUsageFrequency Frequency>
DynamicBuffer<T, Usage, Frequency>::DynamicBuffer()
    : updater(buffer->getId()), reallocator(buffer->getId()) {}
template <typename T, BufferUsageType Usage, BufferUsageFrequency Frequency>
DynamicBuffer<T, Usage, Frequency>::DynamicBuffer(size_t count)
    : updater(buffer->getId()), reallocator(buffer->getId()) {
  reallocator.reallocate(count, nullptr);
}
template <typename T, BufferUsageType Usage, BufferUsageFrequency Frequency>
DynamicBuffer<T, Usage, Frequency>::DynamicBuffer(std::span<T> data)
    : updater(buffer->getId()), reallocator(buffer->getId()) {
  reallocator.reallocate(data.size(), data.data());
}
