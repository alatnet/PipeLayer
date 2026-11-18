#ifndef TOUCHPAD_H
#define TOUCHPAD_H

#include <QWidget>

#include "../Events/EventBase.h"
#include "../Events/TouchpadEvent.h"

namespace Ui {
class Touchpad;
}

class Touchpad : public QWidget
{
    Q_OBJECT

public:
    explicit Touchpad(QWidget *parent = nullptr);
    ~Touchpad();

public:
    void Load(EventBase* event);
    void Reset();

signals:
    void notifyUpdate(EventBase& event);

private slots:
    void on_cbxPad_clicked(bool checked);
    void on_comboPad_currentIndexChanged(int index);
    void on_grpMotion_clicked(bool checked);
    void on_cbxRegion_clicked(bool checked);
    void on_comboRegion_currentIndexChanged(int index);
    void on_cbxSpeedPPS_clicked(bool checked);
    void on_spinSpeedPPS_valueChanged(int arg1);

private:
    Ui::Touchpad *ui;

    TouchpadEvent editingEvent;

    bool DisableNotify = false;
};

#endif // TOUCHPAD_H
