#include "responseviewer.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonParseError>

ResponseViewer::ResponseViewer(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
}

void ResponseViewer::displayResult(const HttpResult &result)
{
    // Status label
    if (result.success) {
        m_statusLabel->setText(
            tr("Status: %1 %2 | Time: %3 ms | Size: %4 bytes")
                .arg(result.statusCode)
                .arg(result.statusText)
                .arg(result.elapsedMs)
                .arg(result.body.size()));
        m_statusLabel->setStyleSheet("color: green; font-weight: bold;");
    } else {
        QString errInfo = result.errorString;
        if (result.statusCode > 0) {
            errInfo = tr("Status: %1 %2 | %3")
                          .arg(result.statusCode)
                          .arg(result.statusText)
                          .arg(result.errorString);
        }
        m_statusLabel->setText(
            tr("Error: %1 | Time: %2 ms")
                .arg(errInfo)
                .arg(result.elapsedMs));
        m_statusLabel->setStyleSheet("color: red; font-weight: bold;");
    }

    // Body - raw
    m_bodyRaw->setPlainText(QString::fromUtf8(result.body));

    // Body - pretty print JSON
    QString pretty = prettyPrintJson(result.body);
    m_bodyPretty->setPlainText(pretty.isEmpty() ? QString::fromUtf8(result.body) : pretty);

    // Headers
    m_headersView->setPlainText(formatHeaders(result.headers));
}

void ResponseViewer::clear()
{
    m_statusLabel->clear();
    m_statusLabel->setStyleSheet("");
    m_bodyRaw->clear();
    m_bodyPretty->clear();
    m_headersView->clear();
}

void ResponseViewer::setStatusMessage(const QString &msg)
{
    m_statusLabel->setText(msg);
    m_statusLabel->setStyleSheet("color: #666; font-style: italic;");
}

QString ResponseViewer::getBodyText() const
{
    return m_bodyRaw->toPlainText();
}

QString ResponseViewer::getHeadersText() const
{
    return m_headersView->toPlainText();
}

void ResponseViewer::setupUI()
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    // Status bar
    m_statusLabel = new QLabel(tr("Ready"), this);
    layout->addWidget(m_statusLabel);

    // Tabs
    m_tabs = new QTabWidget(this);

    m_bodyPretty = new QTextEdit(this);
    m_bodyPretty->setReadOnly(true);
    m_bodyPretty->setFont(QFont("Consolas", 10));
    m_tabs->addTab(m_bodyPretty, tr("Body (Pretty)"));

    m_bodyRaw = new QTextEdit(this);
    m_bodyRaw->setReadOnly(true);
    m_bodyRaw->setFont(QFont("Consolas", 10));
    m_tabs->addTab(m_bodyRaw, tr("Body (Raw)"));

    m_headersView = new QTextEdit(this);
    m_headersView->setReadOnly(true);
    m_headersView->setFont(QFont("Consolas", 10));
    m_tabs->addTab(m_headersView, tr("Headers"));

    layout->addWidget(m_tabs);
}

QString ResponseViewer::prettyPrintJson(const QByteArray &json) const
{
    QJsonParseError error;
    QJsonDocument doc = QJsonDocument::fromJson(json, &error);
    if (error.error != QJsonParseError::NoError) {
        return QString(); // Not valid JSON
    }
    return doc.toJson(QJsonDocument::Indented);
}

QString ResponseViewer::formatHeaders(const QList<QPair<QByteArray, QByteArray>> &headers) const
{
    QString result;
    for (const auto &pair : headers) {
        result += QString::fromUtf8(pair.first)
                  + ": "
                  + QString::fromUtf8(pair.second)
                  + "\n";
    }
    return result.trimmed();
}