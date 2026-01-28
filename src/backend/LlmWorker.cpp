#include "LlmWorker.h"

LlmWorker::LlmWorker(QObject *parent) : QObject(parent)
{
    // Constructor is empty because initialization happens in loadModel
}

LlmWorker::~LlmWorker()
{
    // The LlmWrapper destructor handles cleanup automatically
}

void LlmWorker::loadModel(const QString &modelPath)
{
    // Convert QString to std::string for the wrapper
    LlmConfig config;
    config.modelPath = modelPath.toStdString();
    config.contextSize = 2048; // Can increase if you have more RAM
    config.n_gpu_layers = 99;  // Try to use GPU

    qDebug() << "Loading model from:" << modelPath;
    
    // This blocks the background thread (not the UI thread)
    bool success = m_llm.loadModel(config);
    
    m_isModelLoaded = success;
    
    // Tell the UI we are ready
    emit modelLoaded(success);
}

void LlmWorker::generateResponse(const QString &prompt)
{
    if (!m_isModelLoaded) {
        emit newToken("Error: Model not loaded yet.");
        emit generationFinished();
        return;
    }

    qDebug() << "Generating response for:" << prompt;

    // The Magic Callback:
    // We pass a C++ lambda to the wrapper. Every time the AI finds a token,
    // this lambda runs and emits a Qt Signal.
    auto callback = [this](const std::string &token) {
        // Convert std::string back to QString
        emit newToken(QString::fromStdString(token));
    };

    // This function will run for seconds/minutes
    m_llm.generate(prompt.toStdString(), callback);

    // When generate returns, we are done
    emit generationFinished();
}

void LlmWorker::stop()
{
    m_llm.stop();
}
