#include "InventoryHistoryPage.h"
#include "../../models/StoreModels.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>

InventoryHistoryPage::InventoryHistoryPage(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
    refresh();
}

void InventoryHistoryPage::setupUi() {
    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->setSpacing(0);

    // Header
    auto *header = new QWidget();
    header->setAttribute(Qt::WA_StyledBackground, true);
    header->setStyleSheet("background:#ffffff; border-bottom:1px solid #dfe1e6;");
    auto *hl = new QHBoxLayout(header);
    hl->setContentsMargins(28, 14, 28, 14);

    auto *titleCol = new QVBoxLayout();
    titleCol->addWidget(new QLabel("Inventory  /  Edit History"));
    auto *pageTitle = new QLabel("Inventory Change Log");
    pageTitle->setStyleSheet("font-size:19px; font-weight:600; color:#172b4d;");
    titleCol->addWidget(pageTitle);
    hl->addLayout(titleCol);
    hl->addStretch();

    auto *refreshBtn = new QPushButton("Refresh");
    refreshBtn->setStyleSheet("background:#f4f5f7; color:#5e6c84; border:1px solid #dfe1e6; border-radius:3px; padding:6px 16px; font-weight:600;");
    connect(refreshBtn, &QPushButton::clicked, this, &InventoryHistoryPage::refresh);
    hl->addWidget(refreshBtn);
    outerLayout->addWidget(header);

    // Content
    auto *content = new QWidget();
    content->setAttribute(Qt::WA_StyledBackground, true);
    content->setStyleSheet("background:#f4f5f7;");
    auto *cl = new QVBoxLayout(content);
    cl->setContentsMargins(28, 22, 28, 22);

    auto *tableCard = new QWidget();
    tableCard->setAttribute(Qt::WA_StyledBackground, true);
    tableCard->setStyleSheet("background:#ffffff; border:1px solid #dfe1e6; border-radius:3px;");
    auto *tcl = new QVBoxLayout(tableCard);
    tcl->setContentsMargins(0, 0, 0, 0);

    m_table = new QTableWidget();
    m_table->setColumnCount(4);
    m_table->setHorizontalHeaderLabels({"Timestamp", "Product", "Action", "Description"});
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->verticalHeader()->setVisible(false);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setShowGrid(false);
    m_table->setFrameShape(QFrame::NoFrame);
    m_table->setAlternatingRowColors(true);
    m_table->verticalHeader()->setDefaultSectionSize(45);
    
    m_table->setStyleSheet(R"(
        QTableWidget { background:#ffffff; alternate-background-color:#f8f9fa; border:none; font-size:13px; color:#172b4d; }
        QHeaderView::section { background:#f4f5f7; color:#5e6c84; padding:10px; border:none; border-bottom:2px solid #dfe1e6; font-size:11px; font-weight:700; text-transform:uppercase; }
        QTableWidget::item { padding:4px 14px; border-bottom:1px solid #f4f5f7; }
    )");

    tcl->addWidget(m_table);
    cl->addWidget(tableCard);
    outerLayout->addWidget(content, 1);
}

void InventoryHistoryPage::refresh() {
    const auto &logs = HistoryStore::instance().all();
    m_table->setRowCount(logs.size());
    
    for (int i = 0; i < logs.size(); ++i) {
        const auto &l = logs[i];
        m_table->setItem(i, 0, new QTableWidgetItem(l.timestamp));
        m_table->setItem(i, 1, new QTableWidgetItem(l.productName));
        
        auto *actionItem = new QTableWidgetItem(l.changeType);
        if (l.changeType == "Removed") actionItem->setForeground(QColor("#de350b"));
        else if (l.changeType == "Added") actionItem->setForeground(QColor("#00875a"));
        else actionItem->setForeground(QColor("#0052cc"));
        m_table->setItem(i, 2, actionItem);
        
        m_table->setItem(i, 3, new QTableWidgetItem(l.details));
    }
}
