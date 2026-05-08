#ifndef RESPONSEVIEWER_H
#define RESPONSEVIEWER_H

#include <QWidget>
#include <QTabWidget>
#include <QTextEdit>
#include <QTableWidget>
#include <QLabel>
#include <QVBoxLayout>
#include "httpclient.h"

/**
 * @brief The ResponseViewer class displays HTTP response data
 *        with tabs for body (raw/pretty) and headers
 */
class ResponseViewer : public QWidget
{
    Q_OBJECT

public:
    explicit ResponseViewer(QWidget *parent = nullptr);
    ~ResponseViewer() override = default;

    /**
     * @brief Display the HTTP result
     */
    void displayResult(const HttpResult &result);

    /**
     * @brief Clear all displayed data
     */
    void clear();

    /**
     * @brief Set a status message (e.g., "Sending...")
     */
    void setStatusMessage(const QString &msg);

    /**
     * @brief Get the current response body as text
     */
    QString getBodyText() const;

    /**
     * @brief Get the current response headers as text
     */
    QString getHeadersText() const;

private:
    void setupUI();
    QString prettyPrintJson(const QByteArray &json) const;
    QString formatHeaders(const QList<QPair<QByteArray, QByteArray>> &headers) const;

    QTabWidget *m_tabs = nullptr;
    QTextEdit *m_bodyRaw = nullptr;
    QTextEdit *m_bodyPretty = nullptr;
    QTextEdit *m_headersView = nullptr;
    QLabel *m_statusLabel = nullptr;
};

#endif // RESPONSEVIEWER_H