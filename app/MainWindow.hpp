#pragma once

#include <QMainWindow>
#include <memory>

namespace ufe { class BinaryDocument; class HexTableModel; }

class QTableView;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private:
    void onOpen();

    std::unique_ptr<ufe::BinaryDocument> m_doc;
    ufe::HexTableModel* m_model = nullptr;
    QTableView* m_table = nullptr;
};