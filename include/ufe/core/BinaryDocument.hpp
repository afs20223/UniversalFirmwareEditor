#pragma once

#include <cstdint>
#include <fstream>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace ufe {

class BinaryDocument {
public:
    explicit BinaryDocument(std::string path);

    bool open();
    void close();

    bool isOpen() const { return m_file.is_open(); }
    uint64_t size() const { return m_size; }
    const std::string& path() const { return m_path; }

    std::optional<uint8_t> byteAt(uint64_t offset) const;
    bool isModified(uint64_t offset) const { return m_edits.count(offset) > 0; }
    
    bool setByte(uint64_t offset, uint8_t value);
    bool revert(uint64_t offset);

    bool hasEdits() const { return !m_edits.empty(); }
    size_t editCount() const { return m_edits.size(); }

    bool saveAs(const std::string& target);
    bool extract(uint64_t offset, uint64_t length, const std::string& target);

    std::optional<uint64_t> find(const std::vector<uint8_t>& pattern, uint64_t startOffset = 0);

private:
    const uint8_t* getPage(uint64_t offset) const;

    static constexpr size_t PageSize = 65536;

    std::string m_path;
    mutable std::ifstream m_file;
    uint64_t m_size = 0;

    mutable std::vector<uint8_t> m_cache;
    mutable uint64_t m_cacheStart = 0;
    mutable bool m_cacheValid = false;

    std::unordered_map<uint64_t, uint8_t> m_edits;
};

}