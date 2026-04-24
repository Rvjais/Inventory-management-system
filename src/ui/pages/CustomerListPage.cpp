#include "CustomerListPage.h"
#include "../../models/StoreModels.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>

CustomerListPage::CustomerListPage(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
    refresh();
}

void CustomerListPage::setupUi() {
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
    titleCol->addWidget(new QLabel("Customers  /  Directory", this));
    auto *pageTitle = new QLabel("Customer Directory");
    pageTitle->setStyleSheet("font-size:19px; font-weight:600; color:#172b4d;");
    titleCol->addWidget(pageTitle);
    hl->addLayout(titleCol);
    hl->addStretch();

    m_searchEdit = new QLineEdit();
    m_searchEdit->setPlaceholderText("Search customers...");
    m_searchEdit->setFixedWidth(230);
    m_searchEdit->setFixedHeight(32);
    connect(m_searchEdit, &QLineEdit::textChanged, this, &CustomerListPage::onSearch);
    hl->addWidget(m_searchEdit);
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
    m_table->setHorizontalHeaderLabels({"ID", "Name", "Email", "Phone"});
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
        QTableWidget::item:selected { background:#deebff; color:#0052cc; }
    )");

    tcl->addWidget(m_table);

    auto *footer = new QWidget();
    footer->setStyleSheet("background:#f8f9fa; border-top:1px solid #dfe1e6;");
    auto *fl = new QHBoxLayout(footer);
    fl->setContentsMargins(16, 10, 16, 10);
    
    m_selectedLabel = new QLabel("No selection");
    m_selectedLabel->setStyleSheet("font-size:12px; color:#8993a4;");
    fl->addWidget(m_selectedLabel);
    fl->addStretch();
    
    auto *delBtn = new QPushButton("Delete");
    delBtn->setStyleSheet("background:white; color:#de350b; border:1px solid #ffbdad; border-radius:3px; padding:5px 15px; font-weight:500;");
    connect(delBtn, &QPushButton::clicked, this, &CustomerListPage::onDelete);
    fl->addWidget(delBtn);
    tcl->addWidget(footer);

    cl->addWidget(tableCard);
    outerLayout->addWidget(content, 1);

    connect(m_table, &QTableWidget::itemSelectionChanged, [this](){
        int row = m_table->currentRow();
        if (row >= 0) m_selectedLabel->setText("Selected: " + m_table->item(row, 1)->text());
        else m_selectedLabel->setText("No selection");
    });
}

void CustomerListPage::refresh() {
    populate();
}

void CustomerListPage::onSearch(const QString &q) {
    populate(q);
}

void CustomerListPage::populate(const QString &filter) {
    auto customers = CustomerStore::instance().all();
    
    QVector<Customer> filtered;
    if (filter.isEmpty()) {
        filtered = customers;
    } else {
        QString lq = filter.toLower();
        for (const auto &c : customers) {
            if (c.name.toLower().contains(lq) || c.email.toLower().contains(lq))
                filtered.append(c);
        }
    }

    m_table->setRowCount(filtered.size());
    for (int i = 0; i < filtered.size(); ++i) {
        const auto &c = filtered[i];
        m_table->setItem(i, 0, new QTableWidgetItem(QString::number(c.id)));
        m_table->setItem(i, 1, new QTableWidgetItem(c.name));
        m_table->setItem(i, 2, new QTableWidgetItem(c.email));
        m_table->setItem(i, 3, new QTableWidgetItem(c.phone));
    }
}

void CustomerListPage::onDelete() {
    int row = m_table->currentRow();
    if (row >= 0) {
        int id = m_table->item(row, 0)->text().toInt();
        CustomerStore::instance().removeCustomer(id);
        populate(m_searchEdit->text());
    }
}
