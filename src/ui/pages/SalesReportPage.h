#pragma once
#include <QWidget>
class QLabel; class QTableWidget;
class ProductService;

class SalesReportPage : public QWidget {
    Q_OBJECT
public:
    explicit SalesReportPage(ProductService *svc, QWidget *parent = nullptr);
    void refresh();

private:
    void setupUi();
    void buildStats();

    ProductService *m_service;
    QLabel *m_totalRevLabel;
    QLabel *m_totalOrdLabel;
    QLabel *m_totalCustLabel;
    QLabel *m_totalProdLabel;
    QTableWidget *m_table;
};
