#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "registry/reader_registry.hpp"
#include "registry/writer_registry.hpp"
#include "vfs_core.hpp"
#include "vfs_core_manager.hpp"

namespace vfs {

class VFSCoreSetting {
  public:
    struct Entry {
        std::string prefix;
        std::string readerName;
        std::string writerName;
    };

    VFSCoreSetting(VFSCore& core, VFSCoreManager& manager);

    // 設定を追加 (Coreにmountする)
    void addMount(std::string prefix, std::string readerName, std::string writerName);

    // 設定を削除 (Coreからunmount)
    void remeveMount(std::string_view prefix);

    // 設定ファイルの読み書き
    void save(std::string_view path);
    void load(std::string_view path) const;

    // 現在の設定一覧を返す
    std::vector<Entry> list() const;

  private:
    VFSCore&        core_;
    VFSCoreManager& manager_;
};

} // namespace vfs