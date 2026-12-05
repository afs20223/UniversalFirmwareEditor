#include "ufe/formats/SquashFSHandler.hpp"
#include "ufe/core/BinaryDocument.hpp"

namespace ufe {
int SquashFSHandler::detectScore(const BinaryDocument& doc) {
    if (doc.size() < 4) return 0;
    auto b0 = doc.byteAt(0); auto b1 = doc.byteAt(1); auto b2 = doc.byteAt(2); auto b3 = doc.byteAt(3);
    if (!b0 || !b1 || !b2 || !b3) return 0;

    if ((*b0 == 0x68 && *b1 == 0x73 && *b2 == 0x71 && *b3 == 0x73) ||
        (*b0 == 0x73 && *b1 == 0x71 && *b2 == 0x73 && *b3 == 0x68)) {
        return 100;
    }
    return 0;
}
std::vector<SectionInfo> SquashFSHandler::parse(const BinaryDocument& doc) {
    std::vector<SectionInfo> sections;
    sections.push_back({"SquashFS Superblock", 0, 96});
    if (doc.size() > 96) sections.push_back({"SquashFS Data", 96, doc.size() - 96});
    return sections;
}
}