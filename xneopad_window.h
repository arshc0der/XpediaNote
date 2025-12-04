#ifndef XNEOPAD_WINDOW_H
#define XNEOPAD_WINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QAction>
#include <QSettings>
#include <QFont>

class CodeEditor;
class SyntaxHighlighter;

QT_BEGIN_NAMESPACE
namespace Ui { class XNeoPad_Window; }
QT_END_NAMESPACE

class XNeoPad_Window : public QMainWindow
{
    Q_OBJECT

public:
    XNeoPad_Window(QWidget *parent = nullptr);
    ~XNeoPad_Window();

private:
    Ui::XNeoPad_Window *ui;

    QTabWidget *tabs;
    QString currentTheme = "dark";
    QFont editorFont;
    bool wordWrapEnabled = true;
    QString lastSearchText;

    // File / basic actions
    QAction *newAct;
    QAction *openAct;
    QAction *saveAct;
    QAction *saveAsAct;
    QAction *themeAct;

    // Extra features
    QAction *zoomInAct;
    QAction *zoomOutAct;
    QAction *zoomResetAct;
    QAction *chooseFontAct;
    QAction *wrapAct;
    QAction *findAct;
    QAction *replaceAct;
    QAction *insertTimeAct;
    QAction *toggleStatusBarAct;
    QAction *spellCheckAct;   // placeholder

    void createActions();
    void createMenus();
    void applyTheme();
    void applyEditorSettings(CodeEditor *editor);
    void loadSettings();
    void saveSettings();
    void addNewTab(const QString &filePath = QString());
    CodeEditor *currentEditor();
    void updateCursorPos();
    void updateWindowTitle();

private slots:
    void newFile();
    void openFile();
    void saveFile();
    void saveFileAs();

    // Features
    void zoomIn();
    void zoomOut();
    void zoomReset();
    void chooseFont();
    void toggleWrap();
    void findText();
    void replaceText();
    void insertTime();
    void toggleStatusBar();
    void runSpellCheck(); // placeholder
};

#endif // XNEOPAD_WINDOW_H
