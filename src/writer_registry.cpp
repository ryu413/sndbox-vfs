#include "registry/writer_registry.hpp"

#include <stdexcept>
#include <unordered_map>

namespace vfs::detail {
std::unordered_map<std::string, std::shared_ptr<VFSCoreWriter>> writers;
} // namespace vfs::detail

namespace vfs {

void WriterRegistry::add(const std::string& name, WriterPtr writer) {
    detail::writers[name] = std::move(writer);
}

WriterRegistry::WriterPtr WriterRegistry::get(const std::string& name) {
    auto it = detail::writers.find(name);
    if (it == detail::writers.end())
        throw std::runtime_error{"WriterRegistry: writer not found" + name};
    return it->second;
}

bool WriterRegistry::exists(const std::string& name) {
    return detail::writers.find(name) != detail::writers.end();
}

} // namespace vfs
