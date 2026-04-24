#include "Sidebar.h"
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QFrame>
#include <QStyle>

static const char *BTN_NORMAL = R"(
    QPushButton {
        text-align: left;
        padding-left: 22px;
        border: none;
        border-left: 3px solid transparent;
        border-radius: 0px;
        background: transparent;
        color: rgba(255,255,255,0.52);
        font-size: 13px;
        font-weight: 400;
        min-height: 36px;
    }
    QPushButton:hover {
        background: rgba(255,255,255,0.05);
        color: rgba(255,255,255,0.82);
        border-left: 3px solid rgba(255,255,255,0.12);
    }
)";

static const char *BTN_ACTIVE = R"(
    QPushButton {
        text-align: left;
        padding-left: 22px;
        border: none;
        border-left: 3px solid #4c9aff;
        border-radius: 0px;
        background: rgba(76,154,255,0.10);
        color: #ffffff;
        font-size: 13px;
        font-weight: 500;
        min-height: 36px;
    }
    QPushButton:hover {
        background: rgba(76,154,255,0.14);
        color: #ffffff;
        border-left: 3px solid #4c9aff;
    }
)";

Sidebar::Sidebar(QWidget *parent) : QWidget(parent)
{
    setFixedWidth(215);
    setAttribute(Qt::WA_StyledBackground, true);
    setObjectName("sidebar");

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // Brand
    auto *brand = new QWidget();
    brand->setAttribute(Qt::WA_StyledBackground, true);
    brand->setStyleSheet(
        "background: #141b2d;"
        "border-bottom: 1px solid rgba(255,255,255,0.07);"
    );
    auto *bl = new QVBoxLayout(brand);
    bl->setContentsMargins(20, 18, 20, 16);
    bl->setSpacing(4);

    auto *name = new QLabel("POOJA-TECH");
    name->setStyleSheet(
        "color:#ffffff; font-size:13px; font-weight:700;"
        "letter-spacing:2px; background:transparent;"
    );
    bl->addWidget(name);

    auto *sub = new QLabel("Inventory Management System");
    sub->setStyleSheet(
        "color:rgba(255,255,255,0.30); font-size:10px; background:transparent;"
    );
    bl->addWidget(sub);
    layout->addWidget(brand);

    // Nav
    auto *nav = new QWidget();
    nav->setAttribute(Qt::WA_StyledBackground, true);
    nav->setStyleSheet("background:transparent;");
    m_navLayout = new QVBoxLayout(nav);
    m_navLayout->setContentsMargins(0, 14, 0, 14);
    m_navLayout->setSpacing(0);

    addSection("PRODUCTS", {{"Add Product","add_product"},{"View Products","view_products"},{"Edit History","inv_history"}});
    addSection("ORDERS",   {{"New Order","new_order"},{"Order History","order_history"}});
    addSection("CUSTOMERS",{{"Add Customer","add_customer"},{"Customer List","customer_list"}});
    addSection("REPORTS",  {{"Sales Report","sales_report"}});

    m_navLayout->addStretch();
    layout->addWidget(nav, 1);

    // Footer
    auto *footerLine = new QFrame();
    footerLine->setFrameShape(QFrame::HLine);
    footerLine->setFixedHeight(1);
    footerLine->setStyleSheet("background:rgba(255,255,255,0.06); border:none;");
    layout->addWidget(footerLine);

    auto *ver = new QLabel("Version 1.0.0");
    ver->setStyleSheet(
        "color:rgba(255,255,255,0.18); font-size:10px;"
        "padding:10px 20px; background:transparent;"
    );
    layout->addWidget(ver);

    setStyleSheet("QWidget#sidebar { background: #1c2333; }");
}

void Sidebar::addSection(const QString &title, const QVector<QPair<QString,QString>> &items)
{
    auto *lbl = new QLabel(title);
    lbl->setStyleSheet(
        "color:rgba(255,255,255,0.28); font-size:9px; font-weight:700;"
        "letter-spacing:1.5px; padding:16px 20px 5px 20px; background:transparent;"
    );
    m_navLayout->addWidget(lbl);

    for (const auto &[label, pageId] : items) {
        auto *btn = new QPushButton(label);
        btn->setCursor(Qt::PointingHandCursor);
        btn->setFlat(true);
        btn->setMinimumHeight(36);
        btn->setStyleSheet(BTN_NORMAL);
        connect(btn, &QPushButton::clicked, this, [this, pageId]() {
            onButtonClicked(pageId);
        });
        m_navLayout->addWidget(btn);
        m_buttons.insert(pageId, btn);
    }
}

void Sidebar::onButtonClicked(const QString &pageId)
{
    if (!m_activePageId.isEmpty() && m_buttons.contains(m_activePageId))
        m_buttons[m_activePageId]->setStyleSheet(BTN_NORMAL);

    m_activePageId = pageId;

    if (m_buttons.contains(pageId))
        m_buttons[pageId]->setStyleSheet(BTN_ACTIVE);

    emit navigationRequested(pageId);
}

void Sidebar::setActivePage(const QString &pageId)
{
    if (m_buttons.contains(pageId))
        onButtonClicked(pageId);
}
