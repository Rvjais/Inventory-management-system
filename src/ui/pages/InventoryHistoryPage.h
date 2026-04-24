#ifndef INVENTORYHISTORYPAGE_H
#define INVENTORYHISTORYPAGE_H

#include <QWidget>

class QTableWidget;
class QLabel;

class InventoryHistoryPage : public QWidget {
    Q_OBJECT
public:
    explicit InventoryHistoryPage(QWidget *parent = nullptr);
    void refresh();

private:
    void setupUi();
    
    QTableWidget *m_table;
    QLabel *m_countLabel;
};

#endif // INVENTORYHISTORYPAGE_H
