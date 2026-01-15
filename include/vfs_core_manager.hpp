#pragma once

#include <string>

#include "registry/reader_registry.hpp"
#include "registry/writer_registry.hpp"
#include "vfs_core.hpp"

// 1mount ::= prefix readerName writerName

namespace vfs {

class VFSCoreManager {
  public:
    explicit VFSCoreManager(VFSCore& core);

    // 設定ファイルを読み込んでmountする
    void load(std::string_view path);

    // 現在のmount状態を設定ファイルに保存する
    void save(std::string_view path) const;

  private:
    VFSCore& core_;
};

} // namespace vfs