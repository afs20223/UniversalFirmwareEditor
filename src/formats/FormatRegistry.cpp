#include "ufe/formats/FormatRegistry.hpp"
#include "ufe/formats/UImageHandler.hpp"
#include "ufe/formats/TRXHandler.hpp"
#include "ufe/formats/AndroidBootHandler.hpp"
#include "ufe/formats/ELFHandler.hpp"
#include "ufe/formats/SquashFSHandler.hpp"
#include "ufe/formats/GzipHandler.hpp"
#include "ufe/formats/ZipHandler.hpp"
#include "ufe/formats/PEHandler.hpp"

namespace ufe {

FormatRegistry::FormatRegistry() {
    m_handlers.push_back(std::make_unique<UImageHandler>());
    m_handlers.push_back(std::make_unique<TRXHandler>());
    m_handlers.push_back(std::make_unique<AndroidBootHandler>());
    m_handlers.push_back(std::make_unique<ELFHandler>());
    m_handlers.push_back(std::make_unique<PEHandler>());
    m_handlers.push_back(std::make_unique<SquashFSHandler>());
    m_handlers.push_back(std::make_unique<GzipHandler>());
    m_handlers.push_back(std::make_unique<ZipHandler>());
}

FormatHandler* FormatRegistry::detect(const BinaryDocument& doc) {
    FormatHandler* bestMatch = nullptr;
    int bestScore = 0;
    for (auto& handler : m_handlers) {
        int score = handler->detectScore(doc);
        if (score > bestScore) {
            bestScore = score;
            bestMatch = handler.get();
        }
    }
    if (bestScore > 50) return bestMatch;
    return nullptr;
}

}