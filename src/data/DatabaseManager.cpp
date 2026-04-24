#include "DatabaseManager.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QJsonArray>
#include <QJsonDocument>

DatabaseManager &DatabaseManager::instance() {
    static DatabaseManager inst;
    return inst;
}

DatabaseManager::~DatabaseManager() {
    close();
}

bool DatabaseManager::initialize(const QString &dbPath) {
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(dbPath);

    if (!m_db.open()) {
        qCritical() << "Failed to open database:" << m_db.lastError().text();
        return false;
    }

    // Enable WAL mode and foreign keys
    QSqlQuery pragma(m_db);
    pragma.exec("PRAGMA journal_mode=WAL");
    pragma.exec("PRAGMA foreign_keys=ON");

    return createTables();
}

void DatabaseManager::close() {
    if (m_db.isOpen()) {
        m_db.close();
    }
}

bool DatabaseManager::createTables() {
    QSqlQuery query(m_db);

    bool ok = query.exec(
        "CREATE TABLE IF NOT EXISTS products ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  name TEXT NOT NULL,"
        "  sku TEXT UNIQUE NOT NULL,"
        "  price REAL NOT NULL DEFAULT 0,"
        "  quantity INTEGER NOT NULL DEFAULT 0,"
        "  created_at TEXT NOT NULL DEFAULT (datetime('now')),"
        "  updated_at TEXT NOT NULL DEFAULT (datetime('now'))"
        ")"
    );
    if (!ok) {
        qCritical() << "Failed to create products table:" << query.lastError().text();
        return false;
    }

    ok = query.exec(
        "CREATE TABLE IF NOT EXISTS custom_fields ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  field_name TEXT NOT NULL,"
        "  field_type TEXT NOT NULL DEFAULT 'text',"
        "  dropdown_options TEXT,"
        "  display_order INTEGER NOT NULL DEFAULT 0,"
        "  is_required INTEGER NOT NULL DEFAULT 0,"
        "  created_at TEXT NOT NULL DEFAULT (datetime('now'))"
        ")"
    );
    if (!ok) {
        qCritical() << "Failed to create custom_fields table:" << query.lastError().text();
        return false;
    }

    ok = query.exec(
        "CREATE TABLE IF NOT EXISTS product_field_values ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  product_id INTEGER NOT NULL,"
        "  field_id INTEGER NOT NULL,"
        "  value TEXT,"
        "  FOREIGN KEY (product_id) REFERENCES products(id) ON DELETE CASCADE,"
        "  FOREIGN KEY (field_id) REFERENCES custom_fields(id) ON DELETE CASCADE,"
        "  UNIQUE(product_id, field_id)"
        ")"
    );
    if (!ok) {
        qCritical() << "Failed to create product_field_values table:" << query.lastError().text();
        return false;
    }

    return true;
}

// --- Products ---

bool DatabaseManager::insertProduct(Product &product) {
    QSqlQuery query(m_db);
    query.prepare(
        "INSERT INTO products (name, sku, price, quantity) "
        "VALUES (:name, :sku, :price, :quantity)"
    );
    query.bindValue(":name", product.name);
    query.bindValue(":sku", product.sku);
    query.bindValue(":price", product.price);
    query.bindValue(":quantity", product.quantity);

    if (!query.exec()) {
        qWarning() << "insertProduct failed:" << query.lastError().text();
        return false;
    }

    product.id = query.lastInsertId().toInt();

    if (!product.customFieldValues.isEmpty()) {
        return saveProductFieldValues(product.id, product.customFieldValues);
    }
    return true;
}

bool DatabaseManager::updateProduct(const Product &product) {
    QSqlQuery query(m_db);
    query.prepare(
        "UPDATE products SET name=:name, sku=:sku, price=:price, "
        "quantity=:quantity, updated_at=datetime('now') WHERE id=:id"
    );
    query.bindValue(":name", product.name);
    query.bindValue(":sku", product.sku);
    query.bindValue(":price", product.price);
    query.bindValue(":quantity", product.quantity);
    query.bindValue(":id", product.id);

    if (!query.exec()) {
        qWarning() << "updateProduct failed:" << query.lastError().text();
        return false;
    }

    return saveProductFieldValues(product.id, product.customFieldValues);
}

bool DatabaseManager::deleteProduct(int productId) {
    QSqlQuery query(m_db);
    query.prepare("DELETE FROM products WHERE id=:id");
    query.bindValue(":id", productId);

    if (!query.exec()) {
        qWarning() << "deleteProduct failed:" << query.lastError().text();
        return false;
    }
    return true;
}

Product DatabaseManager::getProduct(int productId) {
    Product p;
    QSqlQuery query(m_db);
    query.prepare("SELECT id, name, sku, price, quantity, created_at, updated_at FROM products WHERE id=:id");
    query.bindValue(":id", productId);

    if (query.exec() && query.next()) {
        p.id = query.value(0).toInt();
        p.name = query.value(1).toString();
        p.sku = query.value(2).toString();
        p.price = query.value(3).toDouble();
        p.quantity = query.value(4).toInt();
        p.createdAt = QDateTime::fromString(query.value(5).toString(), Qt::ISODate);
        p.updatedAt = QDateTime::fromString(query.value(6).toString(), Qt::ISODate);
        p.customFieldValues = getProductFieldValues(p.id);
    }
    return p;
}

QVector<Product> DatabaseManager::getAllProducts() {
    QVector<Product> products;
    QSqlQuery query(m_db);
    query.exec("SELECT id, name, sku, price, quantity, created_at, updated_at FROM products ORDER BY id DESC");

    while (query.next()) {
        Product p;
        p.id = query.value(0).toInt();
        p.name = query.value(1).toString();
        p.sku = query.value(2).toString();
        p.price = query.value(3).toDouble();
        p.quantity = query.value(4).toInt();
        p.createdAt = QDateTime::fromString(query.value(5).toString(), Qt::ISODate);
        p.updatedAt = QDateTime::fromString(query.value(6).toString(), Qt::ISODate);
        p.customFieldValues = getProductFieldValues(p.id);
        products.append(p);
    }
    return products;
}

// --- Custom Fields ---

bool DatabaseManager::insertCustomField(CustomField &field) {
    QSqlQuery query(m_db);
    query.prepare(
        "INSERT INTO custom_fields (field_name, field_type, dropdown_options, display_order, is_required) "
        "VALUES (:name, :type, :options, :order, :required)"
    );
    query.bindValue(":name", field.fieldName);
    query.bindValue(":type", CustomField::fieldTypeToString(field.fieldType));

    QJsonArray arr;
    for (const QString &opt : field.dropdownOptions)
        arr.append(opt);
    query.bindValue(":options", field.dropdownOptions.isEmpty() ? QVariant() : QString(QJsonDocument(arr).toJson(QJsonDocument::Compact)));
    query.bindValue(":order", field.displayOrder);
    query.bindValue(":required", field.isRequired ? 1 : 0);

    if (!query.exec()) {
        qWarning() << "insertCustomField failed:" << query.lastError().text();
        return false;
    }

    field.id = query.lastInsertId().toInt();
    return true;
}

bool DatabaseManager::updateCustomField(const CustomField &field) {
    QSqlQuery query(m_db);
    query.prepare(
        "UPDATE custom_fields SET field_name=:name, field_type=:type, "
        "dropdown_options=:options, display_order=:order, is_required=:required "
        "WHERE id=:id"
    );
    query.bindValue(":name", field.fieldName);
    query.bindValue(":type", CustomField::fieldTypeToString(field.fieldType));

    QJsonArray arr;
    for (const QString &opt : field.dropdownOptions)
        arr.append(opt);
    query.bindValue(":options", field.dropdownOptions.isEmpty() ? QVariant() : QString(QJsonDocument(arr).toJson(QJsonDocument::Compact)));
    query.bindValue(":order", field.displayOrder);
    query.bindValue(":required", field.isRequired ? 1 : 0);
    query.bindValue(":id", field.id);

    if (!query.exec()) {
        qWarning() << "updateCustomField failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::deleteCustomField(int fieldId) {
    QSqlQuery query(m_db);
    query.prepare("DELETE FROM custom_fields WHERE id=:id");
    query.bindValue(":id", fieldId);

    if (!query.exec()) {
        qWarning() << "deleteCustomField failed:" << query.lastError().text();
        return false;
    }
    return true;
}

QVector<CustomField> DatabaseManager::getAllCustomFields() {
    QVector<CustomField> fields;
    QSqlQuery query(m_db);
    query.exec("SELECT id, field_name, field_type, dropdown_options, display_order, is_required FROM custom_fields ORDER BY display_order");

    while (query.next()) {
        CustomField f;
        f.id = query.value(0).toInt();
        f.fieldName = query.value(1).toString();
        f.fieldType = CustomField::stringToFieldType(query.value(2).toString());

        QString optJson = query.value(3).toString();
        if (!optJson.isEmpty()) {
            QJsonArray arr = QJsonDocument::fromJson(optJson.toUtf8()).array();
            for (const QJsonValue &v : arr)
                f.dropdownOptions.append(v.toString());
        }

        f.displayOrder = query.value(4).toInt();
        f.isRequired = query.value(5).toBool();
        fields.append(f);
    }
    return fields;
}

// --- Product Field Values ---

bool DatabaseManager::saveProductFieldValues(int productId, const QVariantMap &values) {
    QSqlQuery query(m_db);
    query.prepare(
        "INSERT OR REPLACE INTO product_field_values (product_id, field_id, value) "
        "VALUES (:pid, :fid, :val)"
    );

    for (auto it = values.constBegin(); it != values.constEnd(); ++it) {
        query.bindValue(":pid", productId);
        query.bindValue(":fid", it.key().toInt());
        query.bindValue(":val", it.value().toString());

        if (!query.exec()) {
            qWarning() << "saveProductFieldValues failed for field" << it.key() << ":" << query.lastError().text();
            return false;
        }
    }
    return true;
}

QVariantMap DatabaseManager::getProductFieldValues(int productId) {
    QVariantMap values;
    QSqlQuery query(m_db);
    query.prepare("SELECT field_id, value FROM product_field_values WHERE product_id=:pid");
    query.bindValue(":pid", productId);

    if (query.exec()) {
        while (query.next()) {
            values.insert(QString::number(query.value(0).toInt()), query.value(1));
        }
    }
    return values;
}
