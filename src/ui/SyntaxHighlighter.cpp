#include "SyntaxHighlighter.h"
#include <QTextDocument>

CodeHighlighter::CodeHighlighter(QTextDocument *parent)
    : QSyntaxHighlighter(parent)
{
    HighlightingRule rule;

    // Keywords (Purple)
    keywordFormat.setForeground(QColor("#C586C0"));
    keywordFormat.setFontWeight(QFont::Bold);
    QStringList keywordPatterns;
    keywordPatterns << "\\bclass\\b" << "\\bconst\\b" << "\\benum\\b" << "\\bexplicit\\b"
                    << "\\bint\\b" << "\\bvoid\\b" << "\\bif\\b" << "\\belse\\b"
                    << "\\bfor\\b" << "\\bwhile\\b" << "\\breturn\\b" << "\\bpublic\\b"
                    << "\\bprivate\\b" << "\\bdef\\b" << "\\bimport\\b" << "\\bprint\\b";

    for (const QString &pattern : keywordPatterns) {
        rule.pattern = QRegularExpression(pattern);
        rule.format = keywordFormat;
        highlightingRules.append(rule);
    }

    // Strings (Orange)
    quotationFormat.setForeground(QColor("#CE9178"));
    rule.pattern = QRegularExpression("\".*\"");
    rule.format = quotationFormat;
    highlightingRules.append(rule);

    // Comments (Green)
    commentFormat.setForeground(QColor("#6A9955"));
    rule.pattern = QRegularExpression("//[^\n]*");
    rule.format = commentFormat;
    highlightingRules.append(rule);
}

void CodeHighlighter::highlightBlock(const QString &text)
{
    int currentState = previousBlockState();
    if (currentState == -1) currentState = 0;

    if (text.trimmed().startsWith("```")) {
        setCurrentBlockState(currentState == 0 ? 1 : 0);
        return;
    }

    setCurrentBlockState(currentState);

    if (currentState == 1) { 
        for (const HighlightingRule &rule : highlightingRules) {
            QRegularExpressionMatchIterator matchIterator = rule.pattern.globalMatch(text);
            while (matchIterator.hasNext()) {
                QRegularExpressionMatch match = matchIterator.next();
                setFormat(match.capturedStart(), match.capturedLength(), rule.format);
            }
        }
    }
}

SyntaxHighlighterBridge::SyntaxHighlighterBridge(QObject *parent)
    : QObject(parent), m_textDocument(nullptr), m_highlighter(nullptr) {}

QQuickTextDocument *SyntaxHighlighterBridge::textDocument() const { return m_textDocument; }

void SyntaxHighlighterBridge::setTextDocument(QQuickTextDocument *textDocument)
{
    if (textDocument == m_textDocument) return;
    m_textDocument = textDocument;
    if (m_textDocument) {
        m_highlighter = new CodeHighlighter(m_textDocument->textDocument());
    }
    emit textDocumentChanged();
}