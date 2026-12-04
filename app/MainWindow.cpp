#include "MainWindow.hpp"

#include <QAction>
#include <QFileDialog>
#include <QHeaderView>
#include <QMenuBar>
#include <QStatusBar>
#include <QTableView>
#include <QVBoxLayout>
#include <QWidget>

#include "ufe/core/BinaryDocument.hpp"
#include "ufe/ui/HexTableModel.hpp"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("UFE 0.1.0");
    resize(1100, 700);

    m_table = new QTableView(this);
    m_table->setSelectionMode(QAbstractItemView::ExtendedSelection);
    m_table->verticalHeader()->setVisible(false);
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    m_table->setShowGrid(false);

    auto* central = new QWidget(this);
    auto* layout = new QVBoxLayout(central);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(m_table);
    setCentralWidget(central);

    auto* file = menuBar()->addMenu("&File");
    auto* open = file->addAction("&Open...");
    open->setShortcut(QKeySequence::Open);
    connect(open, &QAction::triggered, this, &MainWindow::onOpen);

    statusBar()->showMessage("Ready");
} MainWindow::~MainWindow() = default;

void MainWindow::onOpen() {
    auto path = QFileDialog::getOpenFileName(this, "Open binary");
    if (path.isEmpty()) return;

    auto doc = std::make_unique<ufe::BinaryDocument>(path.toStdString());
    if (!doc->open()) {
        statusBar()->showMessage("Failed to open: " + path);
        return;
    }

    m_doc = std::move(doc);
    m_model = new ufe::HexTableModel(m_doc.get(), this);
    m_table->setModel(m_model);

    statusBar()->showMessage(
        QString("Opened: %1 (%2 bytes)").arg(path).arg(m_doc->size()));
}