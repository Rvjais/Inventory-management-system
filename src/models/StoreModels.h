#pragma once
#include <QString>
#include <QVector>
#include <QDate>
#include <QDateTime>
#include <algorithm>

struct Customer {
    int     id       = 0;
    QString name;
    QString email;
    QString phone;
    QString address;
    QDate   addedOn  = QDate::currentDate();
};

struct OrderItem {
    int     productId   = 0;
    QString productName;
    QString sku;
    double  unitPrice   = 0.0;
    int     qty         = 1;
};

struct Order {
    int            id         = 0;
    int            customerId = 0;
    QString        customerName;
    QDate          date       = QDate::currentDate();
    QVector<OrderItem> items;
    QString        status     = "Pending";   // Pending | Confirmed | Shipped | Delivered

    double total() const {
        double t = 0;
        for (const auto &i : items) t += i.unitPrice * i.qty;
        return t;
    }
};

// ── Simple in-memory stores (singletons) ──────────────────────────────────────
class CustomerStore {
public:
    static CustomerStore &instance() { static CustomerStore s; return s; }

    int addCustomer(Customer c) {
        c.id = ++m_nextId;
        m_customers.append(c);
        return c.id;
    }
    void removeCustomer(int id) {
        m_customers.erase(std::remove_if(m_customers.begin(), m_customers.end(),
            [id](const Customer &c){ return c.id == id; }), m_customers.end());
    }
    const QVector<Customer> &all() const { return m_customers; }
    Customer *find(int id) {
        for (auto &c : m_customers) if (c.id == id) return &c;
        return nullptr;
    }

private:
    CustomerStore() = default;
    QVector<Customer> m_customers;
    int m_nextId = 0;
};

class OrderStore {
public:
    static OrderStore &instance() { static OrderStore s; return s; }

    int addOrder(Order o) {
        o.id = ++m_nextId;
        m_orders.append(o);
        return o.id;
    }
    void updateStatus(int id, const QString &status) {
        for (auto &o : m_orders) if (o.id == id) { o.status = status; return; }
    }
    const QVector<Order> &all() const { return m_orders; }

private:
    OrderStore() = default;
    QVector<Order> m_orders;
    int m_nextId = 0;
};

struct InventoryLog {
    int     id        = 0;
    int     productId = 0;
    QString productName;
    QString changeType; // Added | Edited | Removed
    QString details;    // "Qty changed from 10 to 15"
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
};

class HistoryStore {
public:
    static HistoryStore &instance() { static HistoryStore s; return s; }

    void log(int pid, const QString &name, const QString &type, const QString &note) {
        InventoryLog l;
        l.id = ++m_nextId;
        l.productId = pid;
        l.productName = name;
        l.changeType = type;
        l.details = note;
        m_logs.prepend(l); // newest first
    }
    const QVector<InventoryLog> &all() const { return m_logs; }

private:
    HistoryStore() = default;
    QVector<InventoryLog> m_logs;
    int m_nextId = 0;
};
