#pragma once
#include <vector>
#include <memory>
#include "ufe/formats/FormatHandler.hpp"

namespace ufe {

class FormatRegistry {
public:
    FormatRegistry();

    FormatHandler* detect(const BinaryDocument& doc);

private:
    std::vector<std::unique_ptr<FormatHandler>> m_handlers;
};

}