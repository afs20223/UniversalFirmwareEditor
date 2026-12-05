#include "ufe/formats/TRXHandler.hpp"
#include "ufe/core/BinaryDocument.hpp"

namespace ufe {

int TRXHandler::detectScore(const BinaryDocument& doc) {
    if (doc.size() < 28) return 0;
    
    auto b0 = doc.byteAt(0);
    auto b1 = doc.byteAt(1);
    auto b2 = doc.byteAt(2);
    auto b3 = doc.byteAt(3);

    if (b0 && b1 && b2 && b3 && *b0 == 0x48 && *b1 == 0x44 && *b2 == 0x52 && *b3 == 0x30) {
        return 100;
    }
    return 0;
}

std::vector<SectionInfo> TRXHandler::parse(const BinaryDocument& doc) {
    std::vector<SectionInfo> sections;

    uint64_t totalSize = 0;
    for (int i = 0; i < 4; ++i) {
        auto b = doc.byteAt(4 + i);
        if (b) totalSize |= (static_cast<uint64_t>(*b) << (i * 8));
    }

    sections.push_back({"TRX Header", 0, 28});
    
    if (doc.size() > 28) {
        sections.push_back({"TRX Payload", 28, totalSize - 28});
    }
    
    return sections;
}

}