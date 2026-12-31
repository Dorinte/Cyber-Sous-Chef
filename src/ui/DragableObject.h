#ifndef DRAGABLEOBJECT_H
#define DRAGABLEOBJECT_H

#include <QWidget>
#include <vector>
#include "../operations/Operation.h"

class DragableObject : public QWidget {
    Q_OBJECT
public:
    explicit DragableObject(Operation *operation, QWidget *parent = nullptr);
    Operation* operation() const;
    const std::vector<OptionValue>& values() const;

signals:
    void removeRequested();
    void valuesChanged();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QWidget *createEditor(const Option &option, int index);

    Operation *op;
    std::vector<OptionValue> optionValues;
};

#endif // DRAGABLEOBJECT_H
