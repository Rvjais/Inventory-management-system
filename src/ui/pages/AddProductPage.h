#ifndef ADDPRODUCTPAGE_H
#define ADDPRODUCTPAGE_H

#include <QWidget>

class QLineEdit;
class QDoubleSpinBox;
class QSpinBox;
class QLabel;
class ProductService;
class DynamicFormGenerator;

class AddProductPage : public QWidget {
    Q_OBJECT
public:
    explicit AddProductPage(ProductService *service, QWidget *parent = nullptr);

signals:
    void productSaved();

private slots:
    void onSave();
    void onAddCustomField();
    void refreshCustomFields();

private:
    void setupUi();
    void clearForm();
    void showStatus(const QString &message, bool success);

    ProductService *m_service;

    // Core fields
    QLineEdit *m_nameEdit;
    QLineEdit *m_skuEdit;
    QDoubleSpinBox *m_priceSpin;
    QSpinBox *m_quantitySpin;

    // Dynamic custom fields
    DynamicFormGenerator *m_dynamicForm;

    // Status
    QLabel *m_statusLabel;
};

#endif // ADDPRODUCTPAGE_H
