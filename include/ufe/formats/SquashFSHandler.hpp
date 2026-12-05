#pragma once
#include "ufe/formats/FormatHandler.hpp"
namespace ufe {
class SquashFSHandler : public FormatHandler {
public:
    std::string name() const override { return "SquashFS Filesystem"; }
    int detectScore(const BinaryDocument& doc) override;
    std::vector<SectionInfo> parse(const BinaryDocument& doc) override;
};
}