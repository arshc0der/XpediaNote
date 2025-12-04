#ifndef SYNTAXHIGHLIGHTER_H
#define SYNTAXHIGHLIGHTER_H

#include <QSyntaxHighlighter>
#include <QTextCharFormat>

class SyntaxHighlighter : public QSyntaxHighlighter
{
    Q_OBJECT

public:
    SyntaxHighlighter(QTextDocument *parent = nullptr);
    void setTheme(const QString &theme);

protected:
    void highlightBlock(const QString &text) override;

private:
    void applyFormats();

    QTextCharFormat keywordFmt;
    QTextCharFormat typeFmt;
    QTextCharFormat stringFmt;
    QTextCharFormat commentFmt;
    QTextCharFormat numberFmt;
    QTextCharFormat functionFmt;
    QTextCharFormat operatorFmt;
    QTextCharFormat tagFmt;
    QTextCharFormat attrFmt;
    QTextCharFormat cssPropertyFmt;
    QTextCharFormat jsKeywordFmt;
    QTextCharFormat braceFmt;

    QString theme = "dark";
};

#endif
