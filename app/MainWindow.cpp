#include "MainWindow.hpp"

#include <QAction>
#include <QFileDialog>
#include <QMenuBar>
#include <QStatusBar>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("UFE 0.1.0");
    resize(1100, 700);

    auto* file = menuBar()->addMenu("&File");
    auto* open = file->addAction("&Open...");
    open->setShortcut(QKeySequence::Open);
    connect(open, &QAction::triggered, this, &MainWindow::onOpen);

    statusBar()->showMessage("Ready");
}

void MainWindow::onOpen() {
    auto path = QFileDialog::getOpenFileName(this, "Open binary");
    if (path.isEmpty()) return;
    statusBar()->showMessage("Selected: " + path);
    // TODO: BinaryDocument + HexTableModel
}