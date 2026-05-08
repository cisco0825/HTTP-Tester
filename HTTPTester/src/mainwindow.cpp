#include "mainwindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <QDesktopServices>
#include <QUrl>
#include <QApplication>
#include <QFileInfo>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_httpClient(new HttpClient(this))
    , m_logManager(new LogManager(this))
{
    setupUI();
    setupMenuBar();
    setupStatusBar();
    connectSignals();

    setWindowTitle(tr("HTTPTester - HTTP/HTTPS Debug Tool"));
    resize(1000, 700);
}

MainWindow::~MainWindow()
{
    // Qt handles child object cleanup
}

void MainWindow::sendRequest()
{
    QString urlStr = m_urlEdit->text().trimmed();
    if (urlStr.isEmpty()) {
        QMessageBox::warning(this, tr("Warning"), tr("Please enter a URL."));
        return;
    }

    // Auto-add scheme if missing
    if (!urlStr.startsWith("http://", Qt::CaseInsensitive)
        && !urlStr.startsWith("https://", Qt::CaseInsensitive)) {
        urlStr = "http://" + urlStr;
        m_urlEdit->setText(urlStr);
    }

    QUrl url(urlStr);
    if (!url.isValid()) {
        QMessageBox::warning(this, tr("Warning"), tr("Invalid URL: %1").arg(urlStr));
        return;
    }

    QString method = m_methodCombo->currentText();
    auto headers = m_headerEditor->getParams();

    // Store for logging
    m_lastMethod = method;
    m_lastUrl = urlStr;
    m_lastHeaders = headers;
    m_lastParams.clear();
    m_lastBody.clear();

    setRequestInProgress(true);
    m_responseViewer->setStatusMessage(tr("Sending %1 request to %2...").arg(method, urlStr));

    if (method == "GET") {
        auto params = m_paramEditor->getParams();
        m_lastParams = params;
        m_httpClient->sendGet(url, headers, params);
    } else if (method == "POST") {
        // Check body type tab index
        if (m_bodyTypeTabs && m_bodyTypeTabs->currentIndex() == 0) {
            // Raw body
            QByteArray body = m_bodyEditor->toPlainText().toUtf8();
            m_lastBody = body;
            m_httpClient->sendPost(url, headers, {}, body);
        } else {
            // Form body
            auto formParams = m_formParamEditor->getParams();
            m_lastParams = formParams;
            m_httpClient->sendPost(url, headers, formParams);
        }
    }
}

void MainWindow::onRequestFinished(const HttpResult &result)
{
    m_lastResult = result;
    m_responseViewer->displayResult(result);
    setRequestInProgress(false);

    // Auto-save log
    m_logManager->saveLog(m_lastMethod, m_lastUrl, m_lastParams,
                          m_lastHeaders, m_lastBody, result);

    statusBar()->showMessage(
        result.success
            ? tr("Request completed - %1 %2 (%3 ms)")
                  .arg(result.statusCode)
                  .arg(result.statusText)
                  .arg(result.elapsedMs)
            : tr("Request failed: %1").arg(result.errorString),
        5000);
}

void MainWindow::onMethodChanged(int index)
{
    Q_UNUSED(index);
    QString method = m_methodCombo->currentText();
    // Show/hide request body tab for POST
    if (m_bodyEditor) {
        m_requestTabs->setTabEnabled(1, method == "POST");
        if (method != "POST") {
            m_requestTabs->setCurrentIndex(0);
        }
    }
}

void MainWindow::saveResponseToFile()
{
    QString content = m_responseViewer->getBodyText();
    if (content.isEmpty()) {
        QMessageBox::information(this, tr("Info"), tr("No response data to save."));
        return;
    }
    if (LogManager::saveToFile(content, this)) {
        statusBar()->showMessage(tr("Response saved successfully."), 3000);
    }
}

void MainWindow::saveLogEntry()
{
    if (m_lastUrl.isEmpty()) {
        QMessageBox::information(this, tr("Info"), tr("No request has been made yet."));
        return;
    }
    if (m_logManager->saveLog(m_lastMethod, m_lastUrl, m_lastParams,
                              m_lastHeaders, m_lastBody, m_lastResult)) {
        statusBar()->showMessage(
            tr("Log saved to: %1").arg(m_logManager->logDirectory()), 3000);
    } else {
        QMessageBox::warning(this, tr("Error"), tr("Failed to save log."));
    }
}

void MainWindow::clearAll()
{
    m_urlEdit->clear();
    m_paramEditor->clear();
    m_headerEditor->clear();
    if (m_bodyEditor) {
        m_bodyEditor->clear();
    }
    if (m_formParamEditor) {
        m_formParamEditor->clear();
    }
    m_responseViewer->clear();
    m_methodCombo->setCurrentIndex(0);
    m_lastMethod.clear();
    m_lastUrl.clear();
    m_lastParams.clear();
    m_lastHeaders.clear();
    m_lastBody.clear();
    statusBar()->showMessage(tr("Cleared."), 2000);
}

void MainWindow::openLogDirectory()
{
    QString logDir = m_logManager->logDirectory();
    QDesktopServices::openUrl(QUrl::fromLocalFile(logDir));
}

void MainWindow::showAbout()
{
    QMessageBox::about(this, tr("About HTTPTester"),
        tr("<h3>HTTPTester v1.0</h3>"
           "<p>A cross-platform HTTP/HTTPS debug tool built with Qt Widgets.</p>"
           "<p>Features:</p>"
           "<ul>"
           "<li>GET / POST request support</li>"
           "<li>Custom headers and parameters</li>"
           "<li>JSON body editor with pretty print</li>"
           "<li>Response viewer with headers</li>"
           "<li>Automatic log saving</li>"
           "</ul>"
           "<p>Licensed under MIT License.</p>"));
}

void MainWindow::setupUI()
{
    auto *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    auto *mainLayout = new QVBoxLayout(centralWidget);

    // === Top bar: URL + Method + Send ===
    auto *topLayout = new QHBoxLayout();
    m_methodCombo = new QComboBox(this);
    m_methodCombo->addItems({"GET", "POST"});
    m_methodCombo->setFixedWidth(80);
    topLayout->addWidget(m_methodCombo);

    m_urlEdit = new QLineEdit(this);
    m_urlEdit->setPlaceholderText(tr("Enter URL, e.g. https://httpbin.org/get"));
    topLayout->addWidget(m_urlEdit, 1);

    m_sendBtn = new QPushButton(tr("Send"), this);
    m_sendBtn->setFixedWidth(80);
    m_sendBtn->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; font-weight: bold; padding: 6px; }"
                              "QPushButton:hover { background-color: #45a049; }"
                              "QPushButton:disabled { background-color: #ccc; }");
    topLayout->addWidget(m_sendBtn);

    m_abortBtn = new QPushButton(tr("Abort"), this);
    m_abortBtn->setFixedWidth(80);
    m_abortBtn->setEnabled(false);
    topLayout->addWidget(m_abortBtn);

    mainLayout->addLayout(topLayout);

    // === Main splitter: request (top) + response (bottom) ===
    auto *splitter = new QSplitter(Qt::Vertical, this);

    // --- Request section ---
    auto *requestGroup = new QGroupBox(tr("Request"), this);
    auto *requestLayout = new QVBoxLayout(requestGroup);

    m_requestTabs = new QTabWidget(this);

    // Tab 1: Query Params
    m_paramEditor = new ParamEditor(this);
    m_requestTabs->addTab(m_paramEditor, tr("Query Params"));

    // Tab 2: Body (only for POST)
    auto *bodyWidget = new QWidget(this);
    auto *bodyLayout = new QVBoxLayout(bodyWidget);
    bodyLayout->setContentsMargins(0, 0, 0, 0);

    m_bodyTypeTabs = new QTabWidget(this);

    // Raw body
    m_bodyEditor = new QTextEdit(this);
    m_bodyEditor->setPlaceholderText(tr("Enter raw body content (JSON, XML, etc.)"));
    m_bodyEditor->setFont(QFont("Consolas", 10));
    m_bodyTypeTabs->addTab(m_bodyEditor, tr("Raw Body"));

    // Form body
    m_formParamEditor = new ParamEditor(this);
    m_bodyTypeTabs->addTab(m_formParamEditor, tr("Form Body"));

    bodyLayout->addWidget(m_bodyTypeTabs);
    m_requestTabs->addTab(bodyWidget, tr("Body"));
    m_requestTabs->setTabEnabled(1, false); // Disabled for GET

    // Tab 3: Headers
    m_headerEditor = new ParamEditor(this);
    m_requestTabs->addTab(m_headerEditor, tr("Headers"));

    requestLayout->addWidget(m_requestTabs);
    splitter->addWidget(requestGroup);

    // --- Response section ---
    auto *responseGroup = new QGroupBox(tr("Response"), this);
    auto *responseLayout = new QVBoxLayout(responseGroup);
    m_responseViewer = new ResponseViewer(this);
    responseLayout->addWidget(m_responseViewer);
    splitter->addWidget(responseGroup);

    // Set splitter proportions
    splitter->setStretchFactor(0, 2);
    splitter->setStretchFactor(1, 3);

    mainLayout->addWidget(splitter, 1);
}

void MainWindow::setupMenuBar()
{
    // File menu
    QMenu *fileMenu = menuBar()->addMenu(tr("File"));

    m_actSaveResponse = new QAction(tr("Save Response to File..."), this);
    m_actSaveResponse->setShortcut(QKeySequence("Ctrl+S"));
    fileMenu->addAction(m_actSaveResponse);

    m_actSaveLog = new QAction(tr("Save Log Entry..."), this);
    m_actSaveLog->setShortcut(QKeySequence("Ctrl+L"));
    fileMenu->addAction(m_actSaveLog);

    fileMenu->addSeparator();

    m_actOpenLogs = new QAction(tr("Open Log Directory"), this);
    fileMenu->addAction(m_actOpenLogs);

    fileMenu->addSeparator();

    QAction *actQuit = new QAction(tr("Quit"), this);
    actQuit->setShortcut(QKeySequence("Ctrl+Q"));
    connect(actQuit, &QAction::triggered, this, &QWidget::close);
    fileMenu->addAction(actQuit);

    // Edit menu
    QMenu *editMenu = menuBar()->addMenu(tr("Edit"));

    m_actClear = new QAction(tr("Clear All"), this);
    m_actClear->setShortcut(QKeySequence("Ctrl+Shift+C"));
    editMenu->addAction(m_actClear);

    // Help menu
    QMenu *helpMenu = menuBar()->addMenu(tr("Help"));

    QAction *actAbout = new QAction(tr("About"), this);
    connect(actAbout, &QAction::triggered, this, &MainWindow::showAbout);
    helpMenu->addAction(actAbout);

    QAction *actAboutQt = new QAction(tr("About Qt"), this);
    connect(actAboutQt, &QAction::triggered, qApp, &QApplication::aboutQt);
    helpMenu->addAction(actAboutQt);
}

void MainWindow::setupStatusBar()
{
    statusBar()->showMessage(tr("Ready"));
}

void MainWindow::connectSignals()
{
    // Send button
    connect(m_sendBtn, &QPushButton::clicked, this, &MainWindow::sendRequest);
    // Enter key in URL field
    connect(m_urlEdit, &QLineEdit::returnPressed, this, &MainWindow::sendRequest);
    // Abort button
    connect(m_abortBtn, &QPushButton::clicked, m_httpClient, &HttpClient::abort);
    // Method change
    connect(m_methodCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onMethodChanged);
    // HTTP client finished
    connect(m_httpClient, &HttpClient::requestFinished,
            this, &MainWindow::onRequestFinished);
    // Menu actions
    connect(m_actSaveResponse, &QAction::triggered, this, &MainWindow::saveResponseToFile);
    connect(m_actSaveLog, &QAction::triggered, this, &MainWindow::saveLogEntry);
    connect(m_actClear, &QAction::triggered, this, &MainWindow::clearAll);
    connect(m_actOpenLogs, &QAction::triggered, this, &MainWindow::openLogDirectory);
}

void MainWindow::setRequestInProgress(bool inProgress)
{
    m_sendBtn->setEnabled(!inProgress);
    m_abortBtn->setEnabled(inProgress);
    m_urlEdit->setEnabled(!inProgress);
    m_methodCombo->setEnabled(!inProgress);
}