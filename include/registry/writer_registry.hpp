#pragma once

#include <memory>
#include <string>

#include "../vfs_core_writer.hpp"

namespace vfs {

// ReaderRegistryと対称である
// User → Registry → VFSCoreManager → VFSCore
class WriterRegistry {
  public:
    using WriterPtr = std::shared_ptr<VFSCoreWriter>;
    // 債務 : 登録
    static void add(const std::string& name, WriterPtr writer);
    // 債務 : 取り出し
    static WriterPtr get(const std::string& name);
    // 債務 : 存在確認
    static bool exists(const std::string& name);
};

} // namespace vfs