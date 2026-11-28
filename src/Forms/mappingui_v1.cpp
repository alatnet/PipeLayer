#include "mappingui_v1.h"
#include "ui_mappingui_v1.h"

#include "../Mappings/MappingV1.h"

MappingUI_V1::MappingUI_V1(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MappingUI_V1)

    , kbSource(new Keyboard(PipeLayer::eInputMode::SINGLE))
    , kbTarget(new Keyboard(PipeLayer::eInputMode::MULTI))

    , mouseSource(new Mouse)
    , mouseTarget(new Mouse)

    , gamepadSource(new Gamepad)
    , gamepadTarget(new Gamepad)

    , touchpadSource(new Touchpad)
    , touchpadTarget(new Touchpad)

    , touchscreenSource(new Touchscreen)
    , touchscreenTarget(new Touchscreen)

    , profile(nullptr)

    // , gamepadSourceEvent(new GamepadEvent)
    // , mouseSourceEvent(new MouseEvent)
    // , touchpadSourceEvent(new TouchpadEvent)
    // , touchscreenSourceEvent(new TouchscreenEvent)
{
    ui->setupUi(this);

    ui->tabSourceKeyboard->layout()->addWidget(this->kbSource);
    ui->tabTargetKeyboard->layout()->addWidget(this->kbTarget);

    ui->tabSourceMouse->layout()->addWidget(this->mouseSource);
    ui->areaTargetMouse->layout()->addWidget(this->mouseTarget);

    ui->tabSourceGamepad->layout()->addWidget(this->gamepadSource);
    ui->areaTargetGamepad->layout()->addWidget(this->gamepadTarget);

    ui->tabSourceTouchpad->layout()->addWidget(this->touchpadSource);
    ui->areaTargetTouchpad->layout()->addWidget(this->touchpadTarget);

    ui->tabSourceTouchscreen->layout()->addWidget(this->touchscreenSource);
    ui->areaTargetTouchscreen->layout()->addWidget(this->touchscreenTarget);

    // this->kbSource->setProperty("source", 0);
    // this->mouseSource->setProperty("source", 1);
    // this->gamepadSource->setProperty("source", 2);
    // this->touchpadSource->setProperty("source", 3);
    // this->touchscreenSource->setProperty("source", 4);

    // this->mouseSource->Load(this->mouseSourceEvent);
    // this->gamepadSource->Load(this->gamepadSourceEvent);
    // this->touchpadSource->Load(this->touchpadSourceEvent);
    // this->touchscreenSource->Load(this->touchscreenSourceEvent);

    this->kbSource->show();
    this->kbTarget->show();

    this->mouseSource->show();
    this->mouseTarget->show();

    this->gamepadSource->show();
    this->gamepadTarget->show();

    this->touchpadSource->show();
    this->touchpadTarget->show();

    this->touchscreenSource->show();
    this->touchscreenTarget->show();

    connect(this->kbSource, &Keyboard::notifyUpdate, this, &MappingUI_V1::on_sourceUI_Update);
    connect(this->gamepadSource, &Gamepad::notifyUpdate, this, &MappingUI_V1::on_sourceUI_Update);
    connect(this->mouseSource, &Mouse::notifyUpdate, this, &MappingUI_V1::on_sourceUI_Update);
    connect(this->touchpadSource, &Touchpad::notifyUpdate, this, &MappingUI_V1::on_sourceUI_Update);
    connect(this->touchscreenSource, &Touchscreen::notifyUpdate, this, &MappingUI_V1::on_sourceUI_Update);

    connect(this->kbTarget, &Keyboard::notifyUpdate, this, &MappingUI_V1::on_keyboardTargetUI_Update);
    connect(this->gamepadTarget, &Gamepad::notifyUpdate, this, &MappingUI_V1::on_gamepadTargetUI_Update);
    connect(this->mouseTarget, &Mouse::notifyUpdate, this, &MappingUI_V1::on_mouseTargetUI_Update);
    connect(this->touchpadTarget, &Touchpad::notifyUpdate, this, &MappingUI_V1::on_touchpadTargetUI_Update);
    connect(this->touchscreenTarget, &Touchscreen::notifyUpdate, this, &MappingUI_V1::on_touchscreenTargetUI_Update);
}

MappingUI_V1::~MappingUI_V1(){
    disconnect(this->kbSource, &Keyboard::notifyUpdate, this, &MappingUI_V1::on_sourceUI_Update);
    disconnect(this->gamepadSource, &Gamepad::notifyUpdate, this, &MappingUI_V1::on_sourceUI_Update);
    disconnect(this->mouseSource, &Mouse::notifyUpdate, this, &MappingUI_V1::on_sourceUI_Update);
    disconnect(this->touchpadSource, &Touchpad::notifyUpdate, this, &MappingUI_V1::on_sourceUI_Update);
    disconnect(this->touchscreenSource, &Touchscreen::notifyUpdate, this, &MappingUI_V1::on_sourceUI_Update);

    disconnect(this->kbTarget, &Keyboard::notifyUpdate, this, &MappingUI_V1::on_keyboardTargetUI_Update);
    disconnect(this->gamepadTarget, &Gamepad::notifyUpdate, this, &MappingUI_V1::on_gamepadTargetUI_Update);
    disconnect(this->mouseTarget, &Mouse::notifyUpdate, this, &MappingUI_V1::on_mouseTargetUI_Update);
    disconnect(this->touchpadTarget, &Touchpad::notifyUpdate, this, &MappingUI_V1::on_touchpadTargetUI_Update);
    disconnect(this->touchscreenTarget, &Touchscreen::notifyUpdate, this, &MappingUI_V1::on_touchscreenTargetUI_Update);

    delete ui;

    delete kbSource;
    delete kbTarget;

    delete mouseSource;
    delete mouseTarget;

    delete gamepadSource;
    delete gamepadTarget;

    delete touchpadSource;
    delete touchpadTarget;

    delete touchscreenSource;
    delete touchscreenTarget;

    // delete gamepadSourceEvent;
    // delete mouseSourceEvent;
    // delete touchpadSourceEvent;
    // delete touchscreenSourceEvent;
}

void MappingUI_V1::reset(){
    this->kbSource->Reset();
    this->kbTarget->Reset();

    this->mouseSource->Reset();
    this->mouseTarget->Reset();

    this->gamepadSource->Reset();
    this->gamepadTarget->Reset();

    this->touchpadSource->Reset();
    this->touchpadTarget->Reset();

    this->touchscreenSource->Reset();
    this->touchscreenTarget->Reset();

    this->ui->listMappings->clear();
    this->ui->tbxMappingName->clear();

    // this->gamepadSourceEvent->reset();
    // this->mouseSourceEvent->reset();
    // this->touchpadSourceEvent->reset();
    // this->touchscreenSourceEvent->reset();

    // this->mouseSource->Load(this->mouseSourceEvent);
    // this->gamepadSource->Load(this->gamepadSourceEvent);
    // this->touchpadSource->Load(this->touchpadSourceEvent);
    // this->touchscreenSource->Load(this->touchscreenSourceEvent);

    ui->tbSourceTarget->setItemText(0, "Source");
}

void MappingUI_V1::load(ProfileV1 *profile){
    this->profile = profile;

    for (MappingBase* mb : profile->mappings){
        MappingV1* m = static_cast<MappingV1*>(mb);
        ui->listMappings->addItem(m->name);
    }
}

//=======================================
//SLOTS Manual
//=======================================
void MappingUI_V1::on_sourceUI_Update(EventBase& event){
    if (this->profile == nullptr) return;

    int currentMapping = ui->listMappings->currentIndex().row();
    if (!(currentMapping >= 0 && currentMapping < this->profile->mappings.size())) return;
    MappingV1* mapping = static_cast<MappingV1*>(this->profile->mappings[currentMapping]);


    #define CopyEvent(type) \
        type##Event* e = new type##Event(); \
        e->copy(event); \
        mapping->source = e; \
        ui->tbSourceTarget->setItemText(0, "Source: "#type);

    if (!event.isEmpty()){
        if (mapping->source != nullptr){
            if (mapping->source->getEventType() != event.getEventType()){
                //delete old source
                delete mapping->source;
                mapping->source = nullptr;

                //create new source
                switch(event.getEventType()){
                case EventBase::eEventType::eKeyboard:
                {
                    CopyEvent(Keyboard);
                    this->mouseSource->Reset();
                    this->gamepadSource->Reset();
                    this->touchpadSource->Reset();
                    this->touchscreenSource->Reset();
                    ui->cbxSourceUseDBus->setChecked(false);
                    ui->tbxSourceDBus->setText("");
                }
                break;
                case EventBase::eEventType::eMouse:
                {
                    CopyEvent(Mouse);
                    this->kbSource->Reset();
                    this->gamepadSource->Reset();
                    this->touchpadSource->Reset();
                    this->touchscreenSource->Reset();
                    ui->cbxSourceUseDBus->setChecked(false);
                    ui->tbxSourceDBus->setText("");
                }
                break;
                case EventBase::eEventType::eTouchpad:
                {
                    CopyEvent(Touchpad);
                    this->kbSource->Reset();
                    this->mouseSource->Reset();
                    this->gamepadSource->Reset();
                    this->touchscreenSource->Reset();
                    ui->cbxSourceUseDBus->setChecked(false);
                    ui->tbxSourceDBus->setText("");
                }
                break;
                case EventBase::eEventType::eTouchscreen:
                {
                    CopyEvent(Touchscreen);
                    this->kbSource->Reset();
                    this->mouseSource->Reset();
                    this->gamepadSource->Reset();
                    this->touchpadSource->Reset();
                    ui->cbxSourceUseDBus->setChecked(false);
                    ui->tbxSourceDBus->setText("");
                }
                break;
                /*case EventBase::eEventType::eDBus:
                {
                    CopyEvent(KeyboardEvent);
                }
                break;*/
                case EventBase::eEventType::eGamepad:
                {
                    CopyEvent(Gamepad);
                    this->kbSource->Reset();
                    this->mouseSource->Reset();
                    this->touchpadSource->Reset();
                    this->touchscreenSource->Reset();
                    ui->cbxSourceUseDBus->setChecked(false);
                    ui->tbxSourceDBus->setText("");
                }
                break;
                default:
                {
                    ui->tbSourceTarget->setItemText(0, "Source 2");
                }
                break;
                }
            } else { // if events match
                mapping->source->copy(event); //copy
            }
        } else {
            //create new source
            switch(event.getEventType()){
            case EventBase::eEventType::eKeyboard:
            {
                CopyEvent(Keyboard);
                this->mouseSource->Reset();
                this->gamepadSource->Reset();
                this->touchpadSource->Reset();
                this->touchscreenSource->Reset();
                ui->cbxSourceUseDBus->setChecked(false);
                ui->tbxSourceDBus->setText("");
            }
            break;
            case EventBase::eEventType::eMouse:
            {
                CopyEvent(Mouse);
                this->kbSource->Reset();
                this->gamepadSource->Reset();
                this->touchpadSource->Reset();
                this->touchscreenSource->Reset();
                ui->cbxSourceUseDBus->setChecked(false);
                ui->tbxSourceDBus->setText("");
            }
            break;
            case EventBase::eEventType::eTouchpad:
            {
                CopyEvent(Touchpad);
                this->kbSource->Reset();
                this->mouseSource->Reset();
                this->gamepadSource->Reset();
                this->touchscreenSource->Reset();
                ui->cbxSourceUseDBus->setChecked(false);
                ui->tbxSourceDBus->setText("");
            }
            break;
            case EventBase::eEventType::eTouchscreen:
            {
                CopyEvent(Touchscreen);
                this->kbSource->Reset();
                this->mouseSource->Reset();
                this->gamepadSource->Reset();
                this->touchpadSource->Reset();
                ui->cbxSourceUseDBus->setChecked(false);
                ui->tbxSourceDBus->setText("");
            }
            break;
            /*case EventBase::eEventType::eDBus:
                {
                    CopyEvent(KeyboardEvent);
                }
                break;*/
            case EventBase::eEventType::eGamepad:
            {
                CopyEvent(Gamepad);
                this->kbSource->Reset();
                this->mouseSource->Reset();
                this->touchpadSource->Reset();
                this->touchscreenSource->Reset();
                ui->cbxSourceUseDBus->setChecked(false);
                ui->tbxSourceDBus->setText("");
            }
            break;
            default:
            {
                ui->tbSourceTarget->setItemText(0, "Source 2");
            }
            break;
            }
        }
    } else { //if event is empty
        if (mapping->source != nullptr){ //if source is not empty
            delete mapping->source; //delete source
            mapping->source = nullptr;
        }
        ui->tbSourceTarget->setItemText(0, "Source");
    }

    #undef CopyEvent
}

void MappingUI_V1::on_keyboardTargetUI_Update(EventBase& event){
    if (this->profile == nullptr) return;
    int currentMapping = ui->listMappings->currentIndex().row();
    if (!(currentMapping >= 0 && currentMapping < this->profile->mappings.size())) return;
    MappingV1* mapping = static_cast<MappingV1*>(this->profile->mappings[currentMapping]);

    QVector<PipeLayer::eKeyboard> keys = this->kbTarget->getKeys();

    if (!mapping->targetsMap.contains(EventBase::eEventType::eKeyboard)){
        mapping->targetsMap.insert(EventBase::eEventType::eKeyboard, QVector<EventBase*>());
    }

    if (keys.isEmpty()){
        mapping->targetsMap.remove(EventBase::eEventType::eKeyboard);
    } else {
        if (!mapping->targetsMap[EventBase::eEventType::eKeyboard].isEmpty()){
            for (EventBase* event : mapping->targetsMap[EventBase::eEventType::eKeyboard]) {
                delete event;
            }

            mapping->targetsMap[EventBase::eEventType::eKeyboard].clear();
        }

        for (PipeLayer::eKeyboard key : keys){
            KeyboardEvent* newEvent = new KeyboardEvent();
            newEvent->key = key;
            mapping->targetsMap[EventBase::eEventType::eKeyboard].push_back(newEvent);
        }
    }
}


#define UpdateEventTargetTextUI(target, eventtype) \
    if (this->profile == nullptr) return; \
    int currentMapping = ui->listMappings->currentIndex().row(); \
    if (!(currentMapping >= 0 && currentMapping < this->profile->mappings.size())) return; \
    MappingV1* mapping = static_cast<MappingV1*>(this->profile->mappings[currentMapping]); \
    int currIndex = ui->target->currentIndex(); \
    if (!mapping->targetsMap.contains(eventtype)) return; \
    if (!(currIndex >= 0 && currIndex < mapping->targetsMap[eventtype].size())) return; \
    mapping->targetsMap[eventtype][currIndex]->copy(event); \
    if (mapping->targetsMap[eventtype][currIndex]->toString().isEmpty()) ui->target->setItemText(currIndex, "BLANK"); \
    else ui->target->setItemText(currIndex, mapping->targetsMap[eventtype][currIndex]->toString());

void MappingUI_V1::on_gamepadTargetUI_Update(EventBase& event){
    /*{
        if (this->profile == nullptr) return;

        //get the current mapping index
        int currentMapping = ui->listMappings->currentIndex().row();
        if (!(currentMapping >= 0 && currentMapping < this->profile->mappings.size())) return;

        //get a pointer to the mapping
        MappingV1* mapping = static_cast<MappingV1*>(this->profile->mappings[currentMapping]);

        //get the current index of the target mapping
        int currIndex = ui->cbxGamepadEvents->currentIndex();

        //if the target mapping doesnt contain any gamepad events, return.
        if (!mapping->targetsMap.contains(EventBase::eEventType::eGamepad)) return;

        //make sure that the index is within the target mapping of gamepad events
        if (!(currIndex >= 0 && currIndex < mapping->targetsMap[EventBase::eEventType::eGamepad].size())) return;

        //copy the mapping from the ui into the target mapping
        mapping->targetsMap[EventBase::eEventType::eGamepad][currIndex]->copy(event);

        //update the ui text for that mapping
        if (mapping->targetsMap[EventBase::eEventType::eGamepad][currIndex]->toString().isEmpty()) ui->cbxGamepadEvents->setItemText(currIndex, "BLANK");
        else ui->cbxGamepadEvents->setItemText(currIndex, mapping->targetsMap[EventBase::eEventType::eGamepad][currIndex]->toString());
    }*/

    UpdateEventTargetTextUI(cbxGamepadEvents, EventBase::eEventType::eGamepad);
}

void MappingUI_V1::on_mouseTargetUI_Update(EventBase& event){
    UpdateEventTargetTextUI(cbxMouseEvents, EventBase::eEventType::eMouse);
}

void MappingUI_V1::on_touchpadTargetUI_Update(EventBase& event){
    UpdateEventTargetTextUI(cbxTouchpadEvents, EventBase::eEventType::eTouchpad);
}

void MappingUI_V1::on_touchscreenTargetUI_Update(EventBase& event){
    UpdateEventTargetTextUI(cbxTouchscreenEvents, EventBase::eEventType::eTouchscreen);
}

#undef UpdateEventTargetTextUI
//=======================================

//=======================================
//SLOTS Auto
//=======================================
void MappingUI_V1::on_cbxSourceUseDBus_clicked(bool toggle) {
    if (this->profile == nullptr) return;

    int currentMapping = ui->listMappings->currentIndex().row();
    if (!(currentMapping >= 0 && currentMapping < this->profile->mappings.size())) return;
    MappingV1* mapping = static_cast<MappingV1*>(this->profile->mappings[currentMapping]);

    if (mapping->source != nullptr){
        delete mapping->source;
        mapping->source = nullptr;
    }

    if (toggle){
        this->kbSource->Reset();
        this->mouseSource->Reset();
        this->gamepadSource->Reset();
        this->touchpadSource->Reset();
        this->touchscreenSource->Reset();

        mapping->source = new DBusEvent();
        ui->tbSourceTarget->setItemText(0, "Source: DBus");
    } else {
        ui->tbxSourceDBus->setText("");
        ui->tbSourceTarget->setItemText(0, "Source");
    }
}

void MappingUI_V1::on_tbxSourceDBus_textChanged(){
    if (this->profile == nullptr) return;
    if (ui->tbxSourceDBus->text().isEmpty()) return;

    int currentMapping = ui->listMappings->currentIndex().row();
    if (!(currentMapping >= 0 && currentMapping < this->profile->mappings.size())) return;
    MappingV1* mapping = static_cast<MappingV1*>(this->profile->mappings[currentMapping]);

    if (mapping->source->getEventType() == EventBase::eEventType::eDBus){
        DBusEvent* event = static_cast<DBusEvent*>(mapping->source);
        event->dbus = ui->tbxSourceDBus->text();
    }
}

void MappingUI_V1::on_tbxMappingName_textChanged() {
    if (this->profile == nullptr) return;

    uint index = ui->listMappings->currentRow();

    if (index < 0 || index > this->profile->mappings.count()) return;

    QString name = ui->tbxMappingName->text();

    static_cast<MappingV1*>(
        this->profile->mappings[index]
    )->name = name;
    ui->listMappings->item(index)->setText(name);
}

void MappingUI_V1::on_listMappings_clicked(const QModelIndex &index){
    if (this->profile == nullptr) return;

    int currentRow = index.row();
    if (currentRow < 0 || currentRow > this->profile->mappings.count()) return;

    MappingV1* mapping = static_cast<MappingV1*>(this->profile->mappings[currentRow]);
    ui->tbxMappingName->setText(mapping->name);


    //------------------------------------------
    //load source event
    //------------------------------------------
    //clear sources ui
    this->kbSource->Reset();
    this->mouseSource->Reset();
    this->touchpadSource->Reset();
    this->touchscreenSource->Reset();
    this->gamepadSource->Reset();
    this->ui->cbxSourceUseDBus->setChecked(false);
    this->ui->tbxSourceDBus->setText("");

    ui->tbSourceTarget->setItemText(0, "Source");
    if (mapping->source != nullptr){
        switch(mapping->source->getEventType()){
        case EventBase::eEventType::eKeyboard:
            {
                //cast the event into a keyboard event
                KeyboardEvent *event = static_cast<KeyboardEvent*>(mapping->source);

                if (this->kbSource->isValid(event->key))
                    this->kbSource->setKey(event->key, true);

                ui->tbSourceTarget->setItemText(0, "Source: Keyboard");
            }
            break;
        case EventBase::eEventType::eMouse:
            this->mouseSource->Load(mapping->source);
            ui->tbSourceTarget->setItemText(0, "Source: Mouse");
            break;
        case EventBase::eEventType::eTouchpad:
            this->touchpadSource->Load(mapping->source);
            ui->tbSourceTarget->setItemText(0, "Source: Touchpad");
            break;
        case EventBase::eEventType::eTouchscreen:
            this->touchscreenSource->Load(mapping->source);
            ui->tbSourceTarget->setItemText(0, "Source: Touchscreen");
            break;
        case EventBase::eEventType::eDBus:
            {
                DBusEvent *event = static_cast<DBusEvent*>(mapping->source);
                this->ui->cbxSourceUseDBus->setChecked(true);
                this->ui->tbxSourceDBus->setText(event->dbus);

                ui->tbSourceTarget->setItemText(0, "Source: DBus");
            }
            break;
        case EventBase::eEventType::eGamepad:
            this->gamepadSource->Load(mapping->source);
            ui->tbSourceTarget->setItemText(0, "Source: Gamepad");
            break;
        }
    }
    //------------------------------------------

    //------------------------------------------
    //load targets
    //------------------------------------------
    //clear targets
    this->kbTarget->Reset();
    this->mouseTarget->Reset();
    this->touchpadTarget->Reset();
    this->touchscreenTarget->Reset();
    this->gamepadTarget->Reset();
    ui->listTargetDBus->clear();
    ui->tbxTargetDBus->clear();
    ui->cbxMouseEvents->clear();
    ui->cbxTouchpadEvents->clear();
    ui->cbxTouchscreenEvents->clear();
    ui->cbxGamepadEvents->clear();

    //load target list into combo boxes
    for (QVector<EventBase*> targetVector : mapping->targetsMap.values()){
        for (EventBase* target : targetVector){
            switch(target->getEventType()){
            case EventBase::eEventType::eKeyboard:
                {
                    KeyboardEvent *event = static_cast<KeyboardEvent*>(target);

                    if (this->kbTarget->isValid(event->key))
                        this->kbTarget->setKey(event->key, true);
                }
                break;
            case EventBase::eEventType::eMouse:
                {
                    MouseEvent *event = static_cast<MouseEvent*>(target);
                    ui->cbxMouseEvents->addItem(event->toString());
                }
                break;
            case EventBase::eEventType::eTouchpad:
                {
                    TouchpadEvent *event = static_cast<TouchpadEvent*>(target);
                    ui->cbxTouchpadEvents->addItem(event->toString());
                }
                break;
            case EventBase::eEventType::eTouchscreen:
                {
                    TouchscreenEvent *event = static_cast<TouchscreenEvent*>(target);
                    ui->cbxTouchscreenEvents->addItem(event->toString());
                }
                break;
            case EventBase::eEventType::eDBus:
                {
                    DBusEvent *event = static_cast<DBusEvent*>(target);
                    ui->listTargetDBus->addItem(event->toString());
                }
                break;
            case EventBase::eEventType::eGamepad:
                {
                    GamepadEvent *event = static_cast<GamepadEvent*>(target);
                    ui->cbxGamepadEvents->addItem(event->toString());
                }
                break;
            }

        }
    }

    //load the first mapping into each ui, if there is one.
    #define LoadUI(ui, event) \
        if (mapping->targetsMap.contains(event)) this->ui->Load(mapping->targetsMap[event][0]);

    LoadUI(gamepadTarget, EventBase::eEventType::eGamepad);
    LoadUI(mouseTarget, EventBase::eEventType::eMouse);
    LoadUI(touchpadTarget, EventBase::eEventType::eTouchpad);
    LoadUI(touchscreenTarget, EventBase::eEventType::eTouchscreen);

    #undef LoadUI
    //------------------------------------------
}

#define UpdateEventIndexUI(target, event) \
    int currentMapping = ui->listMappings->currentIndex().row(); \
    if (!(currentMapping >= 0 && currentMapping < this->profile->mappings.size())) return; \
    MappingV1* mapping = static_cast<MappingV1*>(this->profile->mappings[currentMapping]); \
    if (!mapping->targetsMap.contains(event)) return; \
    if (!(index >= 0 && index < mapping->targetsMap[event].size())) return; \
    this->target->Reset(); \
    this->target->Load(mapping->targetsMap[event][index]);

void MappingUI_V1::on_cbxGamepadEvents_currentIndexChanged(int index) {
    UpdateEventIndexUI(gamepadTarget, EventBase::eEventType::eGamepad);
}

void MappingUI_V1::on_cbxMouseEvents_currentIndexChanged(int index){
    UpdateEventIndexUI(mouseTarget, EventBase::eEventType::eMouse);
}

void MappingUI_V1::on_cbxTouchpadEvents_currentIndexChanged(int index){
    UpdateEventIndexUI(touchpadTarget, EventBase::eEventType::eTouchpad);
}

void MappingUI_V1::on_cbxTouchscreenEvents_currentIndexChanged(int index){
    UpdateEventIndexUI(touchscreenTarget, EventBase::eEventType::eTouchscreen);
}

#undef UpdateEventIndexUI

//=======================================

//=======================================
//Add Buttons
//=======================================
void MappingUI_V1::on_btnAddMapping_clicked(){
    if (this->profile == nullptr) return;
    MappingV1 *mapping = new MappingV1();
    mapping->name = "New Mapping";
    this->profile->mappings.push_back(mapping);
    ui->listMappings->addItem("New Mapping");
    ui->listMappings->setCurrentRow(this->profile->mappings.size()-1);
    ui->tbxMappingName->setText("New Mapping");

    QModelIndex index = ui->listMappings->currentIndex();
    this->on_listMappings_clicked(index);
}

#define AddTargetMapping(target, event) \
    if (this->profile == nullptr) return; \
    int currentMapping = ui->listMappings->currentIndex().row(); \
    if (!(currentMapping >= 0 && currentMapping < this->profile->mappings.size())) return; \
    MappingV1* mapping = static_cast<MappingV1*>(this->profile->mappings[currentMapping]); \
    if (!mapping->targetsMap.contains(EventBase::eEventType::e##event)) \
        mapping->targetsMap.insert(EventBase::eEventType::e##event, QVector<EventBase*>()); \
    mapping->targetsMap[EventBase::eEventType::e##event].push_back(new event##Event()); \
    ui->target->addItem("BLANK"); \
    ui->target->setCurrentIndex(mapping->targetsMap[EventBase::eEventType::e##event].size()-1);

void MappingUI_V1::on_btnAddMouseEvent_clicked(){
    /*if (this->profile == nullptr) return;
    int currentMapping = ui->listMappings->currentIndex().row();
    if (!(currentMapping >= 0 && currentMapping < this->profile->mappings.size())) return;
    MappingV1* mapping = static_cast<MappingV1*>(this->profile->mappings[currentMapping]);

    if (!mapping->targetsMap.contains(EventBase::eEventType::eMouse)) //create vector
        mapping->targetsMap.insert(EventBase::eEventType::eMouse, QVector<EventBase*>());

    mapping->targetsMap[EventBase::eEventType::eMouse].push_back(new MouseEvent());
    ui->cbxMouseEvents->addItem("BLANK");
    ui->cbxMouseEvents->setCurrentIndex(mapping->targetsMap[EventBase::eEventType::eMouse].size()-1);*/

    AddTargetMapping(cbxMouseEvents, Mouse);
}

void MappingUI_V1::on_btnAddTouchpadEvent_clicked(){
    AddTargetMapping(cbxTouchpadEvents, Touchpad);
}

void MappingUI_V1::on_btnAddTouchscreenEvent_clicked(){
    AddTargetMapping(cbxTouchscreenEvents, Touchscreen);
}

void MappingUI_V1::on_btnAddGamepadEvent_clicked(){
    AddTargetMapping(cbxGamepadEvents, Gamepad);
}

#undef AddTargetMapping

void MappingUI_V1::on_btnTargetAddDBus_clicked(){
    if (this->profile == nullptr) return;

    int currentMapping = ui->listMappings->currentIndex().row();
    if (!(currentMapping >= 0 && currentMapping < this->profile->mappings.size())) return;
    MappingV1* mapping = static_cast<MappingV1*>(this->profile->mappings[currentMapping]);

    if (!mapping->targetsMap.contains(EventBase::eEventType::eDBus))
        mapping->targetsMap.insert(EventBase::eEventType::eDBus, QVector<EventBase*>());

    QString dbus = ui->tbxTargetDBus->text();

    DBusEvent* event = new DBusEvent();
    event->dbus = dbus;
    mapping->targetsMap[EventBase::eEventType::eDBus].push_back(event);

    ui->tbxTargetDBus->setText("");
    ui->listTargetDBus->addItem(dbus);
}
//=======================================

//=======================================
//Remove Buttons
//=======================================
void MappingUI_V1::on_btnRemoveMapping_clicked(){
    if (this->profile == nullptr) return;
    if (this->profile->mappings.isEmpty()) return;

    ui->tbxMappingName->setText("");

    int index = ui->listMappings->currentRow();

    delete ui->listMappings->takeItem(index);
    MappingBase* mapping = this->profile->mappings[index];
    this->profile->mappings.remove(index);
    delete mapping;

    if (!this->profile->mappings.isEmpty()) ui->listMappings->setCurrentRow(index-1);

    //reset source ui
    this->kbSource->Reset();
    this->mouseSource->Reset();
    this->gamepadSource->Reset();
    this->touchpadSource->Reset();
    this->touchscreenSource->Reset();
    ui->tbxSourceDBus->setText("");
    ui->tbSourceTarget->setItemText(0, "Source");

    //reset target ui
    this->kbTarget->Reset();
    this->mouseTarget->Reset();
    this->gamepadTarget->Reset();
    this->touchpadTarget->Reset();
    this->touchscreenTarget->Reset();

    //reset combo boxes
    ui->cbxMouseEvents->clear();
    ui->cbxTouchpadEvents->clear();
    ui->cbxTouchscreenEvents->clear();
    ui->cbxGamepadEvents->clear();

    //reset dbus list
    ui->tbxTargetDBus->clear();
    ui->listTargetDBus->clear();
}

#define RemoveTargetMapping(combo, target, eventType) \
if (this->profile == nullptr) return; \
int currentMapping = ui->listMappings->currentIndex().row(); \
if (!(currentMapping >= 0 && currentMapping < this->profile->mappings.size())) return; \
MappingV1* mapping = static_cast<MappingV1*>(this->profile->mappings[currentMapping]); \
int index = ui->combo->currentIndex(); \
if (mapping->targetsMap.contains(EventBase::eEventType::e##eventType)){ \
    if (index >= 0 && index < mapping->targetsMap[EventBase::eEventType::e##eventType].size()){ \
        EventBase* event = mapping->targetsMap[EventBase::eEventType::e##eventType][index]; \
        mapping->targetsMap[EventBase::eEventType::e##eventType].remove(index); \
        delete event; \
        ui->combo->removeItem(index); \
        if (mapping->targetsMap[EventBase::eEventType::e##eventType].isEmpty()) \
            mapping->targetsMap.remove(EventBase::eEventType::e##eventType); \
    } \
} \
if (ui->combo->count() > 0) \
    on_##combo##_currentIndexChanged(ui->combo->currentIndex()); \
else \
    this->target->Reset();

void MappingUI_V1::on_btnRemoveMouseEvent_clicked(){
    /*if (this->profile == nullptr) return;
    int currentMapping = ui->listMappings->currentIndex().row();
    if (!(currentMapping >= 0 && currentMapping < this->profile->mappings.size())) return;
    MappingV1* mapping = static_cast<MappingV1*>(this->profile->mappings[currentMapping]);

    int index = ui->cbxMouseEvents->currentIndex();

    if (mapping->targetsMap.contains(EventBase::eEventType::eMouse)){
        if (index >= 0 && index < mapping->targetsMap[EventBase::eEventType::eMouse].size()){
            EventBase* event = mapping->targetsMap[EventBase::eEventType::eMouse][index];
            mapping->targetsMap[EventBase::eEventType::eMouse].remove(index);
            delete event;

            ui->cbxMouseEvents->removeItem(index);

            if (mapping->targetsMap[EventBase::eEventType::eMouse].isEmpty())
                mapping->targetsMap.remove(EventBase::eEventType::eMouse);
        }
    }*/

    RemoveTargetMapping(cbxMouseEvents, mouseTarget, Mouse);
}

void MappingUI_V1::on_btnRemoveTouchpadEvent_clicked(){
    RemoveTargetMapping(cbxTouchpadEvents, touchpadTarget, Touchpad);
}

void MappingUI_V1::on_btnRemoveTouchscreenEvent_clicked(){
    RemoveTargetMapping(cbxTouchscreenEvents, touchscreenTarget, Touchscreen);
}

void MappingUI_V1::on_btnRemoveGamepadEvent_clicked(){
    RemoveTargetMapping(cbxGamepadEvents, gamepadTarget, Gamepad);
}

#undef RemoveTargetMapping

void MappingUI_V1::on_btnTargetRemoveDBus_clicked(){
    if (this->profile == nullptr) return;

    int currentMapping = ui->listMappings->currentIndex().row();
    if (!(currentMapping >= 0 && currentMapping < this->profile->mappings.size())) return;
    MappingV1* mapping = static_cast<MappingV1*>(this->profile->mappings[currentMapping]);

    int index = ui->listTargetDBus->currentRow();

    if (mapping->targetsMap.contains(EventBase::eEventType::eDBus)){
        if (index >= 0 && index < mapping->targetsMap[EventBase::eEventType::eDBus].size()){
            EventBase* event = mapping->targetsMap[EventBase::eEventType::eDBus][index];
            mapping->targetsMap[EventBase::eEventType::eDBus].remove(index);
            delete event;

            delete ui->listTargetDBus->takeItem(index);

            if (mapping->targetsMap[EventBase::eEventType::eDBus].isEmpty())
                mapping->targetsMap.remove(EventBase::eEventType::eDBus);
        }
    }
}
//=======================================

