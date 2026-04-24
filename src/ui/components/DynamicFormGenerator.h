#ifndef DYNAMICFORMGENERATOR_H
#define DYNAMICFORMGENERATOR_H

#include <QWidget>
#include <QFormLayout>
#include <QMap>
#include <QVariantMap>
#include <QVector>

#include "../../models/CustomField.h"

class QLineEdit;
class QSpinBox;
class QDoubleSpinBox;
class QDateEdit;
class QComboBox;

class DynamicFormGenerator : public QWidget {
    Q_OBJECT
public:
    explicit DynamicFormGenerator(QWidget *parent = nullptr);

    void buildForm(const QVector<CustomField> &fields);
    QVariantMap getValues() const;
    void clearForm();
    bool validate() const;

signals:
    void validationFailed(const QString &message);

private:
    QWidget *createWidgetForField(const CustomField &field);

    QFormLayout *m_formLayout;
    QVector<CustomField> m_fields;
    QMap<int, QWidget *> m_fieldWidgets; // fieldId -> widget
};

#endif // DYNAMICFORMGENERATOR_H
