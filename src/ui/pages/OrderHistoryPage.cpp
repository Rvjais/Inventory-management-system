#include "OrderHistoryPage.h"
#include "../../models/StoreModels.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QLabel>
#include <QComboBox>

OrderHistoryPage::OrderHistoryPage(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
    refresh();
}

void OrderHistoryPage::setupUi() {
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
    auto *crumb = new QLabel("Orders  /  Order History");
    crumb->setStyleSheet("font-size:11px; color:#5e6c84; background:transparent;");
    titleCol->addWidget(crumb);
    auto *pageTitle = new QLabel("Order History");
    pageTitle->setStyleSheet("font-size:19px; font-weight:600; color:#172b4d; background:transparent;");
    titleCol->addWidget(pageTitle);
    hl->addLayout(titleCol);
    hl->addStretch();

    m_countLabel = new QLabel();
    m_countLabel->setStyleSheet("font-size:12px; color:#5e6c84;background:transparent;");
    hl->addWidget(m_countLabel);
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
    m_table->setColumnCount(5);
    m_table->setHorizontalHeaderLabels({"Order ID", "Date", "Customer", "Total", "Status"});
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->verticalHeader()->setVisible(false);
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

void OrderHistoryPage::refresh() {
    const auto &orders = OrderStore::instance().all();
    m_table->setRowCount(orders.size());
    
    for (int i = 0; i < orders.size(); ++i) {
        const auto &o = orders[i];
        m_table->setItem(i, 0, new QTableWidgetItem("#ORD-" + QString::number(1000 + o.id)));
        m_table->setItem(i, 1, new QTableWidgetItem(o.date.toString("yyyy-MM-dd")));
        m_table->setItem(i, 2, new QTableWidgetItem(o.customerName));
        m_table->setItem(i, 3, new QTableWidgetItem(QString("₹%1").arg(o.total(), 0, 'f', 2)));
        
        auto *statusCombo = new QComboBox();
        statusCombo->addItems({"Pending", "Confirmed", "Shipped", "Delivered"});
        statusCombo->setCurrentText(o.status);
        statusCombo->setStyleSheet("font-size:12px; height:24px;");
        
        int orderId = o.id;
        connect(statusCombo, &QComboBox::currentTextChanged, [orderId](const QString &st){
            OrderStore::instance().updateStatus(orderId, st);
        });
        
        m_table->setCellWidget(i, 4, statusCombo);
    }
    
    m_countLabel->setText(QString("%1 orders in history").arg(orders.size()));
}

void OrderHistoryPage::onStatusChanged(int row, int col) {
    // Handled by combobox signal check in refresh
}
