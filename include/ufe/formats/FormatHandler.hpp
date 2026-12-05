#pragma once

#include <string>
#include <vector>
#include <optional>
#include <cstdint>

namespace ufe {

class BinaryDocument;

struct SectionInfo {
    std::string name;
    uint64_t offset;
    uint64_t size;
};

class FormatHandler {
public:
    virtual ~FormatHandler() = default;

    virtual std::string name() const = 0;

    virtual int detectScore(const BinaryDocument& doc) = 0;

    virtual std::vector<SectionInfo> parse(const BinaryDocument& doc) = 0;
};

}