#include "gpak/gpak.hpp"

#include <cstring>
#include <fstream>
#include <stdexcept>

namespace gpak {

static uint16_t read_u16(std::ifstream& in) {
    uint8_t buf[2];
    if (!in.read(reinterpret_cast<char*>(buf), 2))
        throw std::runtime_error("unexpected end of file reading uint16");
    uint16_t val;
    std::memcpy(&val, buf, 2);
    val = static_cast<uint16_t>(buf[0] | (buf[1] << 8));
    return val;
}

static int32_t read_i32(std::ifstream& in) {
    uint8_t buf[4];
    if (!in.read(reinterpret_cast<char*>(buf), 4))
        throw std::runtime_error("unexpected end of file reading int32");
    int32_t val = static_cast<int32_t>(
        buf[0] | (buf[1] << 8) | (buf[2] << 16) | (buf[3] << 24));
    return val;
}

Archive::Archive(const std::string& filepath) : filepath_(filepath) {
    parse_header();
}

void Archive::parse_header() {
    std::ifstream in(filepath_, std::ios::binary);
    if (!in)
        throw std::runtime_error("cannot open file: " + filepath_);

    int32_t count = read_i32(in);
    if (count < 0)
        throw std::runtime_error("invalid entry count");

    entries_.reserve(static_cast<size_t>(count));

    for (int32_t i = 0; i < count; ++i) {
        uint16_t path_len = read_u16(in);
        std::string path(path_len, '\0');
        if (!in.read(path.data(), path_len))
            throw std::runtime_error("unexpected end of file reading path");

        int32_t data_len = read_i32(in);
        if (data_len < 0)
            throw std::runtime_error("invalid data length");

        Entry e;
        e.path   = std::move(path);
        e.length = static_cast<uint32_t>(data_len);
        e.offset = 0;
        entries_.push_back(std::move(e));
    }

    auto data_start = static_cast<uint64_t>(in.tellg());
    uint64_t running = data_start;
    for (auto& e : entries_) {
        e.offset = running;
        running += e.length;
    }
}

size_t Archive::entry_count() const {
    return entries_.size();
}

const Entry& Archive::entry(size_t index) const {
    return entries_.at(index);
}

const std::vector<Entry>& Archive::entries() const {
    return entries_;
}

std::vector<uint8_t> Archive::read_entry(size_t index) const {
    const auto& e = entries_.at(index);
    std::ifstream in(filepath_, std::ios::binary);
    if (!in)
        throw std::runtime_error("cannot open file: " + filepath_);

    in.seekg(static_cast<std::streamoff>(e.offset));
    if (!in)
        throw std::runtime_error("seek failed for entry: " + e.path);

    std::vector<uint8_t> data(e.length);
    if (e.length > 0 && !in.read(reinterpret_cast<char*>(data.data()), e.length))
        throw std::runtime_error("read failed for entry: " + e.path);

    return data;
}

void Archive::extract_entry(size_t index,
                            const std::filesystem::path& out_dir) const {
    const auto& e    = entries_.at(index);
    auto        data = read_entry(index);

    auto dest = out_dir / e.path;
    std::filesystem::create_directories(dest.parent_path());

    std::ofstream out(dest, std::ios::binary);
    if (!out)
        throw std::runtime_error("cannot create file: " + dest.string());

    if (!data.empty())
        out.write(reinterpret_cast<const char*>(data.data()),
                  static_cast<std::streamsize>(data.size()));
}

void Archive::extract_all(const std::filesystem::path& out_dir) const {
    for (size_t i = 0; i < entries_.size(); ++i)
        extract_entry(i, out_dir);
}

}
