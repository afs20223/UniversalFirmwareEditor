#pragma once

#include <QMainWindow>
#include <memory>
#include <vector>
#include <string>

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
    void onFind();
    void onFindNext();

    std::unique_ptr<ufe::BinaryDocument> m_doc;
    ufe::HexTableModel* m_model = nullptr;
    QTableView* m_table = nullptr;
    QUndoStack* m_undoStack = nullptr;
    
    std::vector<uint8_t> m_lastSearch;
    uint64_t m_lastSearchOffset = 0;
};