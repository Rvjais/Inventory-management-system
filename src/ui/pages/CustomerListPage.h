#pragma once
#include <QWidget>
class QTableWidget; class QLabel; class QLineEdit;

class CustomerListPage : public QWidget {
    Q_OBJECT
public:
    explicit CustomerListPage(QWidget *parent = nullptr);
    void refresh();

private slots:
    void onDelete();
    void onSearch(const QString &q);

private:
    void setupUi();
    void populate(const QString &filter = QString());

    QTableWidget *m_table;
    QLabel       *m_countLabel;
    QLabel       *m_selectedLabel;
    QLineEdit    *m_searchEdit;
};
