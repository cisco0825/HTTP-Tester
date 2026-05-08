#ifndef PARAMEDITOR_H
#define PARAMEDITOR_H

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>

/**
 * @brief The ParamEditor class provides a table-based editor for key-value pairs
 */
class ParamEditor : public QWidget
{
    Q_OBJECT

public:
    explicit ParamEditor(QWidget *parent = nullptr);
    ~ParamEditor() override = default;

    /**
     * @brief Get all key-value pairs from the editor
     */
    QList<QPair<QString, QString>> getParams() const;

    /**
     * @brief Set params in the editor
     */
    void setParams(const QList<QPair<QString, QString>> &params);

    /**
     * @brief Clear all parameters
     */
    void clear();

signals:
    /**
     * @brief Emitted when params change
     */
    void paramsChanged();

private slots:
    void addRow();
    void removeRow();

private:
    void setupUI();
    void connectSignals();

    QTableWidget *m_table = nullptr;
    QPushButton *m_btnAdd = nullptr;
    QPushButton *m_btnRemove = nullptr;
};

#endif // PARAMEDITOR_H