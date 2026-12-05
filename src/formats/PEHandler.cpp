#include "ufe/formats/PEHandler.hpp"
#include "ufe/core/BinaryDocument.hpp"

namespace ufe {
int PEHandler::detectScore(const BinaryDocument& doc) {
    if (doc.size() < 64) return 0;
    auto b0 = doc.byteAt(0); auto b1 = doc.byteAt(1);
    if (!b0 || !b1 || *b0 != 0x4D || *b1 != 0x5A) return 0;

    uint64_t peOffset = 0;
    for (int i = 0; i < 4; ++i) {
        auto b = doc.byteAt(0x3C + i);
        if (b) peOffset |= (static_cast<uint64_t>(*b) << (i * 8));
    }
    
    auto p0 = doc.byteAt(peOffset); auto p1 = doc.byteAt(peOffset + 1);
    if (p0 && p1 && *p0 == 0x50 && *p1 == 0x45) return 100;
    return 0;
}
std::vector<SectionInfo> PEHandler::parse(const BinaryDocument& doc) {
    std::vector<SectionInfo> sections;
    uint64_t peOffset = 0;
    for (int i = 0; i < 4; ++i) {
        auto b = doc.byteAt(0x3C + i);
        if (b) peOffset |= (static_cast<uint64_t>(*b) << (i * 8));
    }
    
    sections.push_back({"DOS Header", 0, peOffset});
    sections.push_back({"PE Header", peOffset, 24});
    sections.push_back({"PE Optional Header", peOffset + 24, 240}); 
    return sections;
}
}