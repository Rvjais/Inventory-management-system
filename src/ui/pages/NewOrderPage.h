#pragma once
#include <QWidget>
class QComboBox; class QSpinBox; class QTableWidget; class QLabel;
class ProductService;

class NewOrderPage : public QWidget {
    Q_OBJECT
public:
    explicit NewOrderPage(ProductService *svc, QWidget *parent = nullptr);
    void refreshProducts();

signals:
    void orderPlaced();

private slots:
    void onAddLine();
    void onRemoveLine();
    void onSave();

private:
    void setupUi();
    void updateTotal();

    ProductService  *m_service;
    QComboBox       *m_customerCombo;
    QComboBox       *m_productCombo;
    QSpinBox        *m_qtySpinBox;
    QTableWidget    *m_linesTable;
    QLabel          *m_totalLabel;
    QLabel          *m_statusLabel;
};
