#pragma once
#include "ufe/formats/FormatHandler.hpp"

namespace ufe {

class TRXHandler : public FormatHandler {
public:
    std::string name() const override { return "Broadcom TRX"; }
    int detectScore(const BinaryDocument& doc) override;
    std::vector<SectionInfo> parse(const BinaryDocument& doc) override;
};

}