#include "ufe/core/StringExtractor.hpp"
#include <cctype>

namespace ufe {

std::vector<ExtractedString> StringExtractor::extract(const BinaryDocument& doc, size_t minLength) {
    std::vector<ExtractedString> strings;
    if (!doc.isOpen()) return strings;

    const size_t chunkSize = 65536;
    uint64_t pos = 0;
    std::string currentString;
    uint64_t currentStringOffset = 0;

    while (pos < doc.size()) {
        size_t toRead = std::min(chunkSize, static_cast<size_t>(doc.size() - pos));
        std::vector<uint8_t> buffer(toRead);
        
        for (size_t i = 0; i < toRead; ++i) {
            auto b = doc.byteAt(pos + i);
            if (b) buffer[i] = *b;
        }

        for (size_t i = 0; i < toRead; ++i) {
            uint8_t c = buffer[i];
            // ASCII imprimível (0x20 a 0x7E)
            if (c >= 0x20 && c <= 0x7E) {
                if (currentString.empty()) {
                    currentStringOffset = pos + i;
                }
                currentString += static_cast<char>(c);
            } else {
                if (currentString.length() >= minLength) {
                    strings.push_back({currentStringOffset, currentString});
                }
                currentString.clear();
            }
        }
        pos += toRead;
    }

    if (currentString.length() >= minLength) {
        strings.push_back({currentStringOffset, currentString});
    }

    return strings;
}

}