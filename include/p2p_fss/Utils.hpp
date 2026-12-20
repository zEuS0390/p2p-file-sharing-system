#ifndef P2P_FSS_UTILS_HPP
#define P2P_FSS_UTILS_HPP

#include <vector>
#include <cstddef>

namespace Utils
{
  void appendBytes(std::vector<char>& buffer, const void* data, std::size_t size_t);
}

#endif 
