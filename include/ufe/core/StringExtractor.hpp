#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include "ufe/core/BinaryDocument.hpp"

namespace ufe {

struct ExtractedString {
    uint64_t offset;
    std::string text;
};

class StringExtractor {
public:
    static std::vector<ExtractedString> extract(const BinaryDocument& doc, size_t minLength = 4);
};

}