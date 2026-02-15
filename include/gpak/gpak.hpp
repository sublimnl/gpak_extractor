#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace gpak {

struct Entry {
    std::string path;
    uint32_t    length;
    uint64_t    offset;
};

class Archive {
public:
    explicit Archive(const std::string& filepath);

    size_t                    entry_count() const;
    const Entry&              entry(size_t index) const;
    const std::vector<Entry>& entries() const;

    std::vector<uint8_t> read_entry(size_t index) const;
    void extract_entry(size_t index, const std::filesystem::path& out_dir) const;
    void extract_all(const std::filesystem::path& out_dir) const;

private:
    std::string        filepath_;
    std::vector<Entry> entries_;
    void parse_header();
};

} // namespace gpak
