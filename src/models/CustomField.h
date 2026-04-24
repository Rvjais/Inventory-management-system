#ifndef CUSTOMFIELD_H
#define CUSTOMFIELD_H

#include <QString>
#include <QStringList>

struct CustomField {
    enum class FieldType {
        Text,
        Number,
        Date,
        Dropdown
    };

    int id = -1;
    QString fieldName;
    FieldType fieldType = FieldType::Text;
    QStringList dropdownOptions; // only used when fieldType == Dropdown
    int displayOrder = 0;
    bool isRequired = false;

    static QString fieldTypeToString(FieldType type) {
        switch (type) {
            case FieldType::Text:     return "text";
            case FieldType::Number:   return "number";
            case FieldType::Date:     return "date";
            case FieldType::Dropdown: return "dropdown";
        }
        return "text";
    }

    static FieldType stringToFieldType(const QString &str) {
        if (str == "number")   return FieldType::Number;
        if (str == "date")     return FieldType::Date;
        if (str == "dropdown") return FieldType::Dropdown;
        return FieldType::Text;
    }
};

#endif // CUSTOMFIELD_H
