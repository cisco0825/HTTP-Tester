#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QTextEdit>
#include <QTabWidget>
#include <QLabel>
#include <QSplitter>
#include <QCheckBox>
#include <QAction>
#include <QMenu>
#include <QMenuBar>
#include <QStatusBar>

#include "httpclient.h"
#include "parameditor.h"
#include "responseviewer.h"
#include "logmanager.h"

/**
 * @brief The MainWindow class is the main application window
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void sendRequest();
    void onRequestFinished(const HttpResult &result);
    void onMethodChanged(int index);
    void saveResponseToFile();
    void saveLogEntry();
    void clearAll();
    void openLogDirectory();
    void showAbout();

private:
    void setupUI();
    void setupMenuBar();
    void setupStatusBar();
    void connectSignals();
    void setRequestInProgress(bool inProgress);

    // HTTP client
    HttpClient *m_httpClient = nullptr;
    LogManager *m_logManager = nullptr;

    // Last request data (for logging)
    QString m_lastMethod;
    QString m_lastUrl;
    QList<QPair<QString, QString>> m_lastParams;
    QList<QPair<QString, QString>> m_lastHeaders;
    QByteArray m_lastBody;
    HttpResult m_lastResult;

    // UI elements
    QLineEdit *m_urlEdit = nullptr;
    QComboBox *m_methodCombo = nullptr;
    QPushButton *m_sendBtn = nullptr;
    QPushButton *m_abortBtn = nullptr;

    // Request body editor (for POST)
    QTabWidget *m_requestTabs = nullptr;
    ParamEditor *m_paramEditor = nullptr;
    ParamEditor *m_headerEditor = nullptr;
    QTextEdit *m_bodyEditor = nullptr;
    QTabWidget *m_bodyTypeTabs = nullptr;
    QWidget *m_formBodyWidget = nullptr;
    ParamEditor *m_formParamEditor = nullptr;

    // Response
    ResponseViewer *m_responseViewer = nullptr;

    // Menu actions
    QAction *m_actSaveResponse = nullptr;
    QAction *m_actSaveLog = nullptr;
    QAction *m_actClear = nullptr;
    QAction *m_actOpenLogs = nullptr;
};

#endif // MAINWINDOW_H