#include "AddCustomerPage.h"
#include "../../models/StoreModels.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QLabel>
#include <QFrame>
#include <QTimer>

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

AddCustomerPage::AddCustomerPage(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
}

void AddCustomerPage::setupUi() {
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

    auto *crumb = new QLabel("Customers  /  Add New Customer");
    crumb->setStyleSheet("font-size:11px; color:#5e6c84; background:transparent;");
    hl->addWidget(crumb);

    auto *title = new QLabel("Add New Customer");
    title->setStyleSheet("font-size:19px; font-weight:600; color:#172b4d; background:transparent;");
    hl->addWidget(title);
    outerLayout->addWidget(header);

    auto *content = new QWidget();
    auto *cl = new QVBoxLayout(content);
    cl->setContentsMargins(28, 22, 28, 22);
    cl->setSpacing(16);

    // Card
    auto *card = makeCard();
    auto *l = new QVBoxLayout(card);
    l->setContentsMargins(22, 18, 22, 22);
    l->setSpacing(0);
    l->addWidget(makeSectionTitle("Customer Profile"));
    l->addWidget(makeRule());

    auto *form = new QFormLayout();
    form->setContentsMargins(0, 16, 0, 0);
    form->setSpacing(14);
    form->setLabelAlignment(Qt::AlignLeft);

    m_nameEdit = new QLineEdit(); m_nameEdit->setPlaceholderText("Full Name");
    m_emailEdit = new QLineEdit(); m_emailEdit->setPlaceholderText("email@example.com");
    m_phoneEdit = new QLineEdit(); m_phoneEdit->setPlaceholderText("+1 234 567 8900");
    m_companyEdit = new QLineEdit(); m_companyEdit->setPlaceholderText("Company Name");
    m_addressEdit = new QTextEdit(); m_addressEdit->setPlaceholderText("Street Address, City, State, ZIP"); m_addressEdit->setMaximumHeight(80);

    form->addRow(makeLabel("Full Name *"), m_nameEdit);
    form->addRow(makeLabel("Email Address *"), m_emailEdit);
    form->addRow(makeLabel("Phone Number"), m_phoneEdit);
    form->addRow(makeLabel("Company"), m_companyEdit);
    form->addRow(makeLabel("Shipping Address"), m_addressEdit);

    l->addLayout(form);
    cl->addWidget(card);

    m_statusLabel = new QLabel(); m_statusLabel->setVisible(false);
    cl->addWidget(m_statusLabel);

    auto *btnRow = new QHBoxLayout();
    btnRow->addStretch();
    auto *saveBtn = new QPushButton("Create Customer");
    saveBtn->setMinimumSize(140, 36);
    saveBtn->setStyleSheet("background:#0052cc; color:white; border-radius:3px; font-weight:600; font-size:13px;");
    connect(saveBtn, &QPushButton::clicked, this, &AddCustomerPage::onSave);
    btnRow->addWidget(saveBtn);
    cl->addLayout(btnRow);

    cl->addStretch();
    outerLayout->addWidget(content, 1);
}

void AddCustomerPage::showStatus(const QString &msg, bool ok) {
    m_statusLabel->setText(msg);
    if (ok) {
        m_statusLabel->setStyleSheet("background:#e3fcef; color:#006644; border:1px solid #abf5d1; border-left:3px solid #00875a; border-radius:3px; font-size:13px; padding:10px 12px;");
    } else {
        m_statusLabel->setStyleSheet("background:#ffebe6; color:#bf2600; border:1px solid #ffbdad; border-left:3px solid #de350b; border-radius:3px; font-size:13px; padding:10px 12px;");
    }
    m_statusLabel->setVisible(true);
}

void AddCustomerPage::onSave() {
    if (m_nameEdit->text().trimmed().isEmpty() || m_emailEdit->text().trimmed().isEmpty()) {
        showStatus("Name and Email are required.", false);
        return;
    }

    Customer c;
    c.name = m_nameEdit->text().trimmed();
    c.email = m_emailEdit->text().trimmed();
    c.phone = m_phoneEdit->text().trimmed();
    c.address = m_addressEdit->toPlainText().trimmed();

    CustomerStore::instance().addCustomer(c);
    
    showStatus("Customer created successfully.", true);
    clearForm();
    emit customerAdded();
    QTimer::singleShot(4000, [this](){ m_statusLabel->setVisible(false); });
}

void AddCustomerPage::clearForm() {
    m_nameEdit->clear();
    m_emailEdit->clear();
    m_phoneEdit->clear();
    m_companyEdit->clear();
    m_addressEdit->clear();
}
