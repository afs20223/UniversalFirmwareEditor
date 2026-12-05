#include "ufe/formats/AndroidBootHandler.hpp"
#include "ufe/core/BinaryDocument.hpp"

namespace ufe {

int AndroidBootHandler::detectScore(const BinaryDocument& doc) {
    if (doc.size() < 1632) return 0;
    
    // Magic: "ANDROID!"
    const uint8_t magic[] = {0x41, 0x4E, 0x44, 0x52, 0x4F, 0x49, 0x44, 0x21};
    for (int i = 0; i < 8; ++i) {
        auto b = doc.byteAt(i);
        if (!b || *b != magic[i]) return 0;
    }
    return 100;
}

std::vector<SectionInfo> AndroidBootHandler::parse(const BinaryDocument& doc) {
    std::vector<SectionInfo> sections;
    sections.push_back({"Android Boot Header", 0, 1632});

    auto readLE32 = [&](uint64_t offset) -> uint64_t {
        uint64_t val = 0;
        for (int i = 0; i < 4; ++i) {
            auto b = doc.byteAt(offset + i);
            if (b) val |= (static_cast<uint64_t>(*b) << (i * 8));
        }
        return val;
    };

    uint64_t kernelSize = readLE32(8);
    uint64_t ramdiskSize = readLE32(16);
    uint64_t pageSize = readLE32(36);
    if (pageSize == 0) pageSize = 2048;

    auto align = [](uint64_t val, uint64_t align) {
        return (val + align - 1) & ~(align - 1);
    };

    uint64_t kernelOffset = pageSize;
    uint64_t ramdiskOffset = kernelOffset + align(kernelSize, pageSize);

    if (kernelSize > 0) {
        sections.push_back({"Kernel", kernelOffset, kernelSize});
    }
    if (ramdiskSize > 0) {
        sections.push_back({"Ramdisk", ramdiskOffset, ramdiskSize});
    }
    return sections;
}
}