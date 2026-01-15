#pragma once

#include <cstdint>
#include <string_view>
#include <vector>

namespace vfs {

class VFSCoreWriter {
  public:
    using Bytes = std::vector<uint8_t>;

    virtual ~VFSCoreWriter() = default;

    virtual void        operator()(std::string_view path, const Bytes& data) = 0;
    virtual std::string name() const                                         = 0;
};

} // namespace vfs