#ifndef LINENUMBERAREA_H
#define LINENUMBERAREA_H

#include <QWidget>
class CodeEditor;   // forward declaration only

class LineNumberArea : public QWidget
{
public:
    explicit LineNumberArea(CodeEditor *editor);

    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    CodeEditor *codeEditor;
};

#endif
