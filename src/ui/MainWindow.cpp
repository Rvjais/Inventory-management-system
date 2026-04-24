#include "MainWindow.h"
#include "Sidebar.h"
#include "pages/AddProductPage.h"
#include "pages/ViewProductsPage.h"
#include "pages/NewOrderPage.h"
#include "pages/OrderHistoryPage.h"
#include "pages/AddCustomerPage.h"
#include "pages/CustomerListPage.h"
#include "pages/SalesReportPage.h"
#include "pages/InventoryHistoryPage.h"
#include "../services/ProductService.h"

#include <QStackedWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QFrame>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    m_productService = new ProductService(this);
    setupUi();
    registerPages();
    m_sidebar->setActivePage("add_product");
}

void MainWindow::setupUi()
{
    setWindowTitle("Pooja-Tech — Inventory Management");
    resize(1200, 760);
    setMinimumSize(960, 600);

    auto *central = new QWidget(this);
    auto *mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    m_sidebar = new Sidebar(this);
    connect(m_sidebar, &Sidebar::navigationRequested, this, &MainWindow::onNavigationRequested);

    m_stackedWidget = new QStackedWidget(this);
    m_stackedWidget->setObjectName("contentArea");

    mainLayout->addWidget(m_sidebar);
    mainLayout->addWidget(m_stackedWidget, 1);
    setCentralWidget(central);

    // ── Global Enterprise Stylesheet ─────────────────────────────────────────
    setStyleSheet(R"(
        QMainWindow                  { background: #f4f5f7; }
        QStackedWidget#contentArea   { background: #f4f5f7; }
        QScrollArea                  { background: transparent; border: none; }
        QScrollArea > QWidget > QWidget { background: transparent; }

        /* Inputs */
        QLineEdit, QSpinBox, QDoubleSpinBox, QDateEdit, QComboBox {
            padding: 5px 9px;
            border: 1px solid #dfe1e6;
            border-radius: 3px;
            background: #ffffff;
            color: #172b4d;
            font-size: 13px;
            min-height: 30px;
            selection-background-color: #0052cc;
            selection-color: #ffffff;
        }
        QLineEdit:focus, QSpinBox:focus, QDoubleSpinBox:focus,
        QDateEdit:focus, QComboBox:focus { border-color: #4c9aff; }
        QLineEdit:hover, QSpinBox:hover, QDoubleSpinBox:hover,
        QDateEdit:hover, QComboBox:hover { border-color: #b3bac5; }

        /* Spinbox arrows */
        QSpinBox::up-button, QSpinBox::down-button,
        QDoubleSpinBox::up-button, QDoubleSpinBox::down-button {
            border: none; background: #f4f5f7; width: 16px;
        }
        QSpinBox::up-button:hover, QSpinBox::down-button:hover,
        QDoubleSpinBox::up-button:hover, QDoubleSpinBox::down-button:hover {
            background: #dfe1e6;
        }
        QDateEdit::drop-down, QComboBox::drop-down {
            border: none; background: transparent; width: 22px;
        }
        QComboBox QAbstractItemView {
            background-color: #ffffff;
            color: #172b4d;
            border: 1px solid #b3bac5;
            selection-background-color: #0052cc;
            selection-color: #ffffff;
            outline: none;
        }
        QComboBox QAbstractItemView::item {
            min-height: 32px;
            padding-left: 10px;
            color: #172b4d;
            background-color: #ffffff;
        }
        QComboBox QAbstractItemView::item:selected {
            background-color: #0052cc;
            color: #ffffff;
        }
        /* SpinBox (Quantity/Price) */
        QSpinBox, QDoubleSpinBox {
            padding: 4px 10px;
            border: 1px solid #dfe1e6;
            border-radius: 3px;
            background: #ffffff;
            color: #172b4d;
            selection-background-color: #deebff;
            font-size: 13px;
        }
        QSpinBox::up-button, QDoubleSpinBox::up-button {
            subcontrol-origin: border;
            subcontrol-position: top right;
            width: 20px;
            border-left: 1px solid #dfe1e6;
            background: #f4f5f7;
            border-top-right-radius: 3px;
        }
        QSpinBox::down-button, QDoubleSpinBox::down-button {
            subcontrol-origin: border;
            subcontrol-position: bottom right;
            width: 20px;
            border-left: 1px solid #dfe1e6;
            background: #f4f5f7;
            border-bottom-right-radius: 3px;
        }
        QSpinBox::up-button:hover, QDoubleSpinBox::up-button:hover,
        QSpinBox::down-button:hover, QDoubleSpinBox::down-button:hover {
            background: #ebecf0;
        }
        QSpinBox::up-arrow, QDoubleSpinBox::up-arrow { width: 7px; height: 7px; image: url(none); border-left: 4px solid transparent; border-right: 4px solid transparent; border-bottom: 5px solid #5e6c84; }
        QSpinBox::down-arrow, QDoubleSpinBox::down-arrow { width: 7px; height: 7px; image: url(none); border-left: 4px solid transparent; border-right: 4px solid transparent; border-top: 5px solid #5e6c84; }

        /* Tables Alignment */
        QHeaderView::section {
            background: #f4f5f7;
            color: #5e6c84;
            padding: 8px 12px;
            border: none;
            border-bottom: 2px solid #dfe1e6;
            font-size: 11px;
            font-weight: 700;
            text-transform: uppercase;
            text-align: left;
        }
        /* Checkbox */
        QCheckBox { 
            color: #172b4d; 
            font-size: 13px; 
            font-weight: 500;
            spacing: 8px; 
        }
        QCheckBox::indicator {
            width: 18px; 
            height: 18px; 
            border-radius: 3px;
            border: 2px solid #b3bac5; 
            background: white;
        }
        QCheckBox::indicator:checked { 
            background: #0052cc; 
            border-color: #0052cc;
            image: url(:/icons/check.png); /* Fallback to color if no image */
        }
        QCheckBox::indicator:hover { 
            border-color: #0052cc; 
        }

        /* Labels */
        QLabel { color: #172b4d; }

        /* Scrollbars */
        QScrollBar:vertical {
            background: transparent; width: 6px; border-radius: 3px;
        }
        QScrollBar::handle:vertical {
            background: #c1c7d0; border-radius: 3px; min-height: 24px;
        }
        QScrollBar::handle:vertical:hover { background: #8993a4; }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
        QScrollBar:horizontal {
            background: transparent; height: 6px; border-radius: 3px;
        }
        QScrollBar::handle:horizontal {
            background: #c1c7d0; border-radius: 3px; min-width: 24px;
        }
        QScrollBar::handle:horizontal:hover { background: #8993a4; }
        QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width: 0; }

        /* Tooltip */
        QToolTip {
            background: #172b4d; color: #ffffff;
            border: none; border-radius: 3px; padding: 4px 8px; font-size: 12px;
        }
    )");
}

void MainWindow::registerPages()
{
    auto *addProdPage  = new AddProductPage(m_productService, this);
    auto *viewProdPage = new ViewProductsPage(m_productService, this);
    
    auto *newOrderPage = new NewOrderPage(m_productService, this);
    auto *ordHistPage  = new OrderHistoryPage(this);
    
    auto *addCustPage  = new AddCustomerPage(this);
    auto *custListPage = new CustomerListPage(this);
    
    auto *reportPage   = new SalesReportPage(m_productService, this);
    auto *histLogPage  = new InventoryHistoryPage(this);

    // Wire up updates
    connect(addProdPage, &AddProductPage::productSaved, viewProdPage, &ViewProductsPage::refreshTable);
    connect(addProdPage, &AddProductPage::productSaved, newOrderPage, &NewOrderPage::refreshProducts);
    
    connect(addCustPage, &AddCustomerPage::customerAdded, custListPage, &CustomerListPage::refresh);
    
    connect(newOrderPage, &NewOrderPage::orderPlaced, ordHistPage, &OrderHistoryPage::refresh);
    connect(newOrderPage, &NewOrderPage::orderPlaced, reportPage, &SalesReportPage::refresh);

    m_pageIndex["add_product"]   = m_stackedWidget->addWidget(addProdPage);
    m_pageIndex["view_products"] = m_stackedWidget->addWidget(viewProdPage);
    m_pageIndex["new_order"]     = m_stackedWidget->addWidget(newOrderPage);
    m_pageIndex["order_history"] = m_stackedWidget->addWidget(ordHistPage);
    m_pageIndex["add_customer"]  = m_stackedWidget->addWidget(addCustPage);
    m_pageIndex["customer_list"] = m_stackedWidget->addWidget(custListPage);
    m_pageIndex["sales_report"]  = m_stackedWidget->addWidget(reportPage);
    m_pageIndex["inv_history"]   = m_stackedWidget->addWidget(histLogPage);

    // Refresh history when products change
    connect(m_productService, &ProductService::productUpdated, histLogPage, &InventoryHistoryPage::refresh);
    connect(m_productService, &ProductService::productAdded,   histLogPage, &InventoryHistoryPage::refresh);
    connect(m_productService, &ProductService::productRemoved, histLogPage, &InventoryHistoryPage::refresh);
}

QWidget *MainWindow::createPlaceholderPage(const QString &title, const QString &desc)
{
    auto *page = new QWidget(this);
    page->setStyleSheet("background: #f4f5f7;");
    auto *layout = new QVBoxLayout(page);
    layout->setAlignment(Qt::AlignCenter);

    auto *card = new QWidget();
    card->setAttribute(Qt::WA_StyledBackground, true);
    card->setFixedSize(440, 190);
    card->setStyleSheet("background:white; border:1px solid #dfe1e6; border-radius:4px;");

    auto *cl = new QVBoxLayout(card);
    cl->setContentsMargins(28, 22, 28, 22);
    cl->setSpacing(10);

    auto *t = new QLabel(title);
    t->setStyleSheet("font-size:17px; font-weight:600; color:#172b4d; background:transparent;");
    cl->addWidget(t);

    auto *sep = new QFrame();
    sep->setFrameShape(QFrame::HLine);
    sep->setFixedHeight(1);
    sep->setStyleSheet("background:#dfe1e6; border:none;");
    cl->addWidget(sep);

    auto *d = new QLabel(desc);
    d->setStyleSheet("font-size:13px; color:#5e6c84; background:transparent;");
    d->setWordWrap(true);
    cl->addWidget(d);

    auto *s = new QLabel("Scheduled for Q3 2026");
    s->setStyleSheet("font-size:11px; color:#b3bac5; background:transparent; margin-top:6px;");
    cl->addWidget(s);

    layout->addWidget(card);
    return page;
}

void MainWindow::onNavigationRequested(const QString &pageId)
{
    if (m_pageIndex.contains(pageId))
        m_stackedWidget->setCurrentIndex(m_pageIndex[pageId]);
}
