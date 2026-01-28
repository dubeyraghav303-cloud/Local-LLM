#include "app_engine.h"
#include <QDebug>
#include <QFile>
#include <QTextStream>
#include <QUrl>
#include <QFileInfo>
#include <QThread> // <--- THIS WAS MISSING

AppEngine::AppEngine(QObject *parent) : QObject(parent), m_isGenerating(false)
{
    m_worker = new LlmWorker();
    m_workerThread = new QThread();
    m_worker->moveToThread(m_workerThread);

    connect(m_workerThread, &QThread::finished, m_worker, &QObject::deleteLater);
    
    // Fix: Lambda syntax for void signal
    connect(this, &AppEngine::responseReady, this, [](QString){}); 

    connect(m_worker, &LlmWorker::newToken, this, &AppEngine::handleNewToken);
    connect(m_worker, &LlmWorker::generationFinished, this, &AppEngine::handleFinished);

    m_workerThread->start();
}

AppEngine::~AppEngine()
{
    m_workerThread->quit();
    m_workerThread->wait();
    delete m_workerThread; 
}

void AppEngine::setModelPath(const QString &path)
{
    qDebug() << "AppEngine received model path:" << path;
    QMetaObject::invokeMethod(m_worker, "loadModel", Qt::QueuedConnection, Q_ARG(QString, path));
}

// ---------------------------------------------------------
// NEW: Context File Logic
// ---------------------------------------------------------

void AppEngine::addContextFile(const QString &rawUrl)
{
    // 1. Clean the path (Qt FileDialog returns "file:///Users/...", we need "/Users/...")
    QUrl url(rawUrl);
    QString path = url.toLocalFile();
    
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Could not open file:" << path;
        return;
    }

    QTextStream in(&file);
    QString content = in.readAll();
    file.close();

    QFileInfo fileInfo(path);
    QString fileName = fileInfo.fileName();

    // 2. Store it
    m_contextFiles.append({fileName, content});
    emit attachedFilesChanged(); // Update UI
}

void AppEngine::removeContextFile(int index)
{
    if (index >= 0 && index < m_contextFiles.size()) {
        m_contextFiles.removeAt(index);
        emit attachedFilesChanged();
    }
}

QString AppEngine::getFileContent(int index)
{
    if (index >= 0 && index < m_contextFiles.size()) {
        return m_contextFiles[index].second;
    }
    return "";
}

void AppEngine::clearAllContext()
{
    m_contextFiles.clear();
    emit attachedFilesChanged();
}

QStringList AppEngine::attachedFiles() const
{
    QStringList names;
    for (const auto &pair : m_contextFiles) {
        names.append(pair.first);
    }
    return names;
}

// ---------------------------------------------------------
// MODIFIED: Inject Context into Prompt
// ---------------------------------------------------------

void AppEngine::sendPrompt(const QString &input)
{
    if (m_isGenerating) return;

    m_isGenerating = true;
    emit isGeneratingChanged();

    // 1. Build the "Mega-Prompt"
    QString finalPrompt;

    // If we have files, format them nicely
    if (!m_contextFiles.isEmpty()) {
        finalPrompt += "Context from attached files:\n";
        for (const auto &pair : m_contextFiles) {
            finalPrompt += "--- BEGIN FILE: " + pair.first + " ---\n";
            finalPrompt += pair.second + "\n";
            finalPrompt += "--- END FILE ---\n\n";
        }
        finalPrompt += "User Question: " + input;
    } else {
        // No files, just normal chat
        finalPrompt = input;
    }

    // 2. Send to Worker
    QMetaObject::invokeMethod(m_worker, "generateResponse", Qt::QueuedConnection, Q_ARG(QString, finalPrompt));
}

void AppEngine::stopGeneration()
{
    QMetaObject::invokeMethod(m_worker, "stop", Qt::DirectConnection);
}

void AppEngine::handleNewToken(QString token)
{
    emit responseReady(token);
}

void AppEngine::handleFinished()
{
    m_isGenerating = false;
    emit isGeneratingChanged();
}

bool AppEngine::isGenerating() const
{
    return m_isGenerating;
}
