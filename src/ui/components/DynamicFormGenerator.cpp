#include "DynamicFormGenerator.h"

#include <QLineEdit>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QDateEdit>
#include <QComboBox>
#include <QLabel>

DynamicFormGenerator::DynamicFormGenerator(QWidget *parent)
    : QWidget(parent)
{
    m_formLayout = new QFormLayout(this);
    m_formLayout->setContentsMargins(0, 4, 0, 4);
    m_formLayout->setSpacing(14);
    m_formLayout->setLabelAlignment(Qt::AlignLeft);
    m_formLayout->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
}

void DynamicFormGenerator::buildForm(const QVector<CustomField> &fields) {
    clearForm();
    m_fields = fields;

    for (const CustomField &field : fields) {
        QWidget *widget = createWidgetForField(field);
        QString label = field.fieldName;
        if (field.isRequired)
            label += " *";

        m_formLayout->addRow(label + ":", widget);
        m_fieldWidgets.insert(field.id, widget);
    }
}

QWidget *DynamicFormGenerator::createWidgetForField(const CustomField &field) {
    switch (field.fieldType) {
        case CustomField::FieldType::Text: {
            auto *edit = new QLineEdit(this);
            edit->setPlaceholderText("Enter " + field.fieldName.toLower());
            return edit;
        }
        case CustomField::FieldType::Number: {
            auto *spin = new QDoubleSpinBox(this);
            spin->setRange(-999999999, 999999999);
            spin->setDecimals(2);
            return spin;
        }
        case CustomField::FieldType::Date: {
            auto *dateEdit = new QDateEdit(this);
            dateEdit->setCalendarPopup(true);
            dateEdit->setDate(QDate::currentDate());
            return dateEdit;
        }
        case CustomField::FieldType::Dropdown: {
            auto *combo = new QComboBox(this);
            combo->addItem("-- Select --", "");
            for (const QString &opt : field.dropdownOptions)
                combo->addItem(opt, opt);
            return combo;
        }
    }
    return new QLineEdit(this);
}

QVariantMap DynamicFormGenerator::getValues() const {
    QVariantMap values;

    for (auto it = m_fieldWidgets.constBegin(); it != m_fieldWidgets.constEnd(); ++it) {
        int fieldId = it.key();
        QWidget *widget = it.value();

        if (auto *edit = qobject_cast<QLineEdit *>(widget)) {
            values.insert(QString::number(fieldId), edit->text());
        } else if (auto *spin = qobject_cast<QDoubleSpinBox *>(widget)) {
            values.insert(QString::number(fieldId), spin->value());
        } else if (auto *dateEdit = qobject_cast<QDateEdit *>(widget)) {
            values.insert(QString::number(fieldId), dateEdit->date().toString(Qt::ISODate));
        } else if (auto *combo = qobject_cast<QComboBox *>(widget)) {
            values.insert(QString::number(fieldId), combo->currentData().toString());
        }
    }

    return values;
}

void DynamicFormGenerator::clearForm() {
    while (m_formLayout->rowCount() > 0) {
        m_formLayout->removeRow(0);
    }
    m_fieldWidgets.clear();
    m_fields.clear();
}

bool DynamicFormGenerator::validate() const {
    for (const CustomField &field : m_fields) {
        if (!field.isRequired)
            continue;

        QWidget *widget = m_fieldWidgets.value(field.id);
        if (!widget)
            continue;

        if (auto *edit = qobject_cast<QLineEdit *>(widget)) {
            if (edit->text().trimmed().isEmpty()) {
                emit const_cast<DynamicFormGenerator *>(this)->validationFailed(
                    field.fieldName + " is required");
                return false;
            }
        } else if (auto *combo = qobject_cast<QComboBox *>(widget)) {
            if (combo->currentData().toString().isEmpty()) {
                emit const_cast<DynamicFormGenerator *>(this)->validationFailed(
                    field.fieldName + " is required");
                return false;
            }
        }
    }
    return true;
}
