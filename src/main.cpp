#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QDir>
#include <QDebug>
#include "app_engine.h"
#include "ui/SyntaxHighlighter.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    // Register the Highlighter
    qmlRegisterType<SyntaxHighlighterBridge>("CodeWriter", 1, 0, "SyntaxHighlighter");

    // 1. CONFIGURATION
    QString modelName = "qwen2.5-coder-7b-instruct-q4_k_m.gguf";
    QString modelPath = QDir::currentPath() + "/models/" + modelName;

    // Mac Bundle Fallback
    if (!QFile::exists(modelPath)) {
        modelPath = QCoreApplication::applicationDirPath() + "/models/" + modelName;
    }

    if (!QFile::exists(modelPath)) {
        qCritical() << "❌ Error: Model file not found at:" << modelPath;
    } else {
        qDebug() << "✅ Model found at:" << modelPath;
    }

    // 2. BACKEND SETUP
    AppEngine myAppEngine;
    myAppEngine.setModelPath(modelPath);

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("backend", &myAppEngine);

    // 3. UI LOADING
    const QUrl url(QStringLiteral("qrc:/src/ui/Main.qml"));
    
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);

    engine.load(url);

    return app.exec();
}
