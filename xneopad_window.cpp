#include "xneopad_window.h"
#include "ui_xneopad_window.h"

#include "syntaxhighlighter.h"
#include "codeeditor.h"

#include <QFileDialog>
#include <QTextStream>
#include <QMenuBar>
#include <QStatusBar>
#include <QFileInfo>
#include <QApplication>
#include <QVariant>
#include <QInputDialog>
#include <QDateTime>
#include <QFontDialog>
#include <QMessageBox>

XNeoPad_Window::XNeoPad_Window(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::XNeoPad_Window)
{
    ui->setupUi(this);
    setWindowTitle("XNeoPad");

    tabs = new QTabWidget(this);
    tabs->setTabsClosable(true);
    setCentralWidget(tabs);

    createActions();
    createMenus();
    statusBar();

    connect(tabs, &QTabWidget::tabCloseRequested, this, [=](int index){
        QWidget *w = tabs->widget(index);
        tabs->removeTab(index);
        delete w;
    });

    loadSettings();
    addNewTab();
    applyTheme();
}

XNeoPad_Window::~XNeoPad_Window()
{
    saveSettings();
    delete ui;
}

void XNeoPad_Window::createActions()
{
    // Basic
    newAct  = new QAction("New", this);
    openAct = new QAction("Open", this);
    saveAct = new QAction("Save", this);
    saveAsAct = new QAction("Save As", this);
    themeAct  = new QAction("Toggle Theme", this);

    newAct->setShortcut(QKeySequence("Ctrl+N"));
    openAct->setShortcut(QKeySequence("Ctrl+O"));
    saveAct->setShortcut(QKeySequence("Ctrl+S"));
    saveAsAct->setShortcut(QKeySequence("Ctrl+Shift+S"));
    themeAct->setShortcut(QKeySequence("Ctrl+`"));

    connect(newAct,  &QAction::triggered, this, &XNeoPad_Window::newFile);
    connect(openAct, &QAction::triggered, this, &XNeoPad_Window::openFile);
    connect(saveAct, &QAction::triggered, this, &XNeoPad_Window::saveFile);
    connect(saveAsAct, &QAction::triggered, this, &XNeoPad_Window::saveFileAs);

    connect(themeAct, &QAction::triggered, this, [=]() {
        currentTheme = (currentTheme == "dark") ? "light" : "dark";
        applyTheme();
    });

    // View / editor features
    zoomInAct  = new QAction("Zoom In", this);
    zoomOutAct = new QAction("Zoom Out", this);
    zoomResetAct = new QAction("Reset Zoom", this);
    chooseFontAct = new QAction("Choose Font...", this);
    wrapAct = new QAction("Word Wrap", this);
    wrapAct->setCheckable(true);

    zoomInAct->setShortcut(QKeySequence("Ctrl++"));
    zoomOutAct->setShortcut(QKeySequence("Ctrl+-"));
    zoomResetAct->setShortcut(QKeySequence("Ctrl+0"));
    chooseFontAct->setShortcut(QKeySequence("Ctrl+Shift+F"));
    wrapAct->setShortcut(QKeySequence("Alt+Z"));

    connect(zoomInAct,  &QAction::triggered, this, &XNeoPad_Window::zoomIn);
    connect(zoomOutAct, &QAction::triggered, this, &XNeoPad_Window::zoomOut);
    connect(zoomResetAct, &QAction::triggered, this, &XNeoPad_Window::zoomReset);
    connect(chooseFontAct, &QAction::triggered, this, &XNeoPad_Window::chooseFont);
    connect(wrapAct, &QAction::triggered, this, &XNeoPad_Window::toggleWrap);

    // Find / replace
    findAct = new QAction("Find...", this);
    replaceAct = new QAction("Replace...", this);
    findAct->setShortcut(QKeySequence("Ctrl+F"));
    replaceAct->setShortcut(QKeySequence("Ctrl+H"));

    connect(findAct, &QAction::triggered, this, &XNeoPad_Window::findText);
    connect(replaceAct, &QAction::triggered, this, &XNeoPad_Window::replaceText);

    // Insert time
    insertTimeAct = new QAction("Insert Date & Time", this);
    insertTimeAct->setShortcut(QKeySequence("F5"));
    connect(insertTimeAct, &QAction::triggered, this, &XNeoPad_Window::insertTime);

    // Toggle status bar
    toggleStatusBarAct = new QAction("Show Status Bar", this);
    toggleStatusBarAct->setCheckable(true);
    toggleStatusBarAct->setChecked(true);
    toggleStatusBarAct->setShortcut(QKeySequence("Ctrl+Alt+S"));
    connect(toggleStatusBarAct, &QAction::triggered, this, &XNeoPad_Window::toggleStatusBar);

    // Spell check placeholder
    spellCheckAct = new QAction("Spell Check (placeholder)", this);
    spellCheckAct->setShortcut(QKeySequence("F7"));
    connect(spellCheckAct, &QAction::triggered, this, &XNeoPad_Window::runSpellCheck);
}

void XNeoPad_Window::createMenus()
{
    QMenu *fileMenu = menuBar()->addMenu("File");
    fileMenu->addAction(newAct);
    fileMenu->addAction(openAct);
    fileMenu->addAction(saveAct);
    fileMenu->addAction(saveAsAct);

    QMenu *editMenu = menuBar()->addMenu("Edit");
    editMenu->addAction(findAct);
    editMenu->addAction(replaceAct);
    editMenu->addSeparator();
    editMenu->addAction(insertTimeAct);
    editMenu->addSeparator();
    editMenu->addAction(spellCheckAct);

    QMenu *viewMenu = menuBar()->addMenu("View");
    viewMenu->addAction(themeAct);
    viewMenu->addAction(zoomInAct);
    viewMenu->addAction(zoomOutAct);
    viewMenu->addAction(zoomResetAct);
    viewMenu->addAction(chooseFontAct);
    viewMenu->addAction(wrapAct);
    viewMenu->addSeparator();
    viewMenu->addAction(toggleStatusBarAct);
}

CodeEditor *XNeoPad_Window::currentEditor()
{
    return qobject_cast<CodeEditor*>(tabs->currentWidget());
}

void XNeoPad_Window::addNewTab(const QString &filePath)
{
    auto *editor = new CodeEditor;
    editor->setProperty("filePath", filePath);

    auto *highlighter = new SyntaxHighlighter(editor->document());
    highlighter->setTheme(currentTheme);
    editor->setProperty("highlighter", QVariant::fromValue<void*>(highlighter));

    applyEditorSettings(editor);

    int index = tabs->addTab(editor,
                             filePath.isEmpty() ? "Untitled" : QFileInfo(filePath).fileName());
    tabs->setCurrentIndex(index);

    connect(editor, &QPlainTextEdit::cursorPositionChanged,
            this, &XNeoPad_Window::updateCursorPos);

    if (!filePath.isEmpty())
    {
        QFile file(filePath);
        if (file.open(QIODevice::ReadOnly | QIODevice::Text))
            editor->setPlainText(QString::fromUtf8(file.readAll()));
    }

    updateWindowTitle();
    applyTheme();
}

void XNeoPad_Window::newFile()
{
    addNewTab();
}

void XNeoPad_Window::openFile()
{
    QString filePath = QFileDialog::getOpenFileName(this);
    if (!filePath.isEmpty())
        addNewTab(filePath);
}

void XNeoPad_Window::saveFile()
{
    CodeEditor *editor = currentEditor();
    if (!editor) return;

    QString filePath = editor->property("filePath").toString();
    if (filePath.isEmpty())
    {
        saveFileAs();
        return;
    }

    QFile file(filePath);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream out(&file);
        out << editor->toPlainText();
    }

    int index = tabs->currentIndex();
    tabs->setTabText(index, QFileInfo(filePath).fileName());
    updateWindowTitle();
}

void XNeoPad_Window::saveFileAs()
{
    CodeEditor *editor = currentEditor();
    if (!editor) return;

    QString filePath = QFileDialog::getSaveFileName(this);
    if (filePath.isEmpty()) return;

    editor->setProperty("filePath", filePath);
    saveFile();
}

void XNeoPad_Window::updateCursorPos()
{
    CodeEditor *editor = currentEditor();
    if (!editor) return;

    QTextCursor c = editor->textCursor();
    statusBar()->showMessage(
        QString("Ln %1, Col %2")
            .arg(c.blockNumber() + 1)
            .arg(c.columnNumber() + 1)
        );
}

void XNeoPad_Window::applyEditorSettings(CodeEditor *editor)
{
    editor->setFont(editorFont);

    if (wordWrapEnabled)
        editor->setLineWrapMode(QPlainTextEdit::WidgetWidth);
    else
        editor->setLineWrapMode(QPlainTextEdit::NoWrap);
}

void XNeoPad_Window::applyTheme()
{
    QPalette palette;

    if (currentTheme == "dark")
    {
        palette.setColor(QPalette::Window, QColor("#1e1e1e"));
        palette.setColor(QPalette::Base,   QColor("#1e1e1e"));
        palette.setColor(QPalette::Text,   QColor("#d4d4d4"));
    }
    else
    {
        palette.setColor(QPalette::Window, QColor("#F7F7F7"));
        palette.setColor(QPalette::Base,   QColor("#FFFFFF"));
        palette.setColor(QPalette::Text,   QColor("#000000"));
    }

    qApp->setPalette(palette);

    // Menu bar styling (better contrast)
    menuBar()->setStyleSheet(
        currentTheme == "dark"
            ? "QMenuBar { background-color:#1e1e1e; color:#dcdcdc; }"
              "QMenuBar::item:selected { background-color:#2d2d2d; color:white; }"
              "QMenu { background-color:#252526; color:#dcdcdc; }"
              "QMenu::item:selected { background-color:#094771; color:white; }"
            : "QMenuBar { background-color:#ffffff; color:#000000; }"
              "QMenuBar::item:selected { background-color:#e5f2ff; color:#000000; }"
              "QMenu { background-color:#ffffff; color:#000000; }"
              "QMenu::item:selected { background-color:#cce4ff; color:#000000; }"
        );

    // Tabs
    tabs->setStyleSheet(
        currentTheme == "dark"
            ? "QTabBar::tab { background:#2d2d2d; color:#c8c8c8; padding:6px; }"
              "QTabBar::tab:selected { background:#1e1e1e; color:#ffffff; }"
            : "QTabBar::tab { background:#e8e8e8; color:#333333; padding:6px; }"
              "QTabBar::tab:selected { background:#ffffff; color:#000000; }"
        );

    // Editors
    for (int i = 0; i < tabs->count(); ++i)
    {
        if (auto *editor = qobject_cast<CodeEditor*>(tabs->widget(i)))
        {
            editor->setStyleSheet(
                currentTheme == "dark"
                    ? "background-color:#1e1e1e; color:#d4d4d4; "
                      "selection-background-color:#264F78; "
                      "font-family:'JetBrains Mono'; font-size:14px;"
                    : "background-color:#ffffff; color:#000000; "
                      "selection-background-color:#CDE5FF; "
                      "font-family:'JetBrains Mono'; font-size:14px;"
                );

            if (auto *ptr = editor->property("highlighter").value<void*>())
                reinterpret_cast<SyntaxHighlighter*>(ptr)->setTheme(currentTheme);
        }
    }

    saveSettings();
}

void XNeoPad_Window::zoomIn()
{
    editorFont.setPointSize(editorFont.pointSize() + 1);
    for (int i = 0; i < tabs->count(); ++i)
        if (auto *e = qobject_cast<CodeEditor*>(tabs->widget(i)))
            e->setFont(editorFont);
}

void XNeoPad_Window::zoomOut()
{
    editorFont.setPointSize(qMax(6, editorFont.pointSize() - 1));
    for (int i = 0; i < tabs->count(); ++i)
        if (auto *e = qobject_cast<CodeEditor*>(tabs->widget(i)))
            e->setFont(editorFont);
}

void XNeoPad_Window::zoomReset()
{
    editorFont.setPointSize(14);
    for (int i = 0; i < tabs->count(); ++i)
        if (auto *e = qobject_cast<CodeEditor*>(tabs->widget(i)))
            e->setFont(editorFont);
}

void XNeoPad_Window::chooseFont()
{
    bool ok = false;
    QFont f = QFontDialog::getFont(&ok, editorFont, this, "Choose Editor Font");
    if (ok)
    {
        editorFont = f;
        for (int i = 0; i < tabs->count(); ++i)
            if (auto *e = qobject_cast<CodeEditor*>(tabs->widget(i)))
                e->setFont(editorFont);
    }
}

void XNeoPad_Window::toggleWrap()
{
    wordWrapEnabled = !wordWrapEnabled;
    wrapAct->setChecked(wordWrapEnabled);

    for (int i = 0; i < tabs->count(); ++i)
    {
        if (auto *e = qobject_cast<CodeEditor*>(tabs->widget(i)))
        {
            if (wordWrapEnabled)
                e->setLineWrapMode(QPlainTextEdit::WidgetWidth);
            else
                e->setLineWrapMode(QPlainTextEdit::NoWrap);
        }
    }
}

void XNeoPad_Window::findText()
{
    CodeEditor *editor = currentEditor();
    if (!editor) return;

    bool ok = false;
    QString text = QInputDialog::getText(this, "Find", "Find:",
                                         QLineEdit::Normal, lastSearchText, &ok);
    if (!ok || text.isEmpty())
        return;

    lastSearchText = text;

    QTextDocument::FindFlags flags;
    QTextCursor cursor = editor->document()->find(text, editor->textCursor(), flags);

    if (cursor.isNull())
    {
        // search from top if nothing found
        cursor = editor->document()->find(text, 0, flags);
    }

    if (!cursor.isNull())
        editor->setTextCursor(cursor);
    else
        QMessageBox::information(this, "Find", "Text not found.");
}

void XNeoPad_Window::replaceText()
{
    CodeEditor *editor = currentEditor();
    if (!editor) return;

    bool ok = false;
    QString findStr = QInputDialog::getText(this, "Replace", "Find:",
                                            QLineEdit::Normal, lastSearchText, &ok);
    if (!ok || findStr.isEmpty()) return;

    QString replaceStr = QInputDialog::getText(this, "Replace", "Replace with:",
                                               QLineEdit::Normal, "", &ok);
    if (!ok) return;

    lastSearchText = findStr;

    editor->moveCursor(QTextCursor::Start);
    QTextCursor cursor = editor->document()->find(findStr);

    int count = 0;
    while (!cursor.isNull())
    {
        cursor.insertText(replaceStr);
        count++;
        cursor = editor->document()->find(findStr, cursor);
    }

    QMessageBox::information(this, "Replace",
                             QString("Replaced %1 occurrence(s).").arg(count));
}

void XNeoPad_Window::insertTime()
{
    CodeEditor *editor = currentEditor();
    if (!editor) return;

    QString stamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    editor->insertPlainText(stamp);
}

void XNeoPad_Window::toggleStatusBar()
{
    bool visible = toggleStatusBarAct->isChecked();
    statusBar()->setVisible(visible);
}

void XNeoPad_Window::runSpellCheck()
{
    // Placeholder – here you can hook Hunspell or another library.
    QMessageBox::information(this, "Spell Check",
                             "Spell checking is not implemented yet.\n"
                             "You can integrate Hunspell or another library here.");
}

void XNeoPad_Window::loadSettings()
{
    QSettings s("XNeoPad", "Settings");
    currentTheme = s.value("theme", "dark").toString();
    wordWrapEnabled = s.value("wordWrap", true).toBool();

    int fontSize = s.value("fontSize", 14).toInt();
    QString family = s.value("fontFamily", "JetBrains Mono").toString();
    editorFont = QFont(family, fontSize);

    wrapAct->setChecked(wordWrapEnabled);
}

void XNeoPad_Window::saveSettings()
{
    QSettings s("XNeoPad", "Settings");
    s.setValue("theme", currentTheme);
    s.setValue("wordWrap", wordWrapEnabled);
    s.setValue("fontSize", editorFont.pointSize());
    s.setValue("fontFamily", editorFont.family());
}

void XNeoPad_Window::updateWindowTitle()
{
    CodeEditor *editor = currentEditor();
    QString filePath = editor ? editor->property("filePath").toString() : QString();
    QString name = filePath.isEmpty() ? "Untitled" : QFileInfo(filePath).fileName();
    setWindowTitle(QString("%1 - XNeoPad").arg(name));
}
