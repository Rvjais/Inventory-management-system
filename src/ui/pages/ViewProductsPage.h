#ifndef VIEWPRODUCTSPAGE_H
#define VIEWPRODUCTSPAGE_H

#include <QWidget>
#include <QVector>
#include "../../models/Product.h"
#include "../../models/CustomField.h"

class QTableWidget;
class QLabel;
class QLineEdit;
class ProductService;

class ViewProductsPage : public QWidget {
    Q_OBJECT
public:
    explicit ViewProductsPage(ProductService *service, QWidget *parent = nullptr);

public slots:
    void refreshTable();

private slots:
    void onDeleteClicked();
    void onEditClicked();
    void onSearchChanged(const QString &text);

private:
    void setupUi();
    void applyFilter(const QString &query);

    ProductService *m_service;
    QTableWidget *m_table;
    QLabel *m_countLabel;
    QLabel *m_selectedLabel;
    QLineEdit *m_searchEdit;

    // Cached data for filtering
    QVector<Product> m_allProducts;
    QVector<CustomField> m_customFields;
};

#endif // VIEWPRODUCTSPAGE_H
