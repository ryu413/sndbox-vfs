#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

#include "vfs_core_reader.hpp"
#include "vfs_core_writer.hpp"
/**
 * @brief Rooting API
 * 債務 :: 関数オブジェクトの登録と実行
 */

namespace vfs {

class VFSCore {
  public:
    using ReaderPtr = std::shared_ptr<VFSCoreReader>;
    using WriterPtr = std::shared_ptr<VFSCoreWriter>;

    VFSCore()  = default;
    ~VFSCore() = default;

    // prefixにreader/writerを割り当てる
    void mount(std::string prefix, ReaderPtr reader, WriterPtr writer);

    // prefixを解除する
    void unmount(std::string_view prefix);

    // URIを読み込む
    std::vector<std::uint8_t> read(std::string_view uri) const;

    // URIに書き込む
    void write(std::string_view uri, const std::vector<std::uint8_t>& data) const;

    // mount情報を取り出す
    const std::unordered_map<std::string, std::pair<ReaderPtr, WriterPtr>>& mounts() const;

  private:
    // URI から prefixを抽出し、対応する Reader/Writerを返す
    std::pair<ReaderPtr, WriterPtr> resolve(std::string_view uri) const;
    // prefix -> (rader, writer)
    std::unordered_map<std::string, std::pair<ReaderPtr, WriterPtr>> mounts_;
};

} // namespace vfs