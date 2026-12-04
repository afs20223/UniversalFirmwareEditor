#include "ufe/ui/HexTableModel.hpp"
#include "ufe/editing/EditCommand.hpp"
#include <QFont>
#include <QUndoStack>
#include <QColor>

namespace ufe {

HexTableModel::HexTableModel(BinaryDocument* doc, QUndoStack* undoStack, QObject* parent)
    : QAbstractTableModel(parent), m_doc(doc), m_undoStack(undoStack) {}

int HexTableModel::rowCount(const QModelIndex& parent) const {
    if (parent.isValid() || !m_doc || !m_doc->isOpen()) return 0;
    uint64_t size = m_doc->size();
    return static_cast<int>((size + BytesPerRow - 1) / BytesPerRow);
}

int HexTableModel::columnCount(const QModelIndex& parent) const {
    return parent.isValid() ? 0 : ColumnCount;
}

int HexTableModel::offsetWidth() const {
    if (!m_doc) return 8;
    uint64_t size = m_doc->size();
    int w = 8;
    while (size >> (w * 4)) ++w;
    return w;
}

QVariant HexTableModel::data(const QModelIndex& index, int role) const {
    if (!m_doc || !m_doc->isOpen()) return {};

    const int col = index.column();
    const uint64_t rowOffset = static_cast<uint64_t>(index.row()) * BytesPerRow;

    if (role == Qt::ForegroundRole) {
        if (col > 0 && col < ColumnCount - 1) {
            uint64_t offset = rowOffset + (col - 1);
            if (m_doc->isModified(offset)) {
                return QColor(255, 100, 100); // Vermelho claro (para ler bem no fundo escuro)
            }
        }
        if (col == ColumnCount - 1) {
            for (int i = 0; i < BytesPerRow; ++i) {
                if (m_doc->isModified(rowOffset + i)) {
                    return QColor(255, 100, 100);
                }
            }
        }
        return {};
    }

    if (role == Qt::DisplayRole) {
        if (col == 0) {
            return QString("%1").arg(rowOffset, offsetWidth(), 16, QChar('0')).toUpper();
        }
        const int byteIdx = col - 1;
        if (byteIdx < BytesPerRow) {
            auto b = m_doc->byteAt(rowOffset + byteIdx);
            if (!b) return QString("  ");
            return QString("%1").arg(*b, 2, 16, QChar('0')).toUpper();
        }
        QString s;
        for (int i = 0; i < BytesPerRow; ++i) {
            auto b = m_doc->byteAt(rowOffset + i);
            if (!b) { s += ' '; continue; }
            uint8_t v = *b;
            s += (v >= 0x20 && v <= 0x7E) ? QChar(v) : QChar('.');
        }
        return s;
    }

    if (role == Qt::TextAlignmentRole) {
        if (col == ColumnCount - 1)
            return QVariant(static_cast<int>(Qt::AlignLeft | Qt::AlignVCenter));
        return QVariant(static_cast<int>(Qt::AlignCenter));
    }

    if (role == Qt::FontRole) {
        QFont f("Consolas");
        f.setStyleHint(QFont::Monospace);
        return f;
    }

    return {};
}

QVariant HexTableModel::headerData(int section, Qt::Orientation o, int role) const {
    if (role != Qt::DisplayRole) return {};
    if (o == Qt::Horizontal) {
        if (section == 0) return QString("Offset");
        if (section == ColumnCount - 1) return QString("ASCII");
        return QString("%1").arg(section - 1, 2, 16, QChar('0')).toUpper();
    }
    return {};
}

Qt::ItemFlags HexTableModel::flags(const QModelIndex& index) const {
    if (!index.isValid()) return Qt::NoItemFlags;
    const int col = index.column();
    if (col >= 1 && col < 1 + BytesPerRow) {
        return Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsEditable;
    }
    return Qt::ItemIsEnabled | Qt::ItemIsSelectable;
}

bool HexTableModel::setData(const QModelIndex& index, const QVariant& value, int role) {
    if (role != Qt::EditRole || !m_doc) return false;

    const int col = index.column();
    if (col < 1 || col >= 1 + BytesPerRow) return false;

    bool ok = false;
    const uint8_t byte = static_cast<uint8_t>(value.toString().toUInt(&ok, 16));
    if (!ok) return false;

    const uint64_t offset = static_cast<uint64_t>(index.row()) * BytesPerRow + (col - 1);
    auto old = m_doc->byteAt(offset);
    if (!old || *old == byte) return true;

    if (m_undoStack) {
        m_undoStack->push(new EditCommand(m_doc, offset, *old, byte, this));
    } else {
        m_doc->setByte(offset, byte);
        notifyByteChanged(offset);
    }
    return true;
}

void HexTableModel::notifyByteChanged(uint64_t offset) {
    const int row = static_cast<int>(offset / BytesPerRow);
    const int col = static_cast<int>(offset % BytesPerRow) + 1;
    emit dataChanged(index(row, col), index(row, col), {Qt::DisplayRole, Qt::ForegroundRole});
    emit dataChanged(index(row, ColumnCount - 1), index(row, ColumnCount - 1), {Qt::DisplayRole, Qt::ForegroundRole});
}

void HexTableModel::reload() {
    beginResetModel();
    endResetModel();
}

}