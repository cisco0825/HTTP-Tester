#ifndef HTTPCLIENT_H
#define HTTPCLIENT_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrl>
#include <QUrlQuery>
#include <QTimer>

/**
 * @brief HTTP request result structure
 */
struct HttpResult {
    int statusCode = 0;
    QString statusText;
    QByteArray body;
    QList<QPair<QByteArray, QByteArray>> headers;
    qint64 elapsedMs = 0;
    QString errorString;
    bool success = false;
};

/**
 * @brief The HttpClient class handles HTTP/HTTPS GET and POST requests
 */
class HttpClient : public QObject
{
    Q_OBJECT

public:
    explicit HttpClient(QObject *parent = nullptr);
    ~HttpClient() override;

    /**
     * @brief Send a GET request
     * @param url The target URL
     * @param headers Custom headers as key-value pairs
     * @param params Query parameters
     */
    void sendGet(const QUrl &url,
                 const QList<QPair<QString, QString>> &headers = {},
                 const QList<QPair<QString, QString>> &params = {});

    /**
     * @brief Send a POST request
     * @param url The target URL
     * @param headers Custom headers as key-value pairs
     * @param params Form body parameters
     * @param rawBody Raw body content (used if not empty, overrides params)
     */
    void sendPost(const QUrl &url,
                  const QList<QPair<QString, QString>> &headers = {},
                  const QList<QPair<QString, QString>> &params = {},
                  const QByteArray &rawBody = QByteArray());

    /**
     * @brief Abort the current request
     */
    void abort();

    /**
     * @brief Check if a request is currently in progress
     */
    bool isBusy() const;

signals:
    /**
     * @brief Emitted when a request completes (success or failure)
     */
    void requestFinished(const HttpResult &result);

    /**
     * @brief Emitted to report progress during download
     */
    void progressChanged(qint64 bytesReceived, qint64 bytesTotal);

private slots:
    void onReplyFinished(QNetworkReply *reply);
    void onRequestTimeout();

private:
    QNetworkRequest buildRequest(const QUrl &url,
                                 const QList<QPair<QString, QString>> &headers);

    QNetworkAccessManager *m_manager = nullptr;
    QNetworkReply *m_currentReply = nullptr;
    QTimer *m_timeoutTimer = nullptr;
    int m_timeoutMs = 30000; // 30 seconds default timeout
    qint64 m_startTime = 0;
};

#endif // HTTPCLIENT_H