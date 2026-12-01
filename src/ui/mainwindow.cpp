#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "../operations/All.h"
#include "DragableObject.h"
#include <QAbstractItemModel>
#include <QHash>
#include <exception>
#include <QListWidget>
#include <QLabel>
#include <QPalette>
#include <QMenu>
#include <QPlainTextEdit>
#include <QTextDocument>
#include <QToolButton>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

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

    ui->OperationsList->setDragDropMode(QAbstractItemView::InternalMove);
    ui->OperationsList->setDefaultDropAction(Qt::MoveAction);
    ui->OperationsList->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->OperationsList->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    ui->OperationsList->setSpacing(2);
    ui->OperationsList->setFrameShape(QFrame::NoFrame);

    // build category submenus
    QMenu *OperatorsButtonMenu = new QMenu(this);
    QHash<QString, QMenu*> categoryMenus;
    for (Operation* op : get_all_operations()) {
        const QString category = QString::fromStdString(op->get_category());
        QMenu*& categoryMenu = categoryMenus[category];
        if (!categoryMenu) {
            categoryMenu = OperatorsButtonMenu->addMenu(category);
        }
        QAction *action = categoryMenu->addAction(QString::fromStdString(op->get_name()));
        connect(action, &QAction::triggered, this, [this, op] { addOperation(op); });
    }

    connect(ui->OperatorsButton, &QToolButton::clicked, this, [this, OperatorsButtonMenu] {
        OperatorsButtonMenu->popup(ui->OperatorsButton->mapToGlobal(QPoint(ui->OperatorsButton->width(), 0)));
    });

    // wire input -> operations -> output text edit
    connect(ui->InputTextEdit, &QPlainTextEdit::textChanged, this, [this] {
        applyOperations();
    });

    connect(ui->OperationsList->model(), &QAbstractItemModel::rowsInserted, this, [this] { applyOperations(); });
    connect(ui->OperationsList->model(), &QAbstractItemModel::rowsRemoved, this, [this] { applyOperations(); });
    connect(ui->OperationsList->model(), &QAbstractItemModel::rowsMoved, this, [this] { applyOperations(); });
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

void MainWindow::addOperation(Operation *operation)
{
    DragableObject *card = new DragableObject(operation, ui->OperationsList);
    connect(card, &DragableObject::removeRequested, this, [this, card] { removeOperation(card); });
    connect(card, &DragableObject::valuesChanged, this, &MainWindow::applyOperations);

    auto *item = new QListWidgetItem();
    item->setSizeHint(card->sizeHint());

    ui->OperationsList->insertItem(ui->OperationsList->currentRow() + 1, item);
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
