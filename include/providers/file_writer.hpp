#pragma once

#include <cstdint>
#include <vector>

#include "vfs_core_writer.hpp"

class FileWriter : public vfs::VFSCoreWriter {
  public:
    using Bytes = std::vector<std::uint8_t>;

    void        operator()(std::string_view uri, const Bytes& data) override;
    std::string name() const override;
};