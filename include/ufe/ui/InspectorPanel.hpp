#pragma once

#include <QWidget>
#include <cstdint>

class QLabel;

namespace ufe {

class InspectorPanel : public QWidget {
    Q_OBJECT
public:
    explicit InspectorPanel(QWidget* parent = nullptr);

    void updateByte(uint64_t offset, uint8_t value);

private:
    QLabel* m_offsetHex;
    QLabel* m_offsetDec;
    QLabel* m_byteHex;
    QLabel* m_byteDec;
    QLabel* m_byteBin;
    QLabel* m_byteAscii;
};

}