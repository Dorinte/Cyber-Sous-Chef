#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "../operations/All.h"
#include "DragableObject.h"
#include <QAbstractItemModel>
#include <QDialog>
#include <QDragEnterEvent>
#include <QLineEdit>
#include <QMap>
#include <exception>
#include <QListWidget>
#include <QLabel>
#include <QPalette>
#include <QPlainTextEdit>
#include <QTextDocument>
#include <QToolButton>
#include <QVBoxLayout>

void OperationStack::dragEnterEvent(QDragEnterEvent *event)
{
    if (event->source() == this || event->source() == picker)
        QListWidget::dragEnterEvent(event);
    else
        event->ignore();
}

void OperationStack::dropEvent(QDropEvent *event)
{
    // let Qt handle moving cards already in the stack
    if (event->source() == this) {
        QListWidget::dropEvent(event);
        return;
    }

    if (event->source() != picker || !picker->currentItem())
        return;

    const auto index = picker->currentItem()->data(Qt::UserRole);
    if (!index.isValid())
        return;

    // drop above or below a card, or at the end if we dropped on empty space
    const QPoint pos = event->position().toPoint();
    int insertion = count();
    if (auto *target = itemAt(pos))
        insertion = row(target) + (pos.y() > visualItemRect(target).center().y());

    event->setDropAction(Qt::CopyAction);
    event->accept();
    emit operationDropped(get_all_operations().at(index.toInt()), insertion);
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    applyEditorTheme();

    ui->InputTextEdit->document()->setDocumentMargin(10);
    ui->OutputTextEdit->document()->setDocumentMargin(10);

    auto *operationsPlaceholder = new QLabel(QStringLiteral("No operations to process."), ui->OperationsList->viewport());
    operationsPlaceholder->setObjectName(QStringLiteral("OperationsPlaceholder"));
    operationsPlaceholder->setAlignment(Qt::AlignCenter);
    operationsPlaceholder->setAttribute(Qt::WA_TransparentForMouseEvents);
    operationsPlaceholder->setFont(ui->OperationsList->font());
    QPalette placeholderPalette = operationsPlaceholder->palette();
    placeholderPalette.setColor(QPalette::WindowText, QColor(140, 140, 140));
    operationsPlaceholder->setPalette(placeholderPalette);
    auto *placeholderLayout = new QVBoxLayout(ui->OperationsList->viewport());
    placeholderLayout->addStretch();
    placeholderLayout->addWidget(operationsPlaceholder, 0, Qt::AlignCenter);
    placeholderLayout->addStretch();

    auto updateOperationsPlaceholder = [this, operationsPlaceholder] {
        operationsPlaceholder->setVisible(ui->OperationsList->count() == 0);
    };
    connect(ui->OperationsList->model(), &QAbstractItemModel::rowsInserted, this, updateOperationsPlaceholder);
    connect(ui->OperationsList->model(), &QAbstractItemModel::rowsRemoved, this, updateOperationsPlaceholder);

    ui->OperationsList->setDragDropMode(QAbstractItemView::DragDrop);
    connect(ui->OperationsList, &OperationStack::operationDropped, this, &MainWindow::addOperation);
    ui->OperationsList->setDefaultDropAction(Qt::MoveAction);
    ui->OperationsList->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->OperationsList->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    ui->OperationsList->setSpacing(2);
    ui->OperationsList->setFrameShape(QFrame::NoFrame);

    auto *picker = new QDialog(this);
    picker->setWindowTitle(tr("Operations"));
    picker->resize(320, 440);
    auto *layout = new QVBoxLayout(picker);
    auto *search = new QLineEdit(picker);
    search->setPlaceholderText(tr("Search for operations..."));
    search->setClearButtonEnabled(true);
    auto *list = new QListWidget(picker);
    ui->OperationsList->picker = list;
    list->setDragDropMode(QAbstractItemView::DragOnly);
    list->setDefaultDropAction(Qt::CopyAction);
    list->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    list->setStyleSheet(QStringLiteral("QListWidget::item { padding: 5px 8px; }"));
    layout->addWidget(search);
    layout->addWidget(list);

    // keep the original operation index since grouping changes the order
    QMap<QString, QList<int>> categories;
    const auto &operations = get_all_operations();
    for (int i = 0; i < operations.size(); ++i)
        categories[QString::fromStdString(operations[i]->get_category())].append(i);

    auto headingFont = list->font();
    headingFont.setBold(true);
    for (auto it = categories.cbegin(); it != categories.cend(); ++it) {
        auto *heading = new QListWidgetItem(it.key(), list);
        heading->setFlags(Qt::ItemIsEnabled);
        heading->setFont(headingFont);
        heading->setBackground(list->palette().alternateBase());
        for (int index : it.value()) {
            auto *item = new QListWidgetItem(QString::fromStdString(operations[index]->get_name()), list);
            item->setData(Qt::UserRole, index);
        }
    }

    connect(search, &QLineEdit::textChanged, list, [list](const QString &text) {
        const QString query = text.trimmed();
        QListWidgetItem *heading = nullptr;
        for (int i = 0; i < list->count(); ++i) {
            auto *item = list->item(i);
            // hide the category until we find a matching operation under it
            if (!item->data(Qt::UserRole).isValid()) {
                heading = item;
                heading->setHidden(true);
                continue;
            }
            const bool matches = item->text().contains(query, Qt::CaseInsensitive);
            item->setHidden(!matches);
            if (matches)
                heading->setHidden(false);
        }
        list->scrollToTop();
    });
    connect(list, &QListWidget::itemActivated, this, [this](QListWidgetItem *item) {
        const auto index = item->data(Qt::UserRole);
        if (index.isValid())
            addOperation(get_all_operations().at(index.toInt()), ui->OperationsList->currentRow() + 1);
    });
    connect(ui->OperationsButton, &QToolButton::clicked, this, [this, picker, search] {
        if (!picker->isVisible())
            picker->move(ui->InputZone->mapToGlobal(QPoint(0, 0)));
        picker->show();
        picker->raise();
        picker->activateWindow();
        search->setFocus();
        search->selectAll();
    });

    // wire input -> operations -> output text edit
    connect(ui->InputTextEdit, &QPlainTextEdit::textChanged, this, [this] {
        applyOperations();
    });

    connect(ui->OperationsList->model(), &QAbstractItemModel::rowsInserted, this, [this] { applyOperations(); });
    connect(ui->OperationsList->model(), &QAbstractItemModel::rowsRemoved, this, [this] { applyOperations(); });
    connect(ui->OperationsList->model(), &QAbstractItemModel::rowsMoved, this, [this] { applyOperations(); });
}

void MainWindow::applyEditorTheme()
{
    const QPalette pal = palette();
    const QString sheet = QStringLiteral(
        "QPlainTextEdit { background-color: %1; color: %2; border: 1px solid %3; border-radius: 8px; }")
        .arg(pal.color(QPalette::Base).name(),
             pal.color(QPalette::Text).name(),
             pal.color(QPalette::Mid).name());

    for (QPlainTextEdit *edit : {ui->InputTextEdit, ui->OutputTextEdit}) {
        if (edit->styleSheet() != sheet)
            edit->setStyleSheet(sheet);
    }
}

void MainWindow::changeEvent(QEvent *event)
{
    QMainWindow::changeEvent(event);

    if (event->type() == QEvent::ApplicationPaletteChange || event->type() == QEvent::PaletteChange)
        applyEditorTheme();
}

void MainWindow::applyOperations()
{
    std::string output = ui->InputTextEdit->toPlainText().toStdString();

    try {
        for (int i = 0; i < ui->OperationsList->count(); ++i) {
            auto *card = qobject_cast<DragableObject *>(ui->OperationsList->itemWidget(ui->OperationsList->item(i)));
            if (!card)
                continue;

            output = card->operation()->transform(output, card->values());
        }
    } catch (const std::exception &error) {
        ui->OutputTextEdit->clear();
        ui->OutputTextEdit->appendHtml(
            QStringLiteral("<span style=\"color:red\">Error: %1</span>")
                .arg(QString::fromStdString(error.what()).toHtmlEscaped()));
        return;
    }

    ui->OutputTextEdit->setPlainText(QString::fromStdString(output));
}

void MainWindow::addOperation(Operation *operation, int row)
{
    DragableObject *card = new DragableObject(operation, ui->OperationsList);
    connect(card, &DragableObject::removeRequested, this, [this, card] { removeOperation(card); });
    connect(card, &DragableObject::valuesChanged, this, &MainWindow::applyOperations);

    auto *item = new QListWidgetItem();
    item->setSizeHint(card->sizeHint());

    ui->OperationsList->insertItem(row, item);
    ui->OperationsList->setItemWidget(item, card);
    ui->OperationsList->setCurrentItem(item);
    ui->OperationsList->scrollToItem(item);
    applyOperations();
}

void MainWindow::removeOperation(DragableObject *card)
{
    for (int i = 0; i < ui->OperationsList->count(); ++i) {
        QListWidgetItem *item = ui->OperationsList->item(i);
        if (ui->OperationsList->itemWidget(item) == card) {
            delete ui->OperationsList->takeItem(i);
            return;
        }
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}
