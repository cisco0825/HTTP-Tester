#include "httpclient.h"
#include <QElapsedTimer>

HttpClient::HttpClient(QObject *parent)
    : QObject(parent)
    , m_manager(new QNetworkAccessManager(this))
    , m_timeoutTimer(new QTimer(this))
{
    m_timeoutTimer->setSingleShot(true);
    connect(m_timeoutTimer, &QTimer::timeout, this, &HttpClient::onRequestTimeout);
    connect(m_manager, &QNetworkAccessManager::finished,
            this, &HttpClient::onReplyFinished);
}

HttpClient::~HttpClient()
{
    abort();
}

void HttpClient::sendGet(const QUrl &url,
                         const QList<QPair<QString, QString>> &headers,
                         const QList<QPair<QString, QString>> &params)
{
    if (isBusy()) {
        abort();
    }

    QUrl requestUrl = url;
    if (!params.isEmpty()) {
        QUrlQuery query;
        for (const auto &pair : params) {
            query.addQueryItem(pair.first, pair.second);
        }
        requestUrl.setQuery(query);
    }

    QNetworkRequest request = buildRequest(requestUrl, headers);
    m_startTime = QDateTime::currentMSecsSinceEpoch();
    m_currentReply = m_manager->get(request);
    m_timeoutTimer->start(m_timeoutMs);
}

void HttpClient::sendPost(const QUrl &url,
                          const QList<QPair<QString, QString>> &headers,
                          const QList<QPair<QString, QString>> &params,
                          const QByteArray &rawBody)
{
    if (isBusy()) {
        abort();
    }

    QNetworkRequest request = buildRequest(url, headers);

    QByteArray body;
    if (!rawBody.isEmpty()) {
        body = rawBody;
        // If no content-type header was set, default to application/json
        bool hasContentType = false;
        for (const auto &h : headers) {
            if (h.first.toLower() == "content-type") {
                hasContentType = true;
                break;
            }
        }
        if (!hasContentType) {
            request.setHeader(QNetworkRequest::ContentTypeHeader,
                              "application/json");
        }
    } else if (!params.isEmpty()) {
        QUrlQuery query;
        for (const auto &pair : params) {
            query.addQueryItem(pair.first, pair.second);
        }
        body = query.toString(QUrl::FullyEncoded).toUtf8();
        request.setHeader(QNetworkRequest::ContentTypeHeader,
                          "application/x-www-form-urlencoded");
    }

    m_startTime = QDateTime::currentMSecsSinceEpoch();
    m_currentReply = m_manager->post(request, body);
    m_timeoutTimer->start(m_timeoutMs);
}

void HttpClient::abort()
{
    m_timeoutTimer->stop();
    if (m_currentReply) {
        m_currentReply->abort();
        m_currentReply->deleteLater();
        m_currentReply = nullptr;
    }
}

bool HttpClient::isBusy() const
{
    return m_currentReply != nullptr;
}

void HttpClient::onReplyFinished(QNetworkReply *reply)
{
    m_timeoutTimer->stop();

    if (!reply) {
        return;
    }

    // Prevent double-delete if abort was called
    if (reply != m_currentReply) {
        reply->deleteLater();
        return;
    }

    HttpResult result;
    result.elapsedMs = QDateTime::currentMSecsSinceEpoch() - m_startTime;
    result.statusCode = reply->attribute(
        QNetworkRequest::HttpStatusCodeAttribute).toInt();
    result.statusText = reply->attribute(
        QNetworkRequest::HttpReasonPhraseAttribute).toString();

    // Read response headers
    const auto headerPairs = reply->rawHeaderPairs();
    for (const auto &pair : headerPairs) {
        result.headers.append({pair.first, pair.second});
    }

    if (reply->error() == QNetworkReply::NoError) {
        result.body = reply->readAll();
        result.success = true;
    } else if (reply->error() == QNetworkReply::OperationCanceledError) {
        result.errorString = tr("Request aborted (timeout or user cancel)");
        result.success = false;
    } else {
        result.body = reply->readAll();
        result.errorString = reply->errorString();
        result.success = false;
    }

    m_currentReply = nullptr;
    reply->deleteLater();

    emit requestFinished(result);
}

void HttpClient::onRequestTimeout()
{
    if (m_currentReply) {
        m_currentReply->abort();
    }
}

QNetworkRequest HttpClient::buildRequest(const QUrl &url,
                                         const QList<QPair<QString, QString>> &headers)
{
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader,
                      "HTTPTester/1.0");

    for (const auto &pair : headers) {
        if (!pair.first.isEmpty()) {
            request.setRawHeader(pair.first.toUtf8(), pair.second.toUtf8());
        }
    }

    return request;
}