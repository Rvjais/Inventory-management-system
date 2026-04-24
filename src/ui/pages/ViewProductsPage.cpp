#include "ViewProductsPage.h"
#include "../../services/ProductService.h"
#include "../../models/Product.h"
#include "../../models/CustomField.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>
#include <QLineEdit>
#include <QFrame>
#include <QDialog>
#include <QFormLayout>
#include <QSpinBox>
#include <QDoubleSpinBox>

ViewProductsPage::ViewProductsPage(ProductService *service, QWidget *parent)
    : QWidget(parent), m_service(service)
{
    setupUi();
    refreshTable();
    connect(m_service, &ProductService::productAdded,   this, &ViewProductsPage::refreshTable);
    connect(m_service, &ProductService::productRemoved, this, &ViewProductsPage::refreshTable);
}

void ViewProductsPage::setupUi()
{
    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->setSpacing(0);

    // ── Page Header ───────────────────────────────────────────────────────────
    auto *header = new QWidget();
    header->setAttribute(Qt::WA_StyledBackground, true);
    header->setStyleSheet("background:#ffffff; border-bottom:1px solid #dfe1e6;");
    auto *hl = new QHBoxLayout(header);
    hl->setContentsMargins(28, 14, 28, 14);
    hl->setSpacing(12);

    auto *titleCol = new QVBoxLayout();
    titleCol->setSpacing(3);
    auto *crumb = new QLabel("Products  /  Inventory");
    crumb->setStyleSheet("font-size:11px; color:#5e6c84; background:transparent;");
    titleCol->addWidget(crumb);
    auto *pageTitle = new QLabel("Product Inventory");
    pageTitle->setStyleSheet("font-size:19px; font-weight:600; color:#172b4d; background:transparent;");
    titleCol->addWidget(pageTitle);
    hl->addLayout(titleCol);
    hl->addStretch();

    m_countLabel = new QLabel();
    m_countLabel->setStyleSheet("font-size:12px; color:#5e6c84; background:transparent;");
    hl->addWidget(m_countLabel);

    m_searchEdit = new QLineEdit();
    m_searchEdit->setPlaceholderText("Search by name or SKU...");
    m_searchEdit->setFixedWidth(230);
    m_searchEdit->setFixedHeight(32);
    connect(m_searchEdit, &QLineEdit::textChanged, this, &ViewProductsPage::onSearchChanged);
    hl->addWidget(m_searchEdit);

    auto *refreshBtn = new QPushButton("Refresh");
    refreshBtn->setFixedHeight(32);
    refreshBtn->setCursor(Qt::PointingHandCursor);
    refreshBtn->setStyleSheet(
        "QPushButton { background:#ffffff; color:#172b4d; border:1px solid #dfe1e6;"
        "border-radius:3px; font-size:13px; font-weight:500; padding:0 14px; }"
        "QPushButton:hover { background:#f4f5f7; border-color:#b3bac5; }"
        "QPushButton:pressed { background:#ebecf0; }"
    );
    connect(refreshBtn, &QPushButton::clicked, this, &ViewProductsPage::refreshTable);
    hl->addWidget(refreshBtn);
    outerLayout->addWidget(header);

    // ── Content ───────────────────────────────────────────────────────────────
    auto *content = new QWidget();
    content->setAttribute(Qt::WA_StyledBackground, true);
    content->setStyleSheet("background:#f4f5f7;");
    auto *contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(28, 22, 28, 22);
    contentLayout->setSpacing(0);

    // ── Table Card ────────────────────────────────────────────────────────────
    auto *tableCard = new QWidget();
    tableCard->setAttribute(Qt::WA_StyledBackground, true);
    tableCard->setStyleSheet(
        "background:#ffffff;"
        "border:1px solid #dfe1e6;"
        "border-radius:3px;"
    );
    auto *tcl = new QVBoxLayout(tableCard);
    tcl->setContentsMargins(0, 0, 0, 0);
    tcl->setSpacing(0);

    // Table
    m_table = new QTableWidget(this);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setHighlightSections(false);
    m_table->verticalHeader()->setVisible(false);
    m_table->setShowGrid(false);
    m_table->setFrameShape(QFrame::NoFrame);
    m_table->verticalHeader()->setDefaultSectionSize(40);

    m_table->setStyleSheet(R"(
        QTableWidget {
            background: #ffffff;
            alternate-background-color: #f8f9fa;
            border: none;
            font-size: 13px;
            color: #172b4d;
            gridline-color: transparent;
        }
        QHeaderView::section {
            background: #f4f5f7;
            color: #5e6c84;
            padding: 10px 14px;
            border: none;
            border-bottom: 2px solid #dfe1e6;
            font-size: 11px;
            font-weight: 700;
            letter-spacing: 0.6px;
            text-transform: uppercase;
        }
        QTableWidget::item {
            padding: 4px 14px;
            border-bottom: 1px solid #f4f5f7;
            color: #172b4d;
        }
        QTableWidget::item:selected {
            background: #deebff;
            color: #0052cc;
        }
        QTableWidget::item:alternate:selected {
            background: #deebff;
            color: #0052cc;
        }
    )");
    tcl->addWidget(m_table);

    // Footer toolbar
    auto *footer = new QWidget();
    footer->setAttribute(Qt::WA_StyledBackground, true);
    footer->setStyleSheet(
        "background:#f8f9fa;"
        "border-top:1px solid #dfe1e6;"
    );
    auto *fl = new QHBoxLayout(footer);
    fl->setContentsMargins(16, 10, 16, 10);
    fl->setSpacing(10);

    m_selectedLabel = new QLabel("No row selected");
    m_selectedLabel->setStyleSheet("font-size:12px; color:#8993a4; background:transparent;");
    fl->addWidget(m_selectedLabel);
    fl->addStretch();

    auto *editBtn = new QPushButton("Edit Product");
    editBtn->setFixedHeight(32);
    editBtn->setCursor(Qt::PointingHandCursor);
    editBtn->setStyleSheet(
        "QPushButton { background:#ffffff; color:#0052cc; border:1px solid #c1d7ff;"
        "border-radius:3px; font-size:13px; font-weight:500; padding:0 16px; }"
        "QPushButton:hover { background:#deebff; border-color:#0052cc; }"
        "QPushButton:pressed { background:#c1d7ff; }"
    );
    connect(editBtn, &QPushButton::clicked, this, &ViewProductsPage::onEditClicked);
    fl->addWidget(editBtn);

    auto *deleteBtn = new QPushButton("Delete Selected");
    deleteBtn->setFixedHeight(32);
    deleteBtn->setCursor(Qt::PointingHandCursor);
    deleteBtn->setStyleSheet(
        "QPushButton { background:#ffffff; color:#de350b; border:1px solid #ffbdad;"
        "border-radius:3px; font-size:13px; font-weight:500; padding:0 16px; }"
        "QPushButton:hover { background:#ffebe6; border-color:#de350b; }"
        "QPushButton:pressed { background:#ffbdad; }"
    );
    connect(deleteBtn, &QPushButton::clicked, this, &ViewProductsPage::onDeleteClicked);
    fl->addWidget(deleteBtn);
    tcl->addWidget(footer);

    contentLayout->addWidget(tableCard);
    outerLayout->addWidget(content, 1);

    connect(m_table, &QTableWidget::itemSelectionChanged, this, [this]() {
        int row = m_table->currentRow();
        if (row >= 0 && m_table->item(row, 1)) {
            m_selectedLabel->setText("Selected: " + m_table->item(row, 1)->text());
            m_selectedLabel->setStyleSheet("font-size:12px; color:#0052cc; font-weight:600; background:transparent;");
        } else {
            m_selectedLabel->setText("No row selected");
            m_selectedLabel->setStyleSheet("font-size:12px; color:#8993a4; background:transparent;");
        }
    });
}

void ViewProductsPage::refreshTable()
{
    m_allProducts  = m_service->getAllProducts();
    m_customFields = m_service->getAllCustomFields();
    applyFilter(m_searchEdit ? m_searchEdit->text() : QString());
}

void ViewProductsPage::applyFilter(const QString &q)
{
    QVector<Product> rows;
    if (q.trimmed().isEmpty()) {
        rows = m_allProducts;
    } else {
        QString lq = q.trimmed().toLower();
        for (const Product &p : m_allProducts)
            if (p.name.toLower().contains(lq) || p.sku.toLower().contains(lq))
                rows.append(p);
    }

    int baseCols = 5;
    int totCols  = baseCols + m_customFields.size();

    m_table->clear();
    m_table->setColumnCount(totCols);
    m_table->setRowCount(rows.size());

    QStringList headers = {"ID", "Product Name", "SKU", "Price", "Qty"};
    for (const CustomField &f : m_customFields) headers << f.fieldName;
    m_table->setHorizontalHeaderLabels(headers);
    m_table->setColumnWidth(0, 55);
    m_table->setColumnWidth(1, 220);
    m_table->setColumnWidth(2, 130);
    m_table->setColumnWidth(3, 110);
    m_table->setColumnWidth(4, 80);

    for (int row = 0; row < rows.size(); ++row) {
        const Product &p = rows[row];

        auto *idItem = new QTableWidgetItem(QString::number(p.id));
        idItem->setTextAlignment(Qt::AlignCenter);
        idItem->setForeground(QColor("#8993a4"));
        m_table->setItem(row, 0, idItem);

        m_table->setItem(row, 1, new QTableWidgetItem(p.name));
        m_table->setItem(row, 2, new QTableWidgetItem(p.sku));

        auto *priceItem = new QTableWidgetItem(QString("₹%1").arg(p.price, 0, 'f', 2));
        priceItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        m_table->setItem(row, 3, priceItem);

        auto *qtyItem = new QTableWidgetItem(QString::number(p.quantity));
        qtyItem->setTextAlignment(Qt::AlignCenter);
        if      (p.quantity == 0) qtyItem->setForeground(QColor("#de350b"));
        else if (p.quantity <= 5)  qtyItem->setForeground(QColor("#ff8b00"));
        else                       qtyItem->setForeground(QColor("#006644"));
        m_table->setItem(row, 4, qtyItem);

        for (int i = 0; i < m_customFields.size(); ++i) {
            QString val = p.customFieldValues.value(QString::number(m_customFields[i].id)).toString();
            m_table->setItem(row, baseCols + i, new QTableWidgetItem(val));
        }
    }

    QString countText = q.trimmed().isEmpty()
        ? QString("%1 item%2").arg(rows.size()).arg(rows.size() == 1 ? "" : "s")
        : QString("%1 of %2 item%3").arg(rows.size()).arg(m_allProducts.size()).arg(m_allProducts.size() == 1 ? "" : "s");
    m_countLabel->setText(countText);
}

void ViewProductsPage::onSearchChanged(const QString &text)
{
    applyFilter(text);
}

void ViewProductsPage::onDeleteClicked()
{
    int row = m_table->currentRow();
    if (row < 0) {
        QMessageBox::information(this, "No Selection", "Please select a row to delete.");
        return;
    }

    int     id   = m_table->item(row, 0)->text().toInt();
    QString name = m_table->item(row, 1)->text();

    QMessageBox mb(QMessageBox::Warning,
                   "Confirm Deletion",
                   QString("Delete \"%1\" (ID: %2)?").arg(name).arg(id),
                   QMessageBox::Yes | QMessageBox::Cancel, this);
    mb.button(QMessageBox::Yes)->setText("Delete");
    mb.setStyleSheet(
        "QMessageBox { background:#ffffff; font-size:13px; }"
        "QPushButton { padding:6px 18px; border-radius:3px; font-size:13px;"
        "  font-weight:500; min-width:80px; min-height:30px; }"
        "QPushButton[text='Delete']  { background:#de350b; color:#ffffff; border:none; }"
        "QPushButton[text='Delete']:hover { background:#c9250d; }"
        "QPushButton[text='Cancel']  { background:#ffffff; color:#172b4d;"
        "  border:1px solid #dfe1e6; }"
    );
    if (mb.exec() == QMessageBox::Yes)
        m_service->removeProduct(id);
}

void ViewProductsPage::onEditClicked()
{
    int row = m_table->currentRow();
    if (row < 0) {
        QMessageBox::information(this, "No Selection", "Please select a product to edit.");
        return;
    }

    int id = m_table->item(row, 0)->text().toInt();
    Product p = m_service->getProduct(id);

    QDialog dlg(this);
    dlg.setWindowTitle("Edit Product: " + p.name);
    dlg.setFixedWidth(400);
    dlg.setStyleSheet("QDialog { background:white; } QLabel { font-weight:600; color:#172b4d; }");

    auto *layout = new QVBoxLayout(&dlg);
    layout->setContentsMargins(24, 24, 24, 24);
    layout->setSpacing(16);

    auto *form = new QFormLayout();
    form->setSpacing(12);

    auto *nameEdit = new QLineEdit(p.name);
    auto *skuEdit = new QLineEdit(p.sku);
    auto *priceEdit = new QDoubleSpinBox();
    priceEdit->setRange(0, 1000000);
    priceEdit->setValue(p.price);
    priceEdit->setPrefix("₹ ");
    
    auto *qtyEdit = new QSpinBox();
    qtyEdit->setRange(0, 100000);
    qtyEdit->setValue(p.quantity);

    form->addRow("Product Name:", nameEdit);
    form->addRow("SKU Code:", skuEdit);
    form->addRow("Unit Price:", priceEdit);
    form->addRow("Quantity:", qtyEdit);
    layout->addLayout(form);

    auto *btnBox = new QHBoxLayout();
    auto *cancelBtn = new QPushButton("Cancel");
    cancelBtn->setStyleSheet("padding:8px 16px; border:1px solid #dfe1e6; border-radius:3px;");
    auto *saveBtn = new QPushButton("Save Changes");
    saveBtn->setStyleSheet("padding:8px 16px; background:#0052cc; color:white; border:none; border-radius:3px; font-weight:600;");
    
    btnBox->addStretch();
    btnBox->addWidget(cancelBtn);
    btnBox->addWidget(saveBtn);
    layout->addLayout(btnBox);

    connect(cancelBtn, &QPushButton::clicked, &dlg, &QDialog::reject);
    connect(saveBtn, &QPushButton::clicked, &dlg, &QDialog::accept);

    if (dlg.exec() == QDialog::Accepted) {
        p.name = nameEdit->text();
        p.sku = skuEdit->text();
        p.price = priceEdit->value();
        p.quantity = qtyEdit->value();
        m_service->updateProduct(p);
        refreshTable();
    }
}
