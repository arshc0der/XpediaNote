#include "linenumberarea.h"
#include "codeeditor.h"
#include <QPaintEvent>
#include <QPainter>

LineNumberArea::LineNumberArea(CodeEditor *editor)
    : QWidget(static_cast<QWidget*>(editor)), codeEditor(editor)
{
}

QSize LineNumberArea::sizeHint() const
{
    return QSize(codeEditor->lineNumberAreaWidth(), 0);
}

void LineNumberArea::paintEvent(QPaintEvent *event)
{
    codeEditor->lineNumberAreaPaintEvent(event);
}
