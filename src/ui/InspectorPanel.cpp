#include "ufe/ui/InspectorPanel.hpp"
#include <QFormLayout>
#include <QLabel>
#include <QFont>

namespace ufe {

InspectorPanel::InspectorPanel(QWidget* parent) : QWidget(parent) {
    auto* layout = new QFormLayout(this);
    layout->setContentsMargins(10, 10, 10, 10);

    QFont mono("Consolas");
    mono.setStyleHint(QFont::Monospace);

    m_offsetHex = new QLabel("-");
    m_offsetDec = new QLabel("-");
    m_byteHex = new QLabel("-");
    m_byteDec = new QLabel("-");
    m_byteBin = new QLabel("-");
    m_byteAscii = new QLabel("-");

    m_offsetHex->setFont(mono);
    m_offsetDec->setFont(mono);
    m_byteHex->setFont(mono);
    m_byteDec->setFont(mono);
    m_byteBin->setFont(mono);
    m_byteAscii->setFont(mono);

    layout->addRow("Offset (Hex):", m_offsetHex);
    layout->addRow("Offset (Dec):", m_offsetDec);
    layout->addRow("Byte (Hex):", m_byteHex);
    layout->addRow("Byte (Dec):", m_byteDec);
    layout->addRow("Byte (Bin):", m_byteBin);
    layout->addRow("ASCII:", m_byteAscii);
}

void InspectorPanel::updateByte(uint64_t offset, uint8_t value) {
    m_offsetHex->setText(QString("0x%1").arg(offset, 8, 16, QChar('0')).toUpper());
    m_offsetDec->setText(QString::number(offset));
    
    m_byteHex->setText(QString("%1").arg(value, 2, 16, QChar('0')).toUpper());
    m_byteDec->setText(QString::number(value));
    
    QString bin = QString::number(value, 2);
    m_byteBin->setText(bin.rightJustified(8, '0'));
    
    if (value >= 0x20 && value <= 0x7E) {
        m_byteAscii->setText(QString("'%1'").arg(QChar(value)));
    } else {
        m_byteAscii->setText("(non-printable)");
    }
}

}