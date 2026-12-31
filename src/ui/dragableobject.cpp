#include "DragableObject.h"
#include <QCheckBox>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QSpinBox>
#include <QToolButton>
#include <QVBoxLayout>
DragableObject::DragableObject(Operation *operation, QWidget *parent) : QWidget(parent), op(operation)
{
    for (const Option &option : op->get_options())
        optionValues.push_back(option.default_value);

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(8, 6, 6, 8);
    root->setSpacing(10);

    auto *titleRow = new QHBoxLayout();
    auto *title = new QLabel(QString::fromStdString(op->get_name()), this);
    title->setObjectName(QStringLiteral("OperationTitle"));
    titleRow->addWidget(title);
    titleRow->addStretch();

    auto *removeButton = new QToolButton(this);
    removeButton->setText(QStringLiteral("\u00D7"));
    removeButton->setAutoRaise(true);
    removeButton->setFixedSize(20, 20);
    removeButton->setCursor(Qt::ArrowCursor);
    connect(removeButton, &QToolButton::clicked, this, &DragableObject::removeRequested);
    titleRow->addWidget(removeButton, 0, Qt::AlignTop);
    root->addLayout(titleRow);

    if (!op->get_options().empty()) {
        auto *separator = new QFrame(this);
        separator->setObjectName(QStringLiteral("OperationSeparator"));
        separator->setFixedHeight(1);
        root->addWidget(separator);
    }

    QHBoxLayout *optionRow = nullptr;
    int index = 0;
    for (const Option &option : op->get_options())
    {
        if (index % 3 == 0)
        {
            optionRow = new QHBoxLayout();
            optionRow->setSpacing(12);
            root->addLayout(optionRow);
        }
        const bool inlineOption = std::holds_alternative<bool>(option.default_value);
        optionRow->addWidget(createEditor(option, index), inlineOption ? 0 : 1);
        ++index;
    }
}
Operation *DragableObject::operation() const
{
    return op;
}
const std::vector<OptionValue> &DragableObject::values() const
{
    return optionValues;
}
QWidget *DragableObject::createEditor(const Option &option, int index)
{
    if (std::holds_alternative<bool>(option.default_value))
    {
        auto *checkBox = new QCheckBox(QString::fromStdString(option.name), this);
        checkBox->setChecked(std::get<bool>(option.default_value));
        connect(checkBox, &QCheckBox::toggled, this, [this, index](bool checked)
                {
            optionValues[index] = checked;
            emit valuesChanged(); });
        return checkBox;
    }
    if (std::holds_alternative<int>(option.default_value))
    {
        auto *container = new QWidget(this);
        auto *layout = new QHBoxLayout(container);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(6);
        layout->addWidget(new QLabel(QString::fromStdString(option.name), container));
        auto *spinBox = new QSpinBox(container);
        spinBox->setRange(-999999, 999999);
        spinBox->setValue(std::get<int>(option.default_value));
        connect(spinBox, &QSpinBox::valueChanged, this, [this, index](int value)
                {
            optionValues[index] = value;
            emit valuesChanged(); });
        layout->addWidget(spinBox);
        return container;
    }
    auto *container = new QWidget(this);
    auto *layout = new QHBoxLayout(container);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(6);
    layout->addWidget(new QLabel(QString::fromStdString(option.name), container));
    auto *lineEdit = new QLineEdit(container);
    lineEdit->setText(QString::fromStdString(std::get<std::string>(option.default_value)));
    connect(lineEdit, &QLineEdit::textChanged, this, [this, index](const QString &text)
            {
        optionValues[index] = text.toStdString();
        emit valuesChanged(); });
    layout->addWidget(lineEdit);
    return container;
}

//Just to make the boxes, can change the look whenever, possibly to a pixmap that says the operations name
void DragableObject::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QColor(64, 64, 64));
    p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5), 8, 8);
}
