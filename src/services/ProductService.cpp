#include "ProductService.h"
#include "../data/DatabaseManager.h"
#include "../models/StoreModels.h"
#include <QDebug>

ProductService::ProductService(QObject *parent)
    : QObject(parent)
{
}

bool ProductService::addProduct(Product &product) {
    if (product.name.trimmed().isEmpty()) {
        qWarning() << "Product name is required";
        return false;
    }
    if (product.sku.trimmed().isEmpty()) {
        qWarning() << "Product SKU is required";
        return false;
    }
    if (product.price < 0) {
        qWarning() << "Product price cannot be negative";
        return false;
    }

    bool ok = DatabaseManager::instance().insertProduct(product);
    if (ok) {
        HistoryStore::instance().log(product.id, product.name, "Added", "New product created");
        emit productAdded(product);
    }
    return ok;
}

bool ProductService::updateProduct(const Product &product) {
    auto old = getProduct(product.id);
    bool ok = DatabaseManager::instance().updateProduct(product);
    if (ok) {
        QString details = QString("SKU: %1, Price: %2, Qty: %3")
            .arg(product.sku).arg(product.price).arg(product.quantity);
        HistoryStore::instance().log(product.id, product.name, "Edited", details);
        emit productUpdated(product);
    }
    return ok;
}

bool ProductService::removeProduct(int productId) {
    auto p = getProduct(productId);
    bool ok = DatabaseManager::instance().deleteProduct(productId);
    if (ok) {
        HistoryStore::instance().log(productId, p.name, "Removed", "Product deleted from system");
        emit productRemoved(productId);
    }
    return ok;
}

Product ProductService::getProduct(int productId) {
    return DatabaseManager::instance().getProduct(productId);
}

QVector<Product> ProductService::getAllProducts() {
    return DatabaseManager::instance().getAllProducts();
}

bool ProductService::addCustomField(CustomField &field) {
    if (field.fieldName.trimmed().isEmpty()) {
        qWarning() << "Custom field name is required";
        return false;
    }

    bool ok = DatabaseManager::instance().insertCustomField(field);
    if (ok) {
        emit customFieldAdded(field);
    }
    return ok;
}

bool ProductService::updateCustomField(const CustomField &field) {
    return DatabaseManager::instance().updateCustomField(field);
}

bool ProductService::removeCustomField(int fieldId) {
    bool ok = DatabaseManager::instance().deleteCustomField(fieldId);
    if (ok) {
        emit customFieldRemoved(fieldId);
    }
    return ok;
}

QVector<CustomField> ProductService::getAllCustomFields() {
    return DatabaseManager::instance().getAllCustomFields();
}
