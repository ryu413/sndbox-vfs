#include "vfs_core_manager.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace vfs {

VFSCoreManager::VFSCoreManager(VFSCore& core) : core_{core} {}

// load
void VFSCoreManager::load(std::string_view path) {
    std::ifstream ifs{std::string{path}};
    if (!ifs)
        throw std::runtime_error{"VFSCoreManger::load: failed to open file: " + std::string{path}};

    std::string line;
    while (std::getline(ifs, line)) {
        if (line.empty())
            continue;

        std::istringstream iss{line};
        // 1mount : prfix >> reader >> writer
        std::string prefix, readerName, writerName;

        if (!(iss >> prefix >> readerName >> writerName))
            throw std::runtime_error{"VFSCoreManger::load: invalid line" + line};

        auto reader = ReaderRegistry::get(readerName);
        auto writer = WriterRegistry::get(writerName);

        core_.mount(prefix, reader, writer);
    }
}

// save
void VFSCoreManager::save(std::string_view path) const {
    std::ofstream ofs{std::string{path}};
    if (!ofs)
        throw std::runtime_error{"VFSCoreManager::save: failed to open file: " + std::string{path}};
    for (auto const& [prefix, rw] : core_.mounts()) {
        ofs << prefix << "" << rw.first->name() << " " << rw.second->name() << "\n";
    }
}

} // namespace vfs
