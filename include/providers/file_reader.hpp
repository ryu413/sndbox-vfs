#pragma once

#include <cstdint>
#include <vector>

#include "vfs_core_reader.hpp"

class FileReader : public vfs::VFSCoreReader {
  public:
    using Bytes = std::vector<std::uint8_t>;

    Bytes       operator()(std::string_view uri) override;
    std::string name() const override;
};