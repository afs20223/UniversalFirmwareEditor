#include "ufe/formats/UImageHandler.hpp"
#include "ufe/core/BinaryDocument.hpp"

namespace ufe {

int UImageHandler::detectScore(const BinaryDocument& doc) {
    if (doc.size() < 64) return 0;
    
    auto b0 = doc.byteAt(0);
    auto b1 = doc.byteAt(1);
    auto b2 = doc.byteAt(2);
    auto b3 = doc.byteAt(3);

    if (b0 && b1 && b2 && b3 && *b0 == 0x27 && *b1 == 0x05 && *b2 == 0x19 && *b3 == 0x56) {
        return 100; // Certeza absoluta
    }
    return 0;
}

std::vector<SectionInfo> UImageHandler::parse(const BinaryDocument& doc) {
    std::vector<SectionInfo> sections;
    
    uint64_t dataSize = 0;
    for (int i = 0; i < 4; ++i) {
        auto b = doc.byteAt(12 + i);
        if (b) dataSize = (dataSize << 8) | *b;
    }

    sections.push_back({"U-Boot Header", 0, 64});
    if (doc.size() > 64) {
        sections.push_back({"Payload Data", 64, dataSize});
    }
    
    return sections;
}

}