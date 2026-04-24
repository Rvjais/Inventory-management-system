#ifndef PRODUCT_H
#define PRODUCT_H

#include <QString>
#include <QVariantMap>
#include <QDateTime>

struct Product {
    int id = -1;
    QString name;
    QString sku;
    double price = 0.0;
    int quantity = 0;
    QDateTime createdAt;
    QDateTime updatedAt;

    // custom field values: fieldId -> value
    QVariantMap customFieldValues;
};

#endif // PRODUCT_H
