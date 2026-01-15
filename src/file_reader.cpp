#include "providers/file_reader.hpp"

#include <fstream>
#include <stdexcept>

FileReader::Bytes FileReader::operator()(std::string_view uri) {
    std::ifstream stream{std::string{uri}, std::ios_base::binary};
    if (!stream) // oepn失敗
        throw std::runtime_error{"FileReader: failed to open file: " + std::string{uri}};
    // 読み込み処理
    // 1.fileSize取得
    stream.seekg(0, std::ios::end);
    std::size_t size = stream.tellg();
    stream.seekg(0, std::ios_base::beg);

    Bytes buffer(size);

    // 2.一括読み込み
    stream.read(reinterpret_cast<char*>(buffer.data()), buffer.size());
    if (!stream) // read失敗
        throw std::runtime_error{"FailReader : failed to read file: " + std::string{uri}};

    return buffer;
}

std::string FileReader::name() const {
    return "file";
}