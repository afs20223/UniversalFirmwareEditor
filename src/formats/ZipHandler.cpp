#include "ufe/formats/ZipHandler.hpp"
#include "ufe/core/BinaryDocument.hpp"

namespace ufe {

int ZipHandler::detectScore(const BinaryDocument& doc) {
    if (doc.size() < 4) return 0;
    
    auto b0 = doc.byteAt(0); 
    auto b1 = doc.byteAt(1); 
    auto b2 = doc.byteAt(2); 
    auto b3 = doc.byteAt(3);
    
    if (b0 && b1 && *b0 == 0x50 && *b1 == 0x4B) {
        if (b2 && b3 && 
            ((*b2 == 0x03 && *b3 == 0x04) ||
             (*b2 == 0x05 && *b3 == 0x06) ||
             (*b2 == 0x07 && *b3 == 0x08))) {
            return 100;
        }
    }
    return 0;
}

std::vector<SectionInfo> ZipHandler::parse(const BinaryDocument& doc) {
    std::vector<SectionInfo> sections;
    sections.push_back({"ZIP Header", 0, 30});
    
    if (doc.size() > 30) {
        sections.push_back({"ZIP Data", 30, doc.size() - 30});
    }
    
    return sections;
}

}