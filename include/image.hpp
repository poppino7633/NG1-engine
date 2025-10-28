#include <NG1/texture.hpp>
#include <filesystem>

PixelData2D dataFromFile(std::filesystem::path path,
                         size_t desiredChannels = 0);
