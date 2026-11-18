#ifndef MOUSE_H
#define MOUSE_H

#include <QWidget>
#include <QPushButton>

#include "../Events/EventBase.h"
#include "../Events/MouseEvent.h"

namespace Ui {
class Mouse;
}

class Mouse : public QWidget
{
    Q_OBJECT

public:
    explicit Mouse(QWidget *parent = nullptr);
    ~Mouse();

public:
    void Load(EventBase* event);
    void Reset();

signals:
    void notifyUpdate(EventBase& event);

private slots:
    void on_buttonClick(bool toggle);

    //void on_grpButtons_clicked(bool checked);
    void on_grpMotion_clicked(bool checked);
    void on_cbxDirection_clicked(bool checked);
    void on_cbxSpeedPPS_clicked(bool checked);
    void on_comboDirection_currentIndexChanged(int index);
    void on_spinSpeedPPS_valueChanged(int arg1);

private:
    Ui::Mouse *ui;

    QPushButton** buttons;

    MouseEvent editingEvent;

    bool DisableNotify = false;

private:
    void SetupArrays();
};

#endif // MOUSE_H
