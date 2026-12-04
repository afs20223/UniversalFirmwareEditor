#include "ufe/editing/EditCommand.hpp"
#include "ufe/core/BinaryDocument.hpp"
#include "ufe/ui/HexTableModel.hpp"

namespace ufe {

EditCommand::EditCommand(BinaryDocument* doc, uint64_t offset, uint8_t oldVal,
                         uint8_t newVal, HexTableModel* model, QUndoCommand* parent)
    : QUndoCommand(parent),
      m_doc(doc),
      m_offset(offset),
      m_oldVal(oldVal),
      m_newVal(newVal),
      m_model(model) {
    setText(QString("Edit byte 0x%1").arg(offset, 8, 16, QChar('0')).toUpper());
}

void EditCommand::undo() {
    m_doc->setByte(m_offset, m_oldVal);
    if (m_model) m_model->notifyByteChanged(m_offset);
}

void EditCommand::redo() {
    m_doc->setByte(m_offset, m_newVal);
    if (m_model) m_model->notifyByteChanged(m_offset);
}

}