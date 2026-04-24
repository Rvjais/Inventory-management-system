#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QVector>
#include <QVariantMap>

#include "../models/Product.h"
#include "../models/CustomField.h"

class DatabaseManager {
public:
    static DatabaseManager &instance();

    bool initialize(const QString &dbPath);
    void close();

    // Products
    bool insertProduct(Product &product);
    bool updateProduct(const Product &product);
    bool deleteProduct(int productId);
    Product getProduct(int productId);
    QVector<Product> getAllProducts();

    // Custom Fields
    bool insertCustomField(CustomField &field);
    bool updateCustomField(const CustomField &field);
    bool deleteCustomField(int fieldId);
    QVector<CustomField> getAllCustomFields();

    // Product Field Values
    bool saveProductFieldValues(int productId, const QVariantMap &values);
    QVariantMap getProductFieldValues(int productId);

private:
    DatabaseManager() = default;
    ~DatabaseManager();
    DatabaseManager(const DatabaseManager &) = delete;
    DatabaseManager &operator=(const DatabaseManager &) = delete;

    bool createTables();

    QSqlDatabase m_db;
};

#endif // DATABASEMANAGER_H
