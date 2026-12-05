#pragma once

#include <QMainWindow>
#include <QListWidget>
#include <memory>
#include <vector>
#include <string>

namespace ufe { class BinaryDocument; class HexTableModel; class InspectorPanel; }

class QTableView;
class QUndoStack;
class QLabel;
class QLineEdit;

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
    void onGoTo();
    void onSelectionChanged(const QModelIndex& current);
    void onExplorerLinkActivated(const QString& link);
    void onExtractSection();
    void onStringDoubleClicked(QListWidgetItem* item);
    void onExtractStrings();

    std::unique_ptr<ufe::BinaryDocument> m_doc;
    ufe::HexTableModel* m_model = nullptr;
    QTableView* m_table = nullptr;
    QUndoStack* m_undoStack = nullptr;
    ufe::InspectorPanel* m_inspector = nullptr;
    QLabel* m_explorerLabel = nullptr;
    QListWidget* m_stringsList = nullptr;
    QLineEdit* m_searchBar = nullptr;
    
    std::vector<uint8_t> m_lastSearch;
    uint64_t m_lastSearchOffset = 0;
    
    uint64_t m_selectedSectionOffset = 0;
    uint64_t m_selectedSectionSize = 0;
};