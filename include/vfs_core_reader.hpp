#pragma once

#include <cstdint>
#include <string_view>
#include <vector>

namespace vfs {

class VFSCoreReader {
  public:
    using Bytes = std::vector<uint8_t>;

    virtual ~VFSCoreReader() = default;

    virtual Bytes       operator()(std::string_view uri) = 0;
    virtual std::string name() const                     = 0;
};

} // namespace vfs