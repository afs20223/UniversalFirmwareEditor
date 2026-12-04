#pragma once

#include <QMainWindow>
#include <memory>

namespace ufe { class BinaryDocument; class HexTableModel; }

class QTableView;
class QUndoStack;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private:
    void onOpen();
    void onSaveAs();

    std::unique_ptr<ufe::BinaryDocument> m_doc;
    ufe::HexTableModel* m_model = nullptr;
    QTableView* m_table = nullptr;
    QUndoStack* m_undoStack = nullptr;
};