#pragma once

#include <QAbstractTableModel>
#include "ufe/core/BinaryDocument.hpp"

namespace ufe {

class HexTableModel : public QAbstractTableModel {
    Q_OBJECT
public:
    static constexpr int BytesPerRow = 16;
    static constexpr int ColumnCount = 1 + BytesPerRow + 1;

    explicit HexTableModel(BinaryDocument* doc, QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = {}) const override;
    int columnCount(const QModelIndex& parent = {}) const override;
    QVariant data(const QModelIndex& index, int role) const override;
    QVariant headerData(int section, Qt::Orientation o, int role) const override;
    Qt::ItemFlags flags(const QModelIndex& index) const override;
    bool setData(const QModelIndex& index, const QVariant& value, int role) override;

    void reload();

private:
    int offsetWidth() const;

    BinaryDocument* m_doc;
};

}