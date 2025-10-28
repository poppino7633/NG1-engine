#include <image.hpp>
#include <iostream>
#include <stb/stb_image.h>

PixelData2D dataFromFile(std::filesystem::path path, size_t desiredChannels) {
  stbi_set_flip_vertically_on_load_thread(true);
  int width, height, nrChannels;
  unsigned char *rawData =
      stbi_load(path.c_str(), &width, &height, &nrChannels, desiredChannels);
  PixelFormat format;
  switch (nrChannels) {
  case 3:
    format = PixelFormat::RGB;
    break;
  case 4:
    format = PixelFormat::RGBA;
    break;
  default:
    std::cerr << nrChannels << std::endl;
    throw std::runtime_error("Wrong number of channels");
  }

  std::shared_ptr<unsigned char> data(rawData, [](unsigned char *p) {
#ifdef DEBUG
  std::clog << "Freed image data" << std::endl;
#endif
    stbi_image_free(p);
  });

  return {format, (size_t)width, (size_t)height, data};
}
