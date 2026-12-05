#pragma once
#include "ufe/formats/FormatHandler.hpp"
namespace ufe {
class GzipHandler : public FormatHandler {
public:
    std::string name() const override { return "GZIP Compressed"; }
    int detectScore(const BinaryDocument& doc) override;
    std::vector<SectionInfo> parse(const BinaryDocument& doc) override;
};
}