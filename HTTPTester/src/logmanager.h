#ifndef LOGMANAGER_H
#define LOGMANAGER_H

#include <QObject>
#include <QString>
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include "httpclient.h"

/**
 * @brief The LogManager class handles saving request/response logs to files
 */
class LogManager : public QObject
{
    Q_OBJECT

public:
    explicit LogManager(QObject *parent = nullptr);
    ~LogManager() override;

    /**
     * @brief Save a complete request/response log entry
     * @param method HTTP method (GET, POST)
     * @param url Request URL
     * @param params Request parameters
     * @param headers Request headers
     * @param body Request body (for POST)
     * @param result Response result
     * @return true if saved successfully
     */
    bool saveLog(const QString &method,
                 const QString &url,
                 const QList<QPair<QString, QString>> &params,
                 const QList<QPair<QString, QString>> &headers,
                 const QByteArray &body,
                 const HttpResult &result);

    /**
     * @brief Save response body to a file
     * @param content The content to save
     * @param parentWidget Parent widget for the file dialog
     * @return true if saved successfully
     */
    static bool saveToFile(const QString &content, QWidget *parentWidget = nullptr);

    /**
     * @brief Get the log directory path
     */
    QString logDirectory() const;

private:
    QString formatLogEntry(const QString &method,
                           const QString &url,
                           const QList<QPair<QString, QString>> &params,
                           const QList<QPair<QString, QString>> &headers,
                           const QByteArray &body,
                           const HttpResult &result) const;

    QDir m_logDir;
};

#endif // LOGMANAGER_H