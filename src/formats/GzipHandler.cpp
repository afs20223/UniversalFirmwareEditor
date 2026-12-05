#include "ufe/formats/GzipHandler.hpp"
#include "ufe/core/BinaryDocument.hpp"

namespace ufe {
int GzipHandler::detectScore(const BinaryDocument& doc) {
    if (doc.size() < 3) return 0;
    auto b0 = doc.byteAt(0); auto b1 = doc.byteAt(1); auto b2 = doc.byteAt(2);
    if (b0 && b1 && b2 && *b0 == 0x1F && *b1 == 0x8B && *b2 == 0x08) return 100;
    return 0;
}
std::vector<SectionInfo> GzipHandler::parse(const BinaryDocument& doc) {
    std::vector<SectionInfo> sections;
    sections.push_back({"GZIP Header", 0, 10});
    if (doc.size() > 10) sections.push_back({"Compressed Data", 10, doc.size() - 10});
    return sections;
}
}