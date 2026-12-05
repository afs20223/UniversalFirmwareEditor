#include "ufe/core/BinaryDocument.hpp"
#include <algorithm>
#include <filesystem>

namespace fs = std::filesystem;

namespace ufe {

BinaryDocument::BinaryDocument(std::string path) : m_path(std::move(path)) {}

bool BinaryDocument::open() {
    if (m_file.is_open()) m_file.close();
    m_file.open(m_path, std::ios::binary);
    if (!m_file) return false;

    m_file.seekg(0, std::ios::end);
    auto sz = m_file.tellg();
    if (sz < 0) { m_file.close(); return false; }

    m_size = static_cast<uint64_t>(sz);
    m_cacheValid = false;
    m_edits.clear();
    return true;
}

void BinaryDocument::close() {
    if (m_file.is_open()) m_file.close();
    m_size = 0;
    m_cacheValid = false;
    m_edits.clear();
}

const uint8_t* BinaryDocument::getPage(uint64_t offset) const {
    uint64_t start = (offset / PageSize) * PageSize;
    if (m_cacheValid && m_cacheStart == start) return m_cache.data();

    size_t want = static_cast<size_t>(std::min<uint64_t>(PageSize, m_size - start));
    m_cache.resize(want);
    m_file.clear();
    m_file.seekg(static_cast<std::streamoff>(start));
    m_file.read(reinterpret_cast<char*>(m_cache.data()), static_cast<std::streamsize>(want));
    m_cache.resize(static_cast<size_t>(m_file.gcount()));
    m_cacheStart = start;
    m_cacheValid = true;
    return m_cache.data();
}

std::optional<uint8_t> BinaryDocument::byteAt(uint64_t offset) const {
    if (!isOpen() || offset >= m_size) return std::nullopt;

    if (auto it = m_edits.find(offset); it != m_edits.end()) return it->second;

    const uint8_t* p = getPage(offset);
    size_t local = static_cast<size_t>(offset - m_cacheStart);
    if (local >= m_cache.size()) return std::nullopt;
    return p[local];
}

bool BinaryDocument::setByte(uint64_t offset, uint8_t value) {
    if (!isOpen() || offset >= m_size) return false;

    const uint8_t* p = getPage(offset);
    size_t local = static_cast<size_t>(offset - m_cacheStart);
    if (local >= m_cache.size()) return false;
    uint8_t originalValue = p[local];

    if (originalValue == value) {
        m_edits.erase(offset);
    } else {
        m_edits[offset] = value;
    }
    return true;
}

bool BinaryDocument::revert(uint64_t offset) {
    if (!isOpen() || offset >= m_size) return false;
    m_edits.erase(offset);
    return true;
}

bool BinaryDocument::saveAs(const std::string& target) {
    if (!isOpen()) return false;

    std::ofstream out(target, std::ios::binary | std::ios::trunc);
    if (!out) return false;

    constexpr size_t BufSize = 65536;
    std::vector<char> buf(BufSize);
    uint64_t pos = 0;

    while (pos < m_size) {
        size_t want = static_cast<size_t>(std::min<uint64_t>(BufSize, m_size - pos));
        m_file.clear();
        m_file.seekg(static_cast<std::streamoff>(pos));
        m_file.read(buf.data(), static_cast<std::streamsize>(want));
        auto got = static_cast<size_t>(m_file.gcount());
        if (got == 0) return false;

        for (size_t i = 0; i < got; ++i) {
            auto it = m_edits.find(pos + i);
            if (it != m_edits.end()) buf[i] = static_cast<char>(it->second);
        }

        out.write(buf.data(), static_cast<std::streamsize>(got));
        if (!out) return false;
        pos += got;
    }
    return true;
}

std::optional<uint64_t> BinaryDocument::find(const std::vector<uint8_t>& pattern, uint64_t startOffset) {
    if (!isOpen() || pattern.empty() || startOffset >= m_size) return std::nullopt;
    if (pattern.size() > m_size - startOffset) return std::nullopt;

    const size_t chunkSize = 65536;
    std::vector<uint8_t> buffer(chunkSize + pattern.size());
    uint64_t currentPos = startOffset;

    while (currentPos < m_size) {
        size_t toRead = std::min(chunkSize, static_cast<size_t>(m_size - currentPos));
        
        m_file.clear();
        m_file.seekg(static_cast<std::streamoff>(currentPos));
        m_file.read(reinterpret_cast<char*>(buffer.data()), toRead);
        size_t readBytes = static_cast<size_t>(m_file.gcount());

        auto it = std::search(buffer.begin(), buffer.begin() + readBytes, pattern.begin(), pattern.end());
        if (it != buffer.begin() + readBytes) {
            return currentPos + std::distance(buffer.begin(), it);
        }

        if (readBytes == chunkSize) {
            currentPos += chunkSize - pattern.size() + 1;
        } else {
            break;
        }
    }
    return std::nullopt;
}

bool BinaryDocument::extract(uint64_t offset, uint64_t length, const std::string& target) {
    if (!isOpen() || offset >= m_size) return false;
    length = std::min(length, m_size - offset);

    std::ofstream out(target, std::ios::binary | std::ios::trunc);
    if (!out) return false;

    constexpr size_t BufSize = 65536;
    std::vector<char> buf(BufSize);
    uint64_t pos = 0;

    while (pos < length) {
        size_t want = static_cast<size_t>(std::min<uint64_t>(BufSize, length - pos));
        uint64_t currentOffset = offset + pos;
        
        m_file.clear();
        m_file.seekg(static_cast<std::streamoff>(currentOffset));
        m_file.read(buf.data(), static_cast<std::streamsize>(want));
        auto got = static_cast<size_t>(m_file.gcount());
        if (got == 0) break;

        for (size_t i = 0; i < got; ++i) {
            auto it = m_edits.find(currentOffset + i);
            if (it != m_edits.end()) buf[i] = static_cast<char>(it->second);
        }

        out.write(buf.data(), static_cast<std::streamsize>(got));
        if (!out) return false;
        pos += got;
    }
    return true;
}

}