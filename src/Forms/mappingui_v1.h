#ifndef MAPPINGUI_V1_H
#define MAPPINGUI_V1_H

#include <QWidget>
#include "keyboard.h"
//#include "keyboardmisc.h"
#include "mouse.h"
#include "gamepad.h"
#include "touchpad.h"
#include "touchscreen.h"

//#include "../DeviceProfileV1.h"
#include "../Profiles/ProfileV1.h"

#include "../Events/Events.h"

namespace Ui {
class MappingUI_V1;
}

class MappingUI_V1 : public QWidget
{
    Q_OBJECT

public:
    explicit MappingUI_V1(QWidget *parent = nullptr);
    ~MappingUI_V1();

public:
    void reset();
    void load(ProfileV1 *profile);

private slots:
    void on_sourceUI_Update(EventBase& event);

    void on_keyboardTargetUI_Update(EventBase& event);
    void on_gamepadTargetUI_Update(EventBase& event);
    void on_mouseTargetUI_Update(EventBase& event);
    void on_touchpadTargetUI_Update(EventBase& event);
    void on_touchscreenTargetUI_Update(EventBase& event);

    void on_tbxMappingName_textChanged();
    void on_listMappings_clicked(const QModelIndex &index);
    //void on_listMappings_currentRowChanged(int currentRow);

    void on_cbxGamepadEvents_currentIndexChanged(int index);
    void on_cbxMouseEvents_currentIndexChanged(int index);
    void on_cbxTouchpadEvents_currentIndexChanged(int index);
    void on_cbxTouchscreenEvents_currentIndexChanged(int index);

    void on_cbxSourceUseDBus_clicked(bool toggled);
    void on_tbxSourceDBus_textChanged();

    void on_btnAddMapping_clicked();
    void on_btnAddMouseEvent_clicked();
    void on_btnAddTouchpadEvent_clicked();
    void on_btnAddTouchscreenEvent_clicked();
    void on_btnTargetAddDBus_clicked();
    void on_btnAddGamepadEvent_clicked();

    void on_btnRemoveMapping_clicked();
    void on_btnRemoveMouseEvent_clicked();
    void on_btnRemoveTouchpadEvent_clicked();
    void on_btnRemoveTouchscreenEvent_clicked();
    void on_btnTargetRemoveDBus_clicked();
    void on_btnRemoveGamepadEvent_clicked();

private:
    Ui::MappingUI_V1 *ui;
    Keyboard *kbSource, *kbTarget;
    Mouse *mouseSource, *mouseTarget;
    Gamepad *gamepadSource, *gamepadTarget;
    Touchpad *touchpadSource, *touchpadTarget;
    Touchscreen *touchscreenSource, *touchscreenTarget;

    ProfileV1 *profile;

    // GamepadEvent* gamepadSourceEvent;
    // MouseEvent* mouseSourceEvent;
    // TouchpadEvent* touchpadSourceEvent;
    // TouchscreenEvent* touchscreenSourceEvent;
};

#endif // MAPPINGUI_V1_H
