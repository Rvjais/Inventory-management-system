#pragma once
#include <QWidget>
class QTableWidget; class QLabel; class QComboBox;

class OrderHistoryPage : public QWidget {
    Q_OBJECT
public:
    explicit OrderHistoryPage(QWidget *parent = nullptr);
    void refresh();

private slots:
    void onStatusChanged(int row, int col);

private:
    void setupUi();
    QTableWidget *m_table;
    QLabel       *m_countLabel;
};
