#ifndef KEYBOARDMISC_H
#define KEYBOARDMISC_H

#include <QWidget>
#include <QPushButton>
#include <QVector>

#include "../Enums.h"

namespace Ui {
class KeyboardMisc;
}

class KeyboardMisc : public QWidget
{
    Q_OBJECT

public:
    explicit KeyboardMisc(PipeLayer::eInputMode inputMode = PipeLayer::eInputMode::SINGLE, QWidget *parent = nullptr);
    ~KeyboardMisc();

public:
    void Reset();

public:
    void setKey(PipeLayer::eKeyboard key, bool checked);
    bool isValid(PipeLayer::eKeyboard key);
    QVector<PipeLayer::eKeyboard> getKeys();

signals:
    //void keyToggled(PipeLayer::eKeyboard key, bool checked);
    void notifyUpdate();

private slots:
    void on_buttonClicked(bool toggle);

private:
    Ui::KeyboardMisc *ui;

private:
    PipeLayer::eInputMode inputMode;
    QPushButton** buttons;

private:
    void SetupButtonArray();
};

#endif // KEYBOARDMISC_H
