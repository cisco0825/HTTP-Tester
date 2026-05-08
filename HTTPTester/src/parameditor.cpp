#include "parameditor.h"
#include <QHeaderView>
#include <QTableWidgetItem>

ParamEditor::ParamEditor(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
    connectSignals();
    // Start with one empty row
    addRow();
}

QList<QPair<QString, QString>> ParamEditor::getParams() const
{
    QList<QPair<QString, QString>> params;
    for (int i = 0; i < m_table->rowCount(); ++i) {
        auto *keyItem = m_table->item(i, 0);
        auto *valItem = m_table->item(i, 1);
        QString key = keyItem ? keyItem->text().trimmed() : QString();
        QString value = valItem ? valItem->text().trimmed() : QString();
        if (!key.isEmpty()) {
            params.append({key, value});
        }
    }
    return params;
}

void ParamEditor::setParams(const QList<QPair<QString, QString>> &params)
{
    m_table->setRowCount(0);
    for (const auto &pair : params) {
        int row = m_table->rowCount();
        m_table->insertRow(row);
        m_table->setItem(row, 0, new QTableWidgetItem(pair.first));
        m_table->setItem(row, 1, new QTableWidgetItem(pair.second));
    }
    if (m_table->rowCount() == 0) {
        addRow();
    }
}

void ParamEditor::clear()
{
    m_table->setRowCount(0);
    addRow();
}

void ParamEditor::addRow()
{
    int row = m_table->rowCount();
    m_table->insertRow(row);
    m_table->setItem(row, 0, new QTableWidgetItem());
    m_table->setItem(row, 1, new QTableWidgetItem());
    m_table->editItem(m_table->item(row, 0));
    emit paramsChanged();
}

void ParamEditor::removeRow()
{
    int row = m_table->currentRow();
    if (row >= 0) {
        m_table->removeRow(row);
        if (m_table->rowCount() == 0) {
            addRow();
        }
        emit paramsChanged();
    }
}

void ParamEditor::setupUI()
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    m_table = new QTableWidget(0, 2, this);
    m_table->setHorizontalHeaderLabels({tr("Key"), tr("Value")});
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_table->verticalHeader()->setVisible(false);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    layout->addWidget(m_table);

    auto *btnLayout = new QHBoxLayout();
    m_btnAdd = new QPushButton(tr("+ Add"), this);
    m_btnRemove = new QPushButton(tr("- Remove"), this);
    btnLayout->addWidget(m_btnAdd);
    btnLayout->addWidget(m_btnRemove);
    btnLayout->addStretch();
    layout->addLayout(btnLayout);
}

void ParamEditor::connectSignals()
{
    connect(m_btnAdd, &QPushButton::clicked, this, &ParamEditor::addRow);
    connect(m_btnRemove, &QPushButton::clicked, this, &ParamEditor::removeRow);
    connect(m_table, &QTableWidget::cellChanged, this, &ParamEditor::paramsChanged);
}