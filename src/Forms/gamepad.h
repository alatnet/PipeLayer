#ifndef GAMEPAD_H
#define GAMEPAD_H

#include <QWidget>
#include <QPushButton>
#include <QRadioButton>
#include <QComboBox>
#include <QCheckBox>
#include <QDoubleSpinBox>
#include <QGroupBox>

//#include "../Enums.h"

#include "../Events/EventBase.h"
#include "../Events/GamepadEvent.h"

namespace Ui {
class Gamepad;
}

class Gamepad : public QWidget
{
    Q_OBJECT

public:
    explicit Gamepad(QWidget *parent = nullptr);
    ~Gamepad();

public:
    void Load(EventBase* event);
    void Reset();

signals:
    //void notifyUpdate();
    void notifyUpdate(EventBase& event);

private slots:
    void on_buttonClick(bool toggle);
    void on_comboIndexChanged(int index);
    void on_checkboxClick(bool toggle);
    void on_spinValue(double value);
    void on_groupClick(bool toggle);

private:
    Ui::Gamepad *ui;

private:
    QPushButton** buttons;
    //QRadioButton** gyroRadios;

    QComboBox** comboBoxes; //size 8
    QCheckBox** checkBoxes; //size 7
    QDoubleSpinBox** doubleSpin; //size 3
    QGroupBox** groupBoxes; //size 5

    //GamepadEvent* editingEvent = nullptr;
    GamepadEvent editingEvent;

    bool DisableNotify = false;

private:
    void SetupArrays();
};

#endif // GAMEPAD_H
