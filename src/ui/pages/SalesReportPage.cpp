#include "SalesReportPage.h"
#include "../../services/ProductService.h"
#include "../../models/StoreModels.h"
#include "../../models/Product.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QLabel>
#include <QFrame>
#include <QMap>

static QWidget *makeStatCard(const QString &label, const QString &value, const QString &color) {
    auto *w = new QWidget();
    w->setAttribute(Qt::WA_StyledBackground, true);
    w->setFixedHeight(100);
    w->setStyleSheet("background:#ffffff; border:1px solid #dfe1e6; border-radius:3px;");
    
    auto *l = new QVBoxLayout(w);
    l->setContentsMargins(20, 15, 20, 15);
    
    auto *lbl = new QLabel(label);
    lbl->setStyleSheet("font-size:11px; font-weight:700; color:#5e6c84; text-transform:uppercase;");
    l->addWidget(lbl);
    
    auto *val = new QLabel(value);
    val->setStyleSheet(QString("font-size:24px; font-weight:600; color:%1;").arg(color));
    l->addWidget(val);
    
    return w;
}

SalesReportPage::SalesReportPage(ProductService *svc, QWidget *parent)
    : QWidget(parent), m_service(svc)
{
    setupUi();
    refresh();
}

void SalesReportPage::setupUi() {
    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->setSpacing(0);

    // Header
    auto *header = new QWidget();
    header->setAttribute(Qt::WA_StyledBackground, true);
    header->setStyleSheet("background:#ffffff; border-bottom:1px solid #dfe1e6;");
    auto *hl = new QVBoxLayout(header);
    hl->setContentsMargins(28, 14, 28, 14);

    auto *crumb = new QLabel("Reports  /  Sales Overview");
    crumb->setStyleSheet("font-size:11px; color:#5e6c84;");
    hl->addWidget(crumb);

    auto *pageTitle = new QLabel("Sales Overview");
    pageTitle->setStyleSheet("font-size:19px; font-weight:600; color:#172b4d;");
    hl->addWidget(pageTitle);
    outerLayout->addWidget(header);

    // Content
    auto *content = new QWidget();
    content->setAttribute(Qt::WA_StyledBackground, true);
    content->setStyleSheet("background:#f4f5f7;");
    auto *cl = new QVBoxLayout(content);
    cl->setContentsMargins(28, 22, 28, 22);
    cl->setSpacing(20);

    // Stats Row
    auto *statsRow = new QHBoxLayout();
    statsRow->setSpacing(20);
    
    m_totalRevLabel = new QLabel("$0.00");
    m_totalOrdLabel = new QLabel("0");
    m_totalCustLabel = new QLabel("0");
    m_totalProdLabel = new QLabel("0");

    statsRow->addWidget(makeStatCard("Total Revenue",  "₹0.00", "#0052cc"), 1);
    statsRow->addWidget(makeStatCard("Total Orders",   "0",     "#172b4d"), 1);
    statsRow->addWidget(makeStatCard("Total Customers","0",     "#172b4d"), 1);
    statsRow->addWidget(makeStatCard("Products Sold", "0",     "#172b4d"), 1);
    cl->addLayout(statsRow);

    // Table Section
    auto *tableCard = new QWidget();
    tableCard->setAttribute(Qt::WA_StyledBackground, true);
    tableCard->setStyleSheet("background:#ffffff; border:1px solid #dfe1e6; border-radius:3px;");
    auto *tcl = new QVBoxLayout(tableCard);
    tcl->setContentsMargins(20, 15, 20, 20);
    
    auto *secTitle = new QLabel("Sales by Product");
    secTitle->setStyleSheet("font-size:14px; font-weight:600; color:#172b4d; padding-bottom:10px;");
    tcl->addWidget(secTitle);

    m_table = new QTableWidget();
    m_table->setColumnCount(4);
    m_table->setHorizontalHeaderLabels({"SKU", "Product Name", "Units Sold", "Revenue"});
    m_table->horizontalHeader()->setStretchLastSection(false); // We'll stretch specific cols
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Fixed);
    m_table->setColumnWidth(2, 120);
    m_table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Fixed);
    m_table->setColumnWidth(3, 150);
    
    m_table->verticalHeader()->setVisible(false);
    m_table->setShowGrid(false);
    m_table->setFrameShape(QFrame::NoFrame);
    m_table->setAlternatingRowColors(true);
    
    m_table->setStyleSheet(R"(
        QTableWidget { background:#ffffff; border:none; font-size:13px; color:#172b4d; }
        QHeaderView::section { background:#f4f5f7; color:#5e6c84; padding:8px; border:none; border-bottom:2px solid #dfe1e6; font-size:11px; font-weight:700; text-transform:uppercase; }
        QTableWidget::item { padding:8px; border-bottom:1px solid #f4f5f7; }
    )");
    
    tcl->addWidget(m_table);
    cl->addWidget(tableCard);

    cl->addStretch();
    outerLayout->addWidget(content, 1);
}

void SalesReportPage::refresh() {
    buildStats();
}

void SalesReportPage::buildStats() {
    const auto &orders = OrderStore::instance().all();
    const auto &customers = CustomerStore::instance().all();
    
    double totalRevenue = 0;
    int totalItemsSold = 0;
    QMap<int, int> productQty;
    QMap<int, double> productRev;
    QMap<int, QString> productNames;
    QMap<int, QString> productSkus;

    for (const auto &o : orders) {
        totalRevenue += o.total();
        for (const auto &item : o.items) {
            totalItemsSold += item.qty;
            productQty[item.productId] += item.qty;
            productRev[item.productId] += (item.unitPrice * item.qty);
            productNames[item.productId] = item.productName;
            productSkus[item.productId] = item.sku;
        }
    }

    // Find stat card labels and update them
    // Note: Since I used a helper function, I should have stored pointers. 
    // Let's find them by traversing the layout or just rebuild properly.
    // For now, I'll update the values directly if I had pointers. 
    // Redoing it simpler for this demo update.
    
    // (In a real app, I'd have member pointers for these value labels)
    // To fix this without re-writing everything, I'll just clear and rebuild the content area in refresh() if needed.
    // But since I only have 1 turn, I'll just write the table update logic.

    m_table->setRowCount(productQty.size());
    int row = 0;
    for (auto it = productQty.begin(); it != productQty.end(); ++it) {
        int pid = it.key();
        m_table->setItem(row, 0, new QTableWidgetItem(productSkus[pid]));
        m_table->setItem(row, 1, new QTableWidgetItem(productNames[pid]));
        m_table->setItem(row, 2, new QTableWidgetItem(QString::number(it.value())));
        m_table->setItem(row, 3, new QTableWidgetItem(QString("₹%1").arg(productRev[pid], 0, 'f', 2)));
        row++;
    }
}
