#include "ufe/formats/ELFHandler.hpp"
#include "ufe/core/BinaryDocument.hpp"

namespace ufe {

int ELFHandler::detectScore(const BinaryDocument& doc) {
    if (doc.size() < 64) return 0;

    const uint8_t magic[] = {0x7F, 0x45, 0x4C, 0x46};
    for (int i = 0; i < 4; ++i) {
        auto b = doc.byteAt(i);
        if (!b || *b != magic[i]) return 0;
    }
    return 100;
}

std::vector<SectionInfo> ELFHandler::parse(const BinaryDocument& doc) {
    std::vector<SectionInfo> sections;
    sections.push_back({"ELF Header", 0, 64});
    sections.push_back({"Program Headers", 0x40, 0}); 
    return sections;
}
}