#ifndef SYNTAXHIGHLIGHTER_H
#define SYNTAXHIGHLIGHTER_H

#include <QSyntaxHighlighter>
#include <QRegularExpression>
#include <QQuickTextDocument>

class CodeHighlighter : public QSyntaxHighlighter
{
    Q_OBJECT
public:
    CodeHighlighter(QTextDocument *parent = nullptr);
protected:
    void highlightBlock(const QString &text) override;
private:
    struct HighlightingRule {
        QRegularExpression pattern;
        QTextCharFormat format;
    };
    QVector<HighlightingRule> highlightingRules;
    QTextCharFormat keywordFormat, quotationFormat, commentFormat;
};

class SyntaxHighlighterBridge : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QQuickTextDocument* textDocument READ textDocument WRITE setTextDocument NOTIFY textDocumentChanged)
public:
    explicit SyntaxHighlighterBridge(QObject *parent = nullptr);
    QQuickTextDocument *textDocument() const;
    void setTextDocument(QQuickTextDocument *textDocument);
signals:
    void textDocumentChanged();
private:
    QQuickTextDocument *m_textDocument;
    CodeHighlighter *m_highlighter;
};

#endif