#pragma once
#include "ufe/formats/FormatHandler.hpp"

namespace ufe {
class AndroidBootHandler : public FormatHandler {
public:
    std::string name() const override { return "Android Boot Image"; }
    int detectScore(const BinaryDocument& doc) override;
    std::vector<SectionInfo> parse(const BinaryDocument& doc) override;
};
}