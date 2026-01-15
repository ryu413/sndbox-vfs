#include "vfs_core.hpp"

#include <stdexcept>

namespace vfs {

// mount
void VFSCore::mount(std::string prefix, ReaderPtr reader, WriterPtr writer) {
    if (!reader || !writer) {
        throw std::runtime_error("VFSCore::mount: reader or writer is null");
    }

    // prefix の重複チェック
    if (mounts_.count(prefix)) {
        throw std::runtime_error("VFSCore::mount: prefix already mounted: " + prefix);
    }

    mounts_.emplace(std::move(prefix), std::make_pair(std::move(reader), std::move(writer)));
}

// unmount
void VFSCore::unmount(std::string_view prefix) {
    mounts_.erase(std::string{prefix});
}

// read
std::vector<std::uint8_t> VFSCore::read(std::string_view uri) const {
    auto [reader, writer] = resolve(uri);
    return (*reader)(uri);
}

// write
void VFSCore::write(std::string_view uri, const std::vector<std::uint8_t>& data) const {
    auto [reader, writer] = resolve(uri);
    (*writer)(uri, data);
}

// mounts
const std::unordered_map<std::string, std::pair<VFSCore::ReaderPtr, VFSCore::WriterPtr>>&
VFSCore::mounts() const {
    return mounts_;
}

// resolve
std::pair<VFSCore::ReaderPtr, VFSCore::WriterPtr> VFSCore::resolve(std::string_view uri) const {
    // URI の prefix を抽出（例: "file://", "mem://", "zip://"）
    for (auto const& [prefix, rw] : mounts_) {
        if (uri.starts_with(prefix)) {
            return rw;
        }
    }

    throw std::runtime_error("VFSCore::resolve: no matching prefix for URI: " + std::string(uri));
}

} // namespace vfs