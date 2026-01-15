#pragma once

#include <memory>
#include <string>

#include "../vfs_core_reader.hpp"

namespace vfs {

/*
- Reader/Writer の登録
- 名前から Reader/Writer を取得
- 存在確認
- 内部状態（map）は 1 つだけ
- 内部実装は namespace vfs::detail に隠す
- static 変数は .cpp に置く（ODR事故防止）
---------------------------------------
宣言だけ
static関数だけ (inlineにしない)
内部状態は書かない (.cppに隠す)
*/
// User → Registry → VFSCoreManager → VFSCore
class ReaderRegistry {
  public:
    using ReaderPtr = std::shared_ptr<VFSCoreReader>;

    // 債務 : 登録
    static void add(const std::string& name, ReaderPtr reader);
    // 債務 : 取り出し
    static ReaderPtr get(const std::string& name);
    // 債務 : 存在確認
    static bool exists(const std::string& name);
};

} // namespace vfs