#ifndef TOUCHSCREEN_H
#define TOUCHSCREEN_H

#include <QWidget>

#include "../Events/EventBase.h"
#include "../Events/TouchscreenEvent.h"

namespace Ui {
class Touchscreen;
}

class Touchscreen : public QWidget
{
    Q_OBJECT

public:
    explicit Touchscreen(QWidget *parent = nullptr);
    ~Touchscreen();

public:
    void Load(EventBase* event);
    void Reset();

signals:
    void notifyUpdate(EventBase& event);

private slots:
    void on_grpMotion_clicked(bool checked);
    void on_cbxRegion_clicked(bool checked);
    void on_comboRegion_currentIndexChanged(int index);
    void on_cbxSpeedPPS_clicked(bool checked);
    void on_spinSpeedPPS_valueChanged(int arg1);
    void on_cbxButton_clicked(bool checked);
    void on_comboTouch_currentIndexChanged(int index);

private:
    Ui::Touchscreen *ui;

    TouchscreenEvent editingEvent;

    bool DisableNotify = false;
};

#endif // TOUCHSCREEN_H
