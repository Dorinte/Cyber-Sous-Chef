#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class Operation;
class DragableObject;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    void applyOperations();
    void addOperation(Operation *operation);
    void removeOperation(DragableObject *card);

    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
