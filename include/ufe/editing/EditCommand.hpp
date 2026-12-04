#pragma once

#include <QUndoCommand>
#include <cstdint>

namespace ufe {

class BinaryDocument;
class HexTableModel;

class EditCommand : public QUndoCommand {
public:
    EditCommand(BinaryDocument* doc, uint64_t offset, uint8_t oldVal, uint8_t newVal,
                HexTableModel* model, QUndoCommand* parent = nullptr);

    void undo() override;
    void redo() override;

private:
    BinaryDocument* m_doc;
    uint64_t m_offset;
    uint8_t m_oldVal;
    uint8_t m_newVal;
    HexTableModel* m_model;
};

}