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
#include <QInputDialog>
#include <QLineEdit>
#include <QDockWidget>
#include <QLabel>
#include <QFileInfo>
#include <QListWidget>
#include <QFont>
#include <QHBoxLayout>
#include <QPushButton>
#include <QMessageBox>
#include <QApplication>

#include "ufe/core/BinaryDocument.hpp"
#include "ufe/ui/HexTableModel.hpp"
#include "ufe/ui/InspectorPanel.hpp"
#include "ufe/formats/FormatRegistry.hpp"
#include "ufe/formats/FormatHandler.hpp"
#include "ufe/core/StringExtractor.hpp"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("UFE 0.1.0");
    resize(1200, 800);

    m_undoStack = new QUndoStack(this);

    m_table = new QTableView(this);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->verticalHeader()->setVisible(false);
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    m_table->setShowGrid(false);
    setCentralWidget(m_table);

    auto* explorerDock = new QDockWidget("Explorer", this);
    explorerDock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
    m_explorerLabel = new QLabel("No file open.", explorerDock);
    m_explorerLabel->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    m_explorerLabel->setContentsMargins(10, 10, 10, 10);
    m_explorerLabel->setTextFormat(Qt::RichText);
    m_explorerLabel->setTextInteractionFlags(Qt::TextBrowserInteraction);
    m_explorerLabel->setOpenExternalLinks(false);
    connect(m_explorerLabel, &QLabel::linkActivated, this, &MainWindow::onExplorerLinkActivated);
    explorerDock->setWidget(m_explorerLabel);
    addDockWidget(Qt::LeftDockWidgetArea, explorerDock);

    auto* inspectorDock = new QDockWidget("Inspector", this);
    inspectorDock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
    m_inspector = new ufe::InspectorPanel(inspectorDock);
    inspectorDock->setWidget(m_inspector);
    addDockWidget(Qt::RightDockWidgetArea, inspectorDock);

    auto* stringsDock = new QDockWidget("Strings", this);
    stringsDock->setAllowedAreas(Qt::BottomDockWidgetArea | Qt::TopDockWidgetArea);
    m_stringsList = new QListWidget(stringsDock);
    m_stringsList->setFont(QFont("Consolas"));
    stringsDock->setWidget(m_stringsList);
    addDockWidget(Qt::BottomDockWidgetArea, stringsDock);
    
    connect(m_stringsList, &QListWidget::itemDoubleClicked, this, &MainWindow::onStringDoubleClicked);

    auto* searchWidget = new QWidget(this);
    auto* searchLayout = new QHBoxLayout(searchWidget);
    searchLayout->setContentsMargins(5, 5, 5, 5);
    
    m_searchBar = new QLineEdit(searchWidget);
    m_searchBar->setPlaceholderText("Search Hex (48 45 4C) or ASCII (HELLO)...");
    
    auto* findBtn = new QPushButton("Find", searchWidget);
    auto* findNextBtn = new QPushButton("Next", searchWidget);
    
    searchLayout->addWidget(m_searchBar);
    searchLayout->addWidget(findBtn);
    searchLayout->addWidget(findNextBtn);

    auto* searchDock = new QDockWidget("Search", this);
    searchDock->setAllowedAreas(Qt::BottomDockWidgetArea);
    searchDock->setWidget(searchWidget);
    addDockWidget(Qt::BottomDockWidgetArea, searchDock);

    connect(findBtn, &QPushButton::clicked, this, &MainWindow::onFind);
    connect(findNextBtn, &QPushButton::clicked, this, &MainWindow::onFindNext);
    connect(m_searchBar, &QLineEdit::returnPressed, this, &MainWindow::onFind);

    auto* file = menuBar()->addMenu("&File");
    auto* openAction = file->addAction("&Open...");
    openAction->setShortcut(QKeySequence::Open);
    connect(openAction, &QAction::triggered, this, &MainWindow::onOpen);

    auto* saveAsAction = file->addAction("Save &As...");
    saveAsAction->setShortcut(QKeySequence::SaveAs);
    connect(saveAsAction, &QAction::triggered, this, &MainWindow::onSaveAs);

    auto* extractAction = file->addAction("&Extract Section...");
    connect(extractAction, &QAction::triggered, this, &MainWindow::onExtractSection);

    auto* edit = menuBar()->addMenu("&Edit");
    auto* undoAction = m_undoStack->createUndoAction(this, "&Undo");
    undoAction->setShortcut(QKeySequence::Undo);
    edit->addAction(undoAction);

    auto* redoAction = m_undoStack->createRedoAction(this, "&Redo");
    redoAction->setShortcut(QKeySequence::Redo);
    edit->addAction(redoAction);

    auto* search = menuBar()->addMenu("&Search");
    auto* findAction = search->addAction("&Find...");
    findAction->setShortcut(QKeySequence::Find);
    connect(findAction, &QAction::triggered, this, [this]() {
        m_searchBar->setFocus();
        m_searchBar->selectAll();
    });

    auto* findNextAction = search->addAction("Find &Next");
    findNextAction->setShortcut(QKeySequence::FindNext);
    connect(findNextAction, &QAction::triggered, this, &MainWindow::onFindNext);

    search->addSeparator();
    
    auto* goToAction = search->addAction("&Go to Offset...");
    goToAction->setShortcut(QKeySequence("Ctrl+G"));
    connect(goToAction, &QAction::triggered, this, &MainWindow::onGoTo);

    auto* tools = menuBar()->addMenu("&Tools");
    auto* extractStringsAction = tools->addAction("&Extract Strings");
    connect(extractStringsAction, &QAction::triggered, this, &MainWindow::onExtractStrings);

    statusBar()->showMessage("Ready");
}

MainWindow::~MainWindow() = default;

void MainWindow::onOpen() {
    if (m_doc && m_doc->isOpen() && m_doc->hasEdits()) {
        auto reply = QMessageBox::question(this, "Unsaved Changes", 
            "You have unsaved changes. Do you want to discard them and open a new file?",
            QMessageBox::Yes | QMessageBox::No);
        if (reply == QMessageBox::No) return;
    }

    auto path = QFileDialog::getOpenFileName(this, "Open binary");
    if (path.isEmpty()) return;

    auto doc = std::make_unique<ufe::BinaryDocument>(path.toStdString());
    if (!doc->open()) {
        statusBar()->showMessage("Failed to open: " + path);
        return;
    }

    m_doc = std::move(doc);
    m_undoStack->clear(); 
    m_selectedSectionSize = 0;
    m_selectedSectionOffset = 0;
    m_inspector->updateByte(0, 0);
    
    if (m_model) {
        m_table->setModel(nullptr);
        delete m_model;
    }

    m_model = new ufe::HexTableModel(m_doc.get(), m_undoStack, this);
    m_table->setModel(m_model);

    connect(m_table->selectionModel(), &QItemSelectionModel::currentChanged, 
            this, &MainWindow::onSelectionChanged);

    connect(m_model, &QAbstractItemModel::dataChanged, this, [this]() {
        setWindowTitle(QString("UFE 0.1.0 - %1 *").arg(QString::fromStdString(m_doc->path())));
        QModelIndex current = m_table->currentIndex();
        if (current.isValid()) onSelectionChanged(current);
    });

    setWindowTitle(QString("UFE 0.1.0 - %1").arg(QString::fromStdString(m_doc->path())));

    ufe::FormatRegistry registry;
    ufe::FormatHandler* format = registry.detect(*m_doc);

    QString explorerHtml;
    if (format) {
        explorerHtml = QString("<b>File:</b> %1<br><b>Size:</b> %2 bytes<br><br>")
            .arg(QFileInfo(path).fileName()).arg(m_doc->size());
        
        explorerHtml += QString("<b>Format: %1</b><br><br>").arg(QString::fromStdString(format->name()));
        explorerHtml += "<b>Sections:</b><br>";
        
        for (const auto& sec : format->parse(*m_doc)) {
            explorerHtml += QString("<a href=\"%1:%2\" style=\"color: #4da6ff; text-decoration: none;\">• %3</a><br>&nbsp;&nbsp;Offset: 0x%4<br>&nbsp;&nbsp;Size: %5 bytes<br><br>")
                .arg(sec.offset).arg(sec.size)
                .arg(QString::fromStdString(sec.name))
                .arg(sec.offset, 0, 16)
                .arg(sec.size);
        }
    } else {
        explorerHtml = QString("<b>File:</b> %1<br><br><b>Size:</b> %2 bytes<br><br><b>Path:</b><br>%3<br><br><i>No known format detected.</i>")
            .arg(QFileInfo(path).fileName()).arg(m_doc->size()).arg(path);
    }
    m_explorerLabel->setText(explorerHtml);

    statusBar()->showMessage(QString("Opened: %1 (%2 bytes)").arg(path).arg(m_doc->size()));
}

void MainWindow::onExtractStrings() {
    if (!m_doc || !m_doc->isOpen()) return;

    statusBar()->showMessage("Extracting strings... (This may take a moment for large files)");
    QApplication::setOverrideCursor(Qt::WaitCursor);
    QApplication::processEvents();

    m_stringsList->clear();
    auto extracted = ufe::StringExtractor::extract(*m_doc, 4);
    
    for (const auto& str : extracted) {
        QString text = QString("[0x%1] %2")
            .arg(str.offset, 8, 16, QChar('0')).toUpper()
            .arg(QString::fromStdString(str.text));
        auto* item = new QListWidgetItem(text, m_stringsList);
        item->setData(Qt::UserRole, str.offset);
    }

    QApplication::restoreOverrideCursor();
    statusBar()->showMessage(QString("Extracted %1 strings.").arg(extracted.size()));
}

void MainWindow::onSelectionChanged(const QModelIndex& current) {
    if (!current.isValid() || !m_doc) return;
    int col = current.column();
    if (col == 0 || col == ufe::HexTableModel::ColumnCount - 1) return;

    uint64_t offset = static_cast<uint64_t>(current.row()) * ufe::HexTableModel::BytesPerRow + (col - 1);
    auto b = m_doc->byteAt(offset);
    if (b) m_inspector->updateByte(offset, *b);
}

void MainWindow::onExplorerLinkActivated(const QString& link) {
    if (!m_doc || !m_doc->isOpen() || link.isEmpty()) return;

    QStringList parts = link.split(':');
    if (parts.size() != 2) return;

    uint64_t offset = parts[0].toULongLong();
    m_selectedSectionSize = parts[1].toULongLong();
    
    if (offset >= m_doc->size()) return;
    m_selectedSectionOffset = offset;

    int row = static_cast<int>(offset / 16);
    int col = static_cast<int>(offset % 16) + 1;
    
    QModelIndex idx = m_model->index(row, col);
    m_table->scrollTo(idx, QAbstractItemView::PositionAtCenter);
    m_table->setCurrentIndex(idx);
    statusBar()->showMessage(QString("Selected section: Offset 0x%1, Size %2. Go to File -> Extract Section.").arg(offset, 0, 16).arg(m_selectedSectionSize));
}

void MainWindow::onStringDoubleClicked(QListWidgetItem* item) {
    if (!m_doc || !m_doc->isOpen() || !item) return;
    
    uint64_t offset = item->data(Qt::UserRole).toULongLong();
    if (offset >= m_doc->size()) return;

    int row = static_cast<int>(offset / 16);
    int col = static_cast<int>(offset % 16) + 1;
    
    QModelIndex idx = m_model->index(row, col);
    m_table->scrollTo(idx, QAbstractItemView::PositionAtCenter);
    m_table->setCurrentIndex(idx);
    statusBar()->showMessage(QString("Jumped to string at: 0x%1").arg(offset, 0, 16).toUpper());
}

void MainWindow::onExtractSection() {
    if (!m_doc || !m_doc->isOpen() || m_selectedSectionSize == 0) {
        statusBar()->showMessage("No section selected. Click a section in the Explorer first.");
        return;
    }

    auto path = QFileDialog::getSaveFileName(this, "Extract Section", "section.bin");
    if (path.isEmpty()) return;

    if (m_doc->extract(m_selectedSectionOffset, m_selectedSectionSize, path.toStdString())) {
        statusBar()->showMessage(QString("Extracted %1 bytes to %2").arg(m_selectedSectionSize).arg(path));
    } else {
        statusBar()->showMessage("Failed to extract section.");
    }
}

void MainWindow::onSaveAs() {
    if (!m_doc || !m_doc->isOpen()) return;
    auto path = QFileDialog::getSaveFileName(this, "Save As", QString::fromStdString(m_doc->path()));
    if (path.isEmpty()) return;

    if (m_doc->saveAs(path.toStdString())) {
        statusBar()->showMessage(QString("Saved to: %1 (%2 edits)").arg(path).arg(m_doc->editCount()));
        setWindowTitle(QString("UFE 0.1.0 - %1").arg(path));
    } else {
        statusBar()->showMessage("Failed to save: " + path);
    }
}

void MainWindow::onFind() {
    if (!m_doc || !m_doc->isOpen()) return;

    QString text = m_searchBar->text();
    if (text.isEmpty()) return;

    m_lastSearch.clear();
    QString noSpaces = text;
    noSpaces.remove(' ');
    
    bool isHex = true;
    if (noSpaces.length() % 2 != 0) isHex = false;
    for (QChar c : noSpaces) {
        if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f'))) {
            isHex = false;
            break;
        }
    }

    if (isHex && noSpaces.length() > 0) {
        for (int i = 0; i < noSpaces.length(); i += 2) {
            m_lastSearch.push_back(static_cast<uint8_t>(noSpaces.mid(i, 2).toUInt(nullptr, 16)));
        }
    } else {
        std::string s = text.toStdString();
        m_lastSearch.assign(s.begin(), s.end());
    }

    if (m_lastSearch.empty()) return;
    
    auto result = m_doc->find(m_lastSearch, 0);
    if (result) {
        m_lastSearchOffset = *result;
        int row = static_cast<int>(*result / 16);
        int col = static_cast<int>(*result % 16) + 1;
        QModelIndex idx = m_model->index(row, col);
        m_table->scrollTo(idx, QAbstractItemView::PositionAtCenter);
        m_table->setCurrentIndex(idx);
        statusBar()->showMessage(QString("Found at offset: 0x%1").arg(*result, 0, 16));
    } else {
        statusBar()->showMessage("Not found.");
        m_lastSearchOffset = 0;
    }
}

void MainWindow::onFindNext() {
    if (!m_doc || !m_doc->isOpen() || m_lastSearch.empty()) {
        onFind(); 
        return;
    }
    auto result = m_doc->find(m_lastSearch, m_lastSearchOffset + 1);
    if (result) {
        m_lastSearchOffset = *result;
        int row = static_cast<int>(*result / 16);
        int col = static_cast<int>(*result % 16) + 1;
        QModelIndex idx = m_model->index(row, col);
        m_table->scrollTo(idx, QAbstractItemView::PositionAtCenter);
        m_table->setCurrentIndex(idx);
        statusBar()->showMessage(QString("Found at offset: 0x%1").arg(*result, 0, 16));
    } else {
        statusBar()->showMessage("No more matches. Wrapping around...");
        m_lastSearchOffset = 0; 
        onFind();
    }
}

void MainWindow::onGoTo() {
    if (!m_doc || !m_doc->isOpen()) return;
    bool ok;
    QString text = QInputDialog::getText(this, "Go to Offset", "Enter offset (hex):", QLineEdit::Normal, "0x", &ok);
    if (!ok || text.isEmpty()) return;

    if (text.startsWith("0x", Qt::CaseInsensitive)) text = text.mid(2);
    bool isHex;
    uint64_t offset = text.toULongLong(&isHex, 16);
    if (!isHex) {
        statusBar()->showMessage("Invalid hexadecimal offset.");
        return;
    }
    if (offset >= m_doc->size()) {
        statusBar()->showMessage("Offset out of bounds.");
        return;
    }

    int row = static_cast<int>(offset / 16);
    int col = static_cast<int>(offset % 16) + 1;
    QModelIndex idx = m_model->index(row, col);
    m_table->scrollTo(idx, QAbstractItemView::PositionAtCenter);
    m_table->setCurrentIndex(idx);
    statusBar()->showMessage(QString("Jumped to offset: 0x%1").arg(offset, 0, 16).toUpper());
}