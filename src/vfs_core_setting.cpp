#include <stdexcept>

#include "vfs_core_setting.hpp"

namespace vfs {

VFSCoreSetting::VFSCoreSetting(VFSCore& core, VFSCoreManager& manager)
    : core_{core}, manager_{manager} {}

// add
void VFSCoreSetting::addMount(std::string prefix, std::string readerName, std::string writerName) {
    auto reader = ReaderRegistry::get(readerName);
    auto writer = WriterRegistry::get(writerName);

    core_.mount(std::move(prefix), reader, writer);
}

// remove
void VFSCoreSetting::remeveMount(std::string_view prefix) {
    core_.unmount(prefix);
}

// load
void VFSCoreSetting::load(std::string_view path) const {
    manager_.load(path);
}

// save
void VFSCoreSetting::save(std::string_view path) {
    manager_.save(path);
}

// list
std::vector<VFSCoreSetting::Entry> VFSCoreSetting::list() const {
    std::vector<Entry> result;
    for (const auto& [prefix, rw] : core_.mounts()) {
        Entry e; // 一時オブジェクト
        // 内部要素をコピー
        e.prefix     = prefix;
        e.readerName = rw.first->name();
        e.writerName = rw.second->name();
        // resultにEntryをmove
        result.push_back(std::move(e));
    }
    return result;
}

} // namespace vfs
