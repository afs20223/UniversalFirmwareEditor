#pragma once
#include "ufe/formats/FormatHandler.hpp"

namespace ufe {

class UImageHandler : public FormatHandler {
public:
    std::string name() const override { return "U-Boot uImage"; }
    int detectScore(const BinaryDocument& doc) override;
    std::vector<SectionInfo> parse(const BinaryDocument& doc) override;
};

}