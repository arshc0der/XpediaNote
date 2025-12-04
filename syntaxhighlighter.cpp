#include "syntaxhighlighter.h"
#include <QRegularExpression>

SyntaxHighlighter::SyntaxHighlighter(QTextDocument *parent)
    : QSyntaxHighlighter(parent)
{
    applyFormats();
}

void SyntaxHighlighter::setTheme(const QString &t)
{
    theme = t;
    applyFormats();
    rehighlight();
}

void SyntaxHighlighter::applyFormats()
{
    auto set = [&](QTextCharFormat &fmt, QString color) {
        fmt.setForeground(QColor(color));
    };

    if (theme == "dark") {
        set(keywordFmt,     "#569CD6");
        set(typeFmt,        "#4EC9B0");
        set(stringFmt,      "#CE9178");
        set(commentFmt,     "#6A9955");
        set(numberFmt,      "#B5CEA8");
        set(functionFmt,    "#DCDCAA");
        set(operatorFmt,    "#D4D4D4");
        set(tagFmt,         "#E06C75");
        set(attrFmt,        "#D19A66");
        set(cssPropertyFmt, "#9CDCFE");
        set(jsKeywordFmt,   "#C586C0");
        set(braceFmt,       "#FFD700");
    }
    else {
        set(keywordFmt,     "#005CC5");
        set(typeFmt,        "#0366D6");
        set(stringFmt,      "#CF222E");
        set(commentFmt,     "#6A737D");
        set(numberFmt,      "#0550AE");
        set(functionFmt,    "#795C1F");
        set(operatorFmt,    "#24292F");
        set(tagFmt,         "#B31D28");
        set(attrFmt,        "#6F42C1");
        set(cssPropertyFmt, "#0A3069");
        set(jsKeywordFmt,   "#4D2D95");
        set(braceFmt,       "#C18401");
    }
}

void SyntaxHighlighter::highlightBlock(const QString &text)
{
    auto applyRegex = [&](const QRegularExpression &rx, const QTextCharFormat &fmt){
        auto it = rx.globalMatch(text);
        while (it.hasNext()) {
            auto m = it.next();
            setFormat(m.capturedStart(), m.capturedLength(), fmt);
        }
    };

    // C/C++ / JS / Python / general keywords
    applyRegex(QRegularExpression("\\b(class|struct|return|if|else|for|while|switch|case|break|continue|try|catch|throw|new|delete|import|export|from|def|self|None|True|False)\\b"), keywordFmt);

    // Types
    applyRegex(QRegularExpression("\\b(int|float|double|char|long|short|unsigned|bool|string|auto|var|let|const)\\b"), typeFmt);

    // Functions
    applyRegex(QRegularExpression("\\b([A-Za-z_][A-Za-z0-9_]*)(?=\\()"), functionFmt);

    // Strings
    applyRegex(QRegularExpression("\".*?\"|'.*?'"), stringFmt);

    // Numbers
    applyRegex(QRegularExpression("\\b[0-9]+\\b"), numberFmt);

    // Comments
    applyRegex(QRegularExpression("//.*|/\\*.*\\*/|#.*|<!--.*-->"), commentFmt);

    // Operators
    applyRegex(QRegularExpression("[\\+\\-\\*/\\=<>!]+"), operatorFmt);

    // HTML tags
    applyRegex(QRegularExpression("<\\/?\\w+[^>]*>"), tagFmt);

    // HTML attributes
    applyRegex(QRegularExpression("\\b\\w+(?=\\=)"), attrFmt);

    // CSS property names
    applyRegex(QRegularExpression("\\b\\w+(?=:)"), cssPropertyFmt);

    // JavaScript keywords inside <script>
    applyRegex(QRegularExpression("\\b(async|await|function|class|try|catch|this|super)\\b"), jsKeywordFmt);

    // Highlight braces
    applyRegex(QRegularExpression("[\\{\\}\\(\\)\\[\\]]"), braceFmt);
}
