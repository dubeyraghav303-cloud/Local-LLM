#ifndef LLMWORKER_H
#define LLMWORKER_H

#include <QObject>
#include <QString>
#include <QDebug>
#include "LlmWrapper.h"

class LlmWorker : public QObject
{
    Q_OBJECT

public:
    explicit LlmWorker(QObject *parent = nullptr);
    ~LlmWorker();

public slots:
    // Call this once at startup to load the heavy GGUF file
    void loadModel(const QString &modelPath);

    // Call this when the user hits "Send"
    void generateResponse(const QString &prompt);

    // Call this to stop generation immediately
    void stop();

signals:
    // Emitted when the model is successfully loaded
    void modelLoaded(bool success);

    // Emitted every time a new word/token is generated (Streaming)
    void newToken(QString token);

    // Emitted when the entire response is done
    void generationFinished();

private:
    LlmWrapper m_llm;
    bool m_isModelLoaded = false;
};

#endif // LLMWORKER_H
