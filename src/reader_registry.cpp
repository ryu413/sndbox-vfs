#include "registry/reader_registry.hpp"

#include <stdexcept>
#include <unordered_map>

namespace vfs::detail {
static std::unordered_map<std::string, std::shared_ptr<VFSCoreReader>> readers;
}

namespace vfs {

void ReaderRegistry::add(const std::string& name, ReaderPtr reader) {
    detail::readers[name] = std::move(reader);
}

ReaderRegistry::ReaderPtr ReaderRegistry::get(const std::string& name) {
    auto it = detail::readers.find(name);
    if (it == detail::readers.end())
        throw std::runtime_error{"ReaderRegistry: reader not found: " + name};
    return it->second;
}

bool ReaderRegistry::exists(const std::string& name) {
    return detail::readers.find(name) != detail::readers.end();
}

} // namespace vfs