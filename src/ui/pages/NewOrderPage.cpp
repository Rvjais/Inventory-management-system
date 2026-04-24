#include "NewOrderPage.h"
#include "../../services/ProductService.h"
#include "../../models/Product.h"
#include "../../models/StoreModels.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QComboBox>
#include <QSpinBox>
#include <QTableWidget>
#include <QHeaderView>
#include <QPushButton>
#include <QLabel>
#include <QFrame>
#include <QTimer>
#include <QMessageBox>

static QWidget *makeCard() {
    auto *w = new QWidget();
    w->setAttribute(Qt::WA_StyledBackground, true);
    w->setStyleSheet("background:#ffffff; border:1px solid #dfe1e6; border-radius:3px;");
    return w;
}

static QLabel *makeLabel(const QString &text) {
    auto *l = new QLabel(text);
    l->setStyleSheet("font-size:12px; font-weight:600; color:#5e6c84; background:transparent; margin-bottom:2px;");
    return l;
}

static QLabel *makeSectionTitle(const QString &text) {
    auto *l = new QLabel(text);
    l->setStyleSheet("font-size:13px; font-weight:600; color:#172b4d; background:transparent; padding-bottom:10px;");
    return l;
}

static QFrame *makeRule() {
    auto *f = new QFrame();
    f->setFrameShape(QFrame::HLine);
    f->setFixedHeight(1);
    f->setStyleSheet("background:#dfe1e6; border:none;");
    return f;
}

NewOrderPage::NewOrderPage(ProductService *svc, QWidget *parent)
    : QWidget(parent), m_service(svc)
{
    setupUi();
    refreshProducts();
    
    // Timer to update customer list periodically or when opened
    QTimer::singleShot(0, [this]() {
        m_customerCombo->clear();
        m_customerCombo->addItem("-- Select Customer --", 0);
        for (const auto &c : CustomerStore::instance().all()) {
            m_customerCombo->addItem(c.name, c.id);
        }
    });
}

void NewOrderPage::setupUi() {
    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->setSpacing(0);

    // Header
    auto *header = new QWidget();
    header->setAttribute(Qt::WA_StyledBackground, true);
    header->setStyleSheet("background:#ffffff; border-bottom:1px solid #dfe1e6;");
    auto *hl = new QVBoxLayout(header);
    hl->setContentsMargins(28, 14, 28, 14);
    hl->setSpacing(3);

    auto *crumb = new QLabel("Orders  /  New Order");
    crumb->setStyleSheet("font-size:11px; color:#5e6c84; background:transparent;");
    hl->addWidget(crumb);

    auto *title = new QLabel("Create New Order");
    title->setStyleSheet("font-size:19px; font-weight:600; color:#172b4d; background:transparent;");
    hl->addWidget(title);
    outerLayout->addWidget(header);

    auto *content = new QWidget();
    auto *cl = new QVBoxLayout(content);
    cl->setContentsMargins(28, 22, 28, 22);
    cl->setSpacing(16);

    // Order Details Card
    auto *orderCard = makeCard();
    auto *ol = new QVBoxLayout(orderCard);
    ol->setContentsMargins(22, 18, 22, 22);
    ol->setSpacing(0);
    ol->addWidget(makeSectionTitle("Order Details"));
    ol->addWidget(makeRule());

    auto *formLayout = new QHBoxLayout();
    formLayout->setContentsMargins(0, 16, 0, 0);
    formLayout->setSpacing(20);

    auto *leftCol = new QVBoxLayout();
    leftCol->addWidget(makeLabel("Customer"));
    m_customerCombo = new QComboBox();
    m_customerCombo->setMinimumHeight(32);
    leftCol->addWidget(m_customerCombo);
    formLayout->addLayout(leftCol, 1);

    auto *rightCol = new QVBoxLayout();
    rightCol->addWidget(makeLabel("Order Date"));
    auto *dateLabel = new QLabel(QDate::currentDate().toString("MMMM dd, yyyy"));
    dateLabel->setStyleSheet("font-size:13px; color:#172b4d; padding:5px 0;");
    rightCol->addWidget(dateLabel);
    formLayout->addLayout(rightCol, 1);

    ol->addLayout(formLayout);
    cl->addWidget(orderCard);

    // Line Items Card
    auto *itemsCard = makeCard();
    auto *il = new QVBoxLayout(itemsCard);
    il->setContentsMargins(22, 18, 22, 22);
    il->setSpacing(0);
    il->addWidget(makeSectionTitle("Line Items"));
    il->addWidget(makeRule());

    auto *addLayout = new QHBoxLayout();
    addLayout->setContentsMargins(0, 16, 0, 16);
    addLayout->setSpacing(10);

    m_productCombo = new QComboBox();
    m_productCombo->setMinimumHeight(32);
    addLayout->addWidget(m_productCombo, 3);

    m_qtySpinBox = new QSpinBox();
    m_qtySpinBox->setRange(1, 9999);
    m_qtySpinBox->setMinimumHeight(32);
    addLayout->addWidget(m_qtySpinBox, 1);

    auto *addBtn = new QPushButton("Add Item");
    addBtn->setMinimumHeight(32);
    addBtn->setStyleSheet("background:#0052cc; color:white; border-radius:3px; padding:0 15px; font-weight:500;");
    connect(addBtn, &QPushButton::clicked, this, &NewOrderPage::onAddLine);
    addLayout->addWidget(addBtn);

    il->addLayout(addLayout);

    m_linesTable = new QTableWidget();
    m_linesTable->setColumnCount(6);
    m_linesTable->setHorizontalHeaderLabels({"SKU", "Product", "Qty", "Unit Price", "Total", ""});
    m_linesTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_linesTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_linesTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Fixed);
    m_linesTable->setColumnWidth(2, 60);
    m_linesTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Fixed);
    m_linesTable->setColumnWidth(3, 100);
    m_linesTable->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Fixed);
    m_linesTable->setColumnWidth(4, 100);
    m_linesTable->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Fixed);
    m_linesTable->setColumnWidth(5, 40);
    m_linesTable->verticalHeader()->setVisible(false);
    m_linesTable->setShowGrid(false);
    m_linesTable->setStyleSheet("QTableWidget { border:1px solid #dfe1e6; border-radius:2px; font-size:12px; }");
    il->addWidget(m_linesTable);

    auto *tableFooter = new QHBoxLayout();
    tableFooter->setContentsMargins(0, 10, 0, 0);
    auto *removeBtn = new QPushButton("Remove Selected");
    removeBtn->setStyleSheet("color:#de350b; border:none; font-size:12px; font-weight:500;");
    connect(removeBtn, &QPushButton::clicked, this, &NewOrderPage::onRemoveLine);
    tableFooter->addWidget(removeBtn);
    tableFooter->addStretch();
    
    m_totalLabel = new QLabel("Total: ₹0.00");
    m_totalLabel->setStyleSheet("font-size:15px; font-weight:700; color:#172b4d;");
    tableFooter->addWidget(m_totalLabel);
    il->addLayout(tableFooter);

    cl->addWidget(itemsCard);

    m_statusLabel = new QLabel();
    m_statusLabel->setVisible(false);
    cl->addWidget(m_statusLabel);

    auto *btnRow = new QHBoxLayout();
    btnRow->addStretch();
    auto *saveBtn = new QPushButton("Place Order");
    saveBtn->setMinimumSize(130, 36);
    saveBtn->setStyleSheet("background:#0052cc; color:white; border-radius:3px; font-weight:600; font-size:13px;");
    connect(saveBtn, &QPushButton::clicked, this, &NewOrderPage::onSave);
    btnRow->addWidget(saveBtn);
    cl->addLayout(btnRow);

    cl->addStretch();
    outerLayout->addWidget(content, 1);
}

void NewOrderPage::refreshProducts() {
    m_productCombo->clear();
    m_productCombo->addItem("-- Select Product --", 0);
    for (const auto &p : m_service->getAllProducts()) {
        m_productCombo->addItem(p.name + " (" + p.sku + ")", p.id);
    }
}

void NewOrderPage::onAddLine() {
    int productId = m_productCombo->currentData().toInt();
    if (productId <= 0) return;

    Product p;
    // Simple lookup (in real app, service would have findById)
    for (const auto &prod : m_service->getAllProducts()) {
        if (prod.id == productId) { p = prod; break; }
    }

    int row = m_linesTable->rowCount();
    m_linesTable->insertRow(row);
    m_linesTable->setItem(row, 0, new QTableWidgetItem(p.sku));
    m_linesTable->setItem(row, 1, new QTableWidgetItem(p.name));
    m_linesTable->setItem(row, 2, new QTableWidgetItem(QString::number(p.price, 'f', 2)));
    m_linesTable->setItem(row, 3, new QTableWidgetItem(QString::number(m_qtySpinBox->value())));
    
    double subtotal = p.price * m_qtySpinBox->value();
    m_linesTable->setItem(row, 4, new QTableWidgetItem(QString::number(subtotal, 'f', 2)));
    
    // Store productId in a user role to help on save
    m_linesTable->item(row, 0)->setData(Qt::UserRole, productId);

    updateTotal();
}

void NewOrderPage::onRemoveLine() {
    int row = m_linesTable->currentRow();
    if (row >= 0) {
        m_linesTable->removeRow(row);
        updateTotal();
    }
}

void NewOrderPage::updateTotal() {
    double total = 0;
    for (int i = 0; i < m_linesTable->rowCount(); ++i) {
        total += m_linesTable->item(i, 4)->text().toDouble();
    }
    m_totalLabel->setText(QString("Total: ₹%1").arg(total, 0, 'f', 2));
}

void NewOrderPage::onSave() {
    if (m_customerCombo->currentData().toInt() <= 0) {
        QMessageBox::warning(this, "Order", "Please select a customer.");
        return;
    }
    if (m_linesTable->rowCount() == 0) {
        QMessageBox::warning(this, "Order", "Please add at least one item.");
        return;
    }

    Order o;
    o.customerId = m_customerCombo->currentData().toInt();
    o.customerName = m_customerCombo->currentText();
    
    for (int i = 0; i < m_linesTable->rowCount(); ++i) {
        OrderItem item;
        item.productId = m_linesTable->item(i, 0)->data(Qt::UserRole).toInt();
        item.productName = m_linesTable->item(i, 1)->text();
        item.sku = m_linesTable->item(i, 0)->text();
        item.unitPrice = m_linesTable->item(i, 2)->text().toDouble();
        item.qty = m_linesTable->item(i, 3)->text().toInt();
        o.items.append(item);
    }

    OrderStore::instance().addOrder(o);
    
    m_linesTable->setRowCount(0);
    updateTotal();
    
    m_statusLabel->setText("Order placed successfully!");
    m_statusLabel->setStyleSheet("background:#e3fcef; color:#006644; padding:10px; border-radius:3px; margin-top:10px;");
    m_statusLabel->setVisible(true);
    QTimer::singleShot(4000, [this](){ m_statusLabel->setVisible(false); });
    
    emit orderPlaced();
}
