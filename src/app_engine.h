#ifndef APP_ENGINE_H
#define APP_ENGINE_H

#include <QObject>
#include <QVector>
#include <QPair>
#include <QString>
#include "backend/LlmWorker.h"

class AppEngine : public QObject
{
    Q_OBJECT
    // Expose the list of filenames to QML so we can draw the "Chips"
    Q_PROPERTY(QStringList attachedFiles READ attachedFiles NOTIFY attachedFilesChanged)
    Q_PROPERTY(bool isGenerating READ isGenerating NOTIFY isGeneratingChanged)

public:
    explicit AppEngine(QObject *parent = nullptr);
    ~AppEngine();

    // 1. Core AI Functions
    Q_INVOKABLE void setModelPath(const QString &path);
    Q_INVOKABLE void sendPrompt(const QString &input);
    Q_INVOKABLE void stopGeneration();

    // 2. New Context Manager Functions
    Q_INVOKABLE void addContextFile(const QString &url); // Called when you pick a file
    Q_INVOKABLE void removeContextFile(int index);       // Called when you click 'X'
    Q_INVOKABLE QString getFileContent(int index);       // Called when you click the chip to view
    Q_INVOKABLE void clearAllContext();

    QStringList attachedFiles() const;
    bool isGenerating() const;

signals:
    void responseReady(QString chunk);
    void isGeneratingChanged();
    void attachedFilesChanged(); // Tells UI to redraw chips

private slots:
    void handleNewToken(QString token);
    void handleFinished();

private:
    LlmWorker *m_worker;
    QThread *m_workerThread;
    bool m_isGenerating;

    // Stores: <FileName, FullContent>
    QVector<QPair<QString, QString>> m_contextFiles;
};

#endif // APP_ENGINE_H