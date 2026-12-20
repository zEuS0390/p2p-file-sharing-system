#include <cstring>

#include "p2p_fss/Utils.hpp"

void Utils::appendBytes(std::vector<char> &buffer, const void *data, std::size_t size_t)
{
  const std::size_t offset {buffer.size()};
  buffer.resize(offset + size_t);
  std::memcpy(buffer.data() + offset, data, size_t);
}

