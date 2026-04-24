#ifndef PRODUCTSERVICE_H
#define PRODUCTSERVICE_H

#include <QObject>
#include <QVector>

#include "../models/Product.h"
#include "../models/CustomField.h"

class ProductService : public QObject {
    Q_OBJECT
public:
    explicit ProductService(QObject *parent = nullptr);

    // Products
    bool addProduct(Product &product);
    bool updateProduct(const Product &product);
    bool removeProduct(int productId);
    Product getProduct(int productId);
    QVector<Product> getAllProducts();

    // Custom Fields
    bool addCustomField(CustomField &field);
    bool updateCustomField(const CustomField &field);
    bool removeCustomField(int fieldId);
    QVector<CustomField> getAllCustomFields();

signals:
    void productAdded(const Product &product);
    void productUpdated(const Product &product);
    void productRemoved(int productId);
    void customFieldAdded(const CustomField &field);
    void customFieldRemoved(int fieldId);
};

#endif // PRODUCTSERVICE_H
