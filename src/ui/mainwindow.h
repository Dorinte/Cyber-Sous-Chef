#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class Operation;
class DragableObject;

class OperationStack : public QListWidget
{
    Q_OBJECT
public:
    using QListWidget::QListWidget;
    QListWidget *picker = nullptr;

signals:
    void operationDropped(Operation *operation, int row);

protected:
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dropEvent(QDropEvent *event) override;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    void changeEvent(QEvent *event) override;

private:
    void applyEditorTheme();
    void applyOperations();
    void addOperation(Operation *operation, int row);
    void removeOperation(DragableObject *card);

    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
