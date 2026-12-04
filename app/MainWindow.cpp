#include "MainWindow.hpp"

#include <QAction>
#include <QFileDialog>
#include <QHeaderView>
#include <QMenuBar>
#include <QStatusBar>
#include <QTableView>
#include <QVBoxLayout>
#include <QWidget>
#include <QUndoStack>

#include "ufe/core/BinaryDocument.hpp"
#include "ufe/ui/HexTableModel.hpp"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("UFE 0.1.0");
    resize(1100, 700);

    m_undoStack = new QUndoStack(this);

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

    auto* openAction = file->addAction("&Open...");
    openAction->setShortcut(QKeySequence::Open);
    connect(openAction, &QAction::triggered, this, &MainWindow::onOpen);

    auto* saveAsAction = file->addAction("Save &As...");
    saveAsAction->setShortcut(QKeySequence::SaveAs);
    connect(saveAsAction, &QAction::triggered, this, &MainWindow::onSaveAs);

    auto* edit = menuBar()->addMenu("&Edit");
    auto* undoAction = m_undoStack->createUndoAction(this, "&Undo");
    undoAction->setShortcut(QKeySequence::Undo);
    edit->addAction(undoAction);

    auto* redoAction = m_undoStack->createRedoAction(this, "&Redo");
    redoAction->setShortcut(QKeySequence::Redo);
    edit->addAction(redoAction);

    statusBar()->showMessage("Ready");
}

MainWindow::~MainWindow() = default;

void MainWindow::onOpen() {
    auto path = QFileDialog::getOpenFileName(this, "Open binary");
    if (path.isEmpty()) return;

    auto doc = std::make_unique<ufe::BinaryDocument>(path.toStdString());
    if (!doc->open()) {
        statusBar()->showMessage("Failed to open: " + path);
        return;
    }

    m_doc = std::move(doc);
    m_undoStack->clear();
    
    m_model = new ufe::HexTableModel(m_doc.get(), m_undoStack, this);
    m_table->setModel(m_model);

    connect(m_model, &QAbstractItemModel::dataChanged, this, [this]() {
        setWindowTitle(QString("UFE 0.1.0 - %1 *")
            .arg(QString::fromStdString(m_doc->path())));
    });

    setWindowTitle(QString("UFE 0.1.0 - %1")
        .arg(QString::fromStdString(m_doc->path())));

    statusBar()->showMessage(
        QString("Opened: %1 (%2 bytes)").arg(path).arg(m_doc->size()));
}

void MainWindow::onSaveAs() {
    if (!m_doc || !m_doc->isOpen()) return;

    auto path = QFileDialog::getSaveFileName(
        this, "Save As", QString::fromStdString(m_doc->path()));
    if (path.isEmpty()) return;

    if (m_doc->saveAs(path.toStdString())) {
        statusBar()->showMessage(
            QString("Saved to: %1 (%2 edits)").arg(path).arg(m_doc->editCount()));
        setWindowTitle(QString("UFE 0.1.0 - %1").arg(path));
    } else {
        statusBar()->showMessage("Failed to save: " + path);
    }
}