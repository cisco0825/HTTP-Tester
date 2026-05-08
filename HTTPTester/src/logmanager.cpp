#include "logmanager.h"
#include <QFileDialog>
#include <QStandardPaths>
#include <QApplication>

LogManager::LogManager(QObject *parent)
    : QObject(parent)
{
    // Create log directory next to the executable
    m_logDir = QDir(QApplication::applicationDirPath() + "/logs");
    if (!m_logDir.exists()) {
        m_logDir.mkpath(".");
    }
}

LogManager::~LogManager()
{
    // Nothing to clean up
}

bool LogManager::saveLog(const QString &method,
                         const QString &url,
                         const QList<QPair<QString, QString>> &params,
                         const QList<QPair<QString, QString>> &headers,
                         const QByteArray &body,
                         const HttpResult &result)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
    QString filename = m_logDir.filePath(QString("log_%1.txt").arg(timestamp));

    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    out << formatLogEntry(method, url, params, headers, body, result);
    file.close();

    return true;
}

bool LogManager::saveToFile(const QString &content, QWidget *parentWidget)
{
    QString filename = QFileDialog::getSaveFileName(
        parentWidget,
        QObject::tr("Save Response"),
        QString(),
        QObject::tr("Text Files (*.txt);;JSON Files (*.json);;All Files (*)"));

    if (filename.isEmpty()) {
        return false;
    }

    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    out << content;
    file.close();

    return true;
}

QString LogManager::logDirectory() const
{
    return m_logDir.absolutePath();
}

QString LogManager::formatLogEntry(const QString &method,
                                   const QString &url,
                                   const QList<QPair<QString, QString>> &params,
                                   const QList<QPair<QString, QString>> &headers,
                                   const QByteArray &body,
                                   const HttpResult &result) const
{
    QString entry;
    QTextStream out(&entry);
    out.setEncoding(QStringConverter::Utf8);

    out << "========================================\n";
    out << "HTTPTester Log Entry\n";
    out << "========================================\n";
    out << "Timestamp: " << QDateTime::currentDateTime().toString(Qt::ISODate) << "\n";
    out << "Method:    " << method << "\n";
    out << "URL:       " << url << "\n";

    if (!params.isEmpty()) {
        out << "\n--- Request Parameters ---\n";
        for (const auto &pair : params) {
            out << "  " << pair.first << " = " << pair.second << "\n";
        }
    }

    if (!headers.isEmpty()) {
        out << "\n--- Request Headers ---\n";
        for (const auto &pair : headers) {
            out << "  " << pair.first << ": " << pair.second << "\n";
        }
    }

    if (!body.isEmpty()) {
        out << "\n--- Request Body ---\n";
        out << QString::fromUtf8(body) << "\n";
    }

    out << "\n--- Response ---\n";
    out << "Status Code: " << result.statusCode << " " << result.statusText << "\n";
    out << "Elapsed:     " << result.elapsedMs << " ms\n";
    out << "Success:     " << (result.success ? "Yes" : "No") << "\n";

    if (!result.errorString.isEmpty()) {
        out << "Error:       " << result.errorString << "\n";
    }

    if (!result.headers.isEmpty()) {
        out << "\n--- Response Headers ---\n";
        for (const auto &pair : result.headers) {
            out << "  " << QString::fromUtf8(pair.first)
                << ": " << QString::fromUtf8(pair.second) << "\n";
        }
    }

    if (!result.body.isEmpty()) {
        out << "\n--- Response Body ---\n";
        out << QString::fromUtf8(result.body) << "\n";
    }

    out << "========================================\n\n";

    return entry;
}