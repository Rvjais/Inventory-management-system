#include "AddProductPage.h"
#include "../components/DynamicFormGenerator.h"
#include "../../services/ProductService.h"
#include "../../models/Product.h"
#include "../../models/CustomField.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QPushButton>
#include <QLabel>
#include <QScrollArea>
#include <QMessageBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QComboBox>
#include <QCheckBox>
#include <QTimer>
#include <QFrame>

// ── Helper: create a styled section card ─────────────────────────────────────
static QWidget *makeCard() {
    auto *w = new QWidget();
    w->setAttribute(Qt::WA_StyledBackground, true);
    w->setStyleSheet(
        "background:#ffffff;"
        "border:1px solid #dfe1e6;"
        "border-radius:3px;"
    );
    return w;
}

// ── Helper: field label ───────────────────────────────────────────────────────
static QLabel *makeLabel(const QString &text) {
    auto *l = new QLabel(text);
    l->setStyleSheet(
        "font-size:12px; font-weight:600; color:#172b4d;"
        "background:transparent; margin-bottom:4px; margin-top:8px;"
    );
    return l;
}

// ── Helper: section title ─────────────────────────────────────────────────────
static QLabel *makeSectionTitle(const QString &text) {
    auto *l = new QLabel(text);
    l->setStyleSheet(
        "font-size:13px; font-weight:600; color:#172b4d;"
        "background:transparent; padding-bottom:10px;"
    );
    return l;
}

// ── Helper: horizontal rule ───────────────────────────────────────────────────
static QFrame *makeRule() {
    auto *f = new QFrame();
    f->setFrameShape(QFrame::HLine);
    f->setFixedHeight(1);
    f->setStyleSheet("background:#dfe1e6; border:none;");
    return f;
}

AddProductPage::AddProductPage(ProductService *service, QWidget *parent)
    : QWidget(parent), m_service(service)
{
    setupUi();
    refreshCustomFields();
    connect(m_service, &ProductService::customFieldAdded,  this, &AddProductPage::refreshCustomFields);
    connect(m_service, &ProductService::customFieldRemoved, this, &AddProductPage::refreshCustomFields);
}

void AddProductPage::setupUi()
{
    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->setSpacing(0);

    // ── Page Header ───────────────────────────────────────────────────────────
    auto *header = new QWidget();
    header->setAttribute(Qt::WA_StyledBackground, true);
    header->setStyleSheet("background:#ffffff; border-bottom:1px solid #dfe1e6;");
    auto *hl = new QVBoxLayout(header);
    hl->setContentsMargins(28, 14, 28, 14);
    hl->setSpacing(3);

    auto *crumb = new QLabel("Products  /  Add New Product");
    crumb->setStyleSheet("font-size:11px; color:#5e6c84; background:transparent;");
    hl->addWidget(crumb);

    auto *title = new QLabel("Add New Product");
    title->setStyleSheet("font-size:19px; font-weight:600; color:#172b4d; background:transparent;");
    hl->addWidget(title);
    outerLayout->addWidget(header);

    // ── Scroll Area ───────────────────────────────────────────────────────────
    auto *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);

    auto *content = new QWidget();
    content->setStyleSheet("background:transparent;");
    auto *cl = new QVBoxLayout(content);
    cl->setContentsMargins(28, 22, 28, 22);
    cl->setSpacing(16);

    // ── Product Information Card ──────────────────────────────────────────────
    auto *infoCard = makeCard();
    auto *il = new QVBoxLayout(infoCard);
    il->setContentsMargins(22, 18, 22, 22);
    il->setSpacing(0);
    il->addWidget(makeSectionTitle("Product Information"));
    il->addWidget(makeRule());

    // 2-column field grid
    auto *grid = new QWidget();
    grid->setStyleSheet("background:transparent;");
    auto *gl = new QHBoxLayout(grid);
    gl->setContentsMargins(0, 16, 0, 0);
    gl->setSpacing(20);

    auto *leftCol  = new QVBoxLayout(); leftCol->setSpacing(4);
    auto *rightCol = new QVBoxLayout(); rightCol->setSpacing(4);

    leftCol->addWidget(makeLabel("Product Name *"));
    m_nameEdit = new QLineEdit();
    m_nameEdit->setPlaceholderText("Enter product name");
    m_nameEdit->setMinimumHeight(32);
    leftCol->addWidget(m_nameEdit);
    leftCol->addSpacing(12);

    leftCol->addWidget(makeLabel("Price *"));
    m_priceSpin = new QDoubleSpinBox();
    m_priceSpin->setRange(0, 999999999); m_priceSpin->setDecimals(2); m_priceSpin->setPrefix("₹ ");
    m_priceSpin->setMinimumHeight(32);
    leftCol->addWidget(m_priceSpin);

    rightCol->addWidget(makeLabel("SKU *"));
    m_skuEdit = new QLineEdit();
    m_skuEdit->setPlaceholderText("e.g. SKU-001");
    m_skuEdit->setMinimumHeight(32);
    rightCol->addWidget(m_skuEdit);
    rightCol->addSpacing(12);

    rightCol->addWidget(makeLabel("Quantity"));
    m_quantitySpin = new QSpinBox();
    m_quantitySpin->setRange(0, 999999999);
    m_quantitySpin->setMinimumHeight(32);
    rightCol->addWidget(m_quantitySpin);

    gl->addLayout(leftCol);
    gl->addLayout(rightCol);
    il->addWidget(grid);
    cl->addWidget(infoCard);

    // ── Custom Fields Card ────────────────────────────────────────────────────
    auto *customCard = makeCard();
    auto *cfl = new QVBoxLayout(customCard);
    cfl->setContentsMargins(22, 18, 22, 20);
    cfl->setSpacing(0);
    cfl->addWidget(makeSectionTitle("Custom Fields"));
    cfl->addWidget(makeRule());
    cfl->addSpacing(14);

    m_dynamicForm = new DynamicFormGenerator();
    cfl->addWidget(m_dynamicForm);
    connect(m_dynamicForm, &DynamicFormGenerator::validationFailed,
            this, [this](const QString &msg){ showStatus(msg, false); });

    cfl->addSpacing(12);
    auto *addFieldBtn = new QPushButton("+ Add Custom Field");
    addFieldBtn->setCursor(Qt::PointingHandCursor);
    addFieldBtn->setFlat(true);
    addFieldBtn->setStyleSheet(
        "QPushButton { text-align:left; color:#0052cc; background:transparent;"
        "border:none; font-size:13px; font-weight:500; padding:0; }"
        "QPushButton:hover { color:#0065ff; text-decoration:underline; }"
    );
    connect(addFieldBtn, &QPushButton::clicked, this, &AddProductPage::onAddCustomField);
    cfl->addWidget(addFieldBtn);
    cl->addWidget(customCard);

    // ── Status ────────────────────────────────────────────────────────────────
    m_statusLabel = new QLabel();
    m_statusLabel->setVisible(false);
    m_statusLabel->setWordWrap(true);
    cl->addWidget(m_statusLabel);

    // ── Buttons ───────────────────────────────────────────────────────────────
    auto *btnRow = new QHBoxLayout();
    btnRow->setSpacing(10);
    btnRow->addStretch();

    auto *clearBtn = new QPushButton("Clear");
    clearBtn->setMinimumHeight(34); clearBtn->setMinimumWidth(90);
    clearBtn->setCursor(Qt::PointingHandCursor);
    clearBtn->setStyleSheet(
        "QPushButton { background:#ffffff; color:#172b4d; border:1px solid #dfe1e6;"
        "border-radius:3px; font-size:13px; font-weight:500; padding:0 16px; }"
        "QPushButton:hover { background:#f4f5f7; border-color:#b3bac5; }"
        "QPushButton:pressed { background:#ebecf0; }"
    );
    connect(clearBtn, &QPushButton::clicked, this, &AddProductPage::clearForm);
    btnRow->addWidget(clearBtn);

    auto *saveBtn = new QPushButton("Save Product");
    saveBtn->setMinimumHeight(34); saveBtn->setMinimumWidth(120);
    saveBtn->setCursor(Qt::PointingHandCursor);
    saveBtn->setStyleSheet(
        "QPushButton { background:#0052cc; color:#ffffff; border:none;"
        "border-radius:3px; font-size:13px; font-weight:500; padding:0 20px; }"
        "QPushButton:hover { background:#0065ff; }"
        "QPushButton:pressed { background:#0747a6; }"
    );
    connect(saveBtn, &QPushButton::clicked, this, &AddProductPage::onSave);
    btnRow->addWidget(saveBtn);

    cl->addLayout(btnRow);
    cl->addStretch();
    scroll->setWidget(content);
    outerLayout->addWidget(scroll);
}

void AddProductPage::showStatus(const QString &msg, bool ok)
{
    if (ok) {
        m_statusLabel->setStyleSheet(
            "background:#e3fcef; color:#006644; border:1px solid #abf5d1;"
            "border-left:3px solid #00875a; border-radius:3px;"
            "font-size:13px; padding:10px 12px;"
        );
    } else {
        m_statusLabel->setStyleSheet(
            "background:#ffebe6; color:#bf2600; border:1px solid #ffbdad;"
            "border-left:3px solid #de350b; border-radius:3px;"
            "font-size:13px; padding:10px 12px;"
        );
    }
    m_statusLabel->setText(msg);
    m_statusLabel->setVisible(true);
}

void AddProductPage::onSave()
{
    if (m_nameEdit->text().trimmed().isEmpty()) {
        showStatus("Product name is required.", false);
        m_nameEdit->setFocus(); return;
    }
    if (m_skuEdit->text().trimmed().isEmpty()) {
        showStatus("SKU is required.", false);
        m_skuEdit->setFocus(); return;
    }
    if (!m_dynamicForm->validate()) return;

    Product p;
    p.name = m_nameEdit->text().trimmed();
    p.sku  = m_skuEdit->text().trimmed();
    p.price    = m_priceSpin->value();
    p.quantity = m_quantitySpin->value();
    p.customFieldValues = m_dynamicForm->getValues();

    if (m_service->addProduct(p)) {
        showStatus("Product saved successfully. ID: " + QString::number(p.id), true);
        clearForm();
        emit productSaved();
        QTimer::singleShot(4000, this, [this](){ m_statusLabel->setVisible(false); });
    } else {
        showStatus("Failed to save. A product with this SKU may already exist.", false);
    }
}

void AddProductPage::onAddCustomField()
{
    QDialog dlg(this);
    dlg.setWindowTitle("Add Custom Field");
    dlg.setMinimumWidth(380);
    dlg.setStyleSheet(
        "QDialog { background:#ffffff; }"
        "QLabel  { font-size:12px; font-weight:600; color:#5e6c84; }"
        "QLineEdit, QComboBox { padding:5px 9px; border:1px solid #dfe1e6;"
        "  border-radius:3px; background:#ffffff; color:#172b4d;"
        "  font-size:13px; min-height:30px; }"
        "QLineEdit:focus, QComboBox:focus { border-color:#4c9aff; }"
        "QCheckBox { color:#172b4d; font-size:13px; font-weight:400; spacing:7px; }"
        "QDialogButtonBox QPushButton { padding:6px 16px; border-radius:3px;"
        "  font-size:13px; font-weight:500; min-width:80px; min-height:30px; }"
    );

    auto *ml = new QVBoxLayout(&dlg);
    ml->setContentsMargins(20, 18, 20, 18);
    ml->setSpacing(14);

    auto *dlgTitle = new QLabel("Configure Custom Field");
    dlgTitle->setStyleSheet("font-size:15px; font-weight:600; color:#172b4d;");
    ml->addWidget(dlgTitle);
    ml->addWidget(makeRule());

    auto *form = new QFormLayout();
    form->setSpacing(12);
    form->setLabelAlignment(Qt::AlignLeft);

    auto *nameEdit = new QLineEdit();  nameEdit->setPlaceholderText("e.g. Brand, Color");
    auto *typeCombo = new QComboBox();
    typeCombo->addItem("Text",     "text");
    typeCombo->addItem("Number",   "number");
    typeCombo->addItem("Date",     "date");
    typeCombo->addItem("Dropdown", "dropdown");

    auto *optsEdit = new QLineEdit(); optsEdit->setPlaceholderText("Option1, Option2");
    optsEdit->setVisible(false);
    auto *optsLabel = new QLabel("Options:");
    optsLabel->setVisible(false);

    connect(typeCombo, &QComboBox::currentIndexChanged, this,
            [optsEdit, optsLabel, typeCombo](int) {
                bool dd = typeCombo->currentData().toString() == "dropdown";
                optsEdit->setVisible(dd); optsLabel->setVisible(dd);
            });

    auto *reqCheck = new QCheckBox("Mark as required");
    reqCheck->setStyleSheet("font-weight:400; font-size:13px; color:#172b4d;");

    form->addRow("Field Name:", nameEdit);
    form->addRow("Field Type:", typeCombo);
    form->addRow(optsLabel,    optsEdit);
    form->addRow("",           reqCheck);
    ml->addLayout(form);
    ml->addStretch();

    auto *btns = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    btns->button(QDialogButtonBox::Ok)->setText("Add Field");
    btns->button(QDialogButtonBox::Ok)->setStyleSheet(
        "QPushButton { background:#0052cc; color:white; border:none; }"
        "QPushButton:hover { background:#0065ff; }"
    );
    btns->button(QDialogButtonBox::Cancel)->setStyleSheet(
        "QPushButton { background:white; color:#172b4d; border:1px solid #dfe1e6; }"
        "QPushButton:hover { background:#f4f5f7; }"
    );
    connect(btns, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(btns, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
    ml->addWidget(btns);

    if (dlg.exec() != QDialog::Accepted) return;

    if (nameEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation", "Field name is required.");
        return;
    }

    CustomField f;
    f.fieldName  = nameEdit->text().trimmed();
    f.fieldType  = CustomField::stringToFieldType(typeCombo->currentData().toString());
    f.isRequired = reqCheck->isChecked();

    if (f.fieldType == CustomField::FieldType::Dropdown) {
        QStringList opts = optsEdit->text().split(",", Qt::SkipEmptyParts);
        for (QString &o : opts) o = o.trimmed();
        f.dropdownOptions = opts;
        if (f.dropdownOptions.isEmpty()) {
            QMessageBox::warning(this, "Validation", "Dropdown requires at least one option.");
            return;
        }
    }

    const auto existing = m_service->getAllCustomFields();
    f.displayOrder = existing.isEmpty() ? 0 : existing.last().displayOrder + 1;
    m_service->addCustomField(f);
}

void AddProductPage::refreshCustomFields()
{
    m_dynamicForm->buildForm(m_service->getAllCustomFields());
}

void AddProductPage::clearForm()
{
    m_nameEdit->clear();
    m_skuEdit->clear();
    m_priceSpin->setValue(0);
    m_quantitySpin->setValue(0);
    m_dynamicForm->clearForm();
    m_statusLabel->setVisible(false);
    refreshCustomFields();
}
