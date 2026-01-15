#include "providers/file_writer.hpp"

#include <fstream>
#include <stdexcept>

void FileWriter::operator()(std::string_view uri, const Bytes& data) {
    std::ofstream stream{uri.data(), std::ios::binary};
    if (!stream)
        throw std::runtime_error{"FileWriter: failed to open file: " + std::string{uri}};
    // 書き込み
    stream.write(reinterpret_cast<const char*>(data.data()), data.size());
    if (!stream)
        throw std::runtime_error{"FileWriter: failed to write file: " + std::string{uri}};
}

std::string FileWriter::name() const {
    return "file";
}