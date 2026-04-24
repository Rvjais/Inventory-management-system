#pragma once
#include <QWidget>
class QLineEdit; class QTextEdit; class QLabel;

class AddCustomerPage : public QWidget {
    Q_OBJECT
public:
    explicit AddCustomerPage(QWidget *parent = nullptr);

signals:
    void customerAdded();

private slots:
    void onSave();

private:
    void setupUi();
    void clearForm();
    void showStatus(const QString &msg, bool ok);

    QLineEdit *m_nameEdit;
    QLineEdit *m_emailEdit;
    QLineEdit *m_phoneEdit;
    QLineEdit *m_companyEdit;
    QTextEdit *m_addressEdit;
    QLabel    *m_statusLabel;
};
