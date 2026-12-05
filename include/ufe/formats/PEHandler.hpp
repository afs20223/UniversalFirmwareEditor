#pragma once
#include "ufe/formats/FormatHandler.hpp"
namespace ufe {
class PEHandler : public FormatHandler {
public:
    std::string name() const override { return "Windows PE Executable"; }
    int detectScore(const BinaryDocument& doc) override;
    std::vector<SectionInfo> parse(const BinaryDocument& doc) override;
};
}