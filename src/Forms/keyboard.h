#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <QWidget>
#include <QPushButton>
#include <QVector>

#include "../Enums.h"
#include "../Events/EventBase.h"

namespace Ui {
class Keyboard;
}

class Keyboard : public QWidget
{
    Q_OBJECT
public:
    explicit Keyboard(PipeLayer::eInputMode inputMode = PipeLayer::eInputMode::SINGLE, QWidget *parent = nullptr);
    ~Keyboard();

public:
    void Reset();

public:
    void setKey(PipeLayer::eKeyboard key, bool checked);
    bool isValid(PipeLayer::eKeyboard key);
    QVector<PipeLayer::eKeyboard> getKeys();

signals:
    //void keyToggled(PipeLayer::eKeyboard key, bool checked);
    void notifyUpdate(EventBase& event);

private slots:
    void on_buttonClicked(bool toggle);

private:
    Ui::Keyboard *ui;

private:
    PipeLayer::eInputMode inputMode;
    QPushButton** buttons;

private:
    void SetupButtonArray();
};

#endif // KEYBOARD_H
