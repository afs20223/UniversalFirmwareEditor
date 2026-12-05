#pragma once
#include "ufe/formats/FormatHandler.hpp"
namespace ufe {
class ZipHandler : public FormatHandler {
public:
    std::string name() const override { return "ZIP Archive"; }
    int detectScore(const BinaryDocument& doc) override;
    std::vector<SectionInfo> parse(const BinaryDocument& doc) override;
};
}