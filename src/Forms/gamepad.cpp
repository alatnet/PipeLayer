#include "gamepad.h"
#include "ui_gamepad.h"

#define NUM_COMBO 8
#define NUM_CHECK 7
#define NUM_DOUBLESPIN 3
#define NUM_GROUP 5

Gamepad::Gamepad(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Gamepad)
{
    ui->setupUi(this);

    this->SetupArrays();

    for(int i=0; i< magic_enum::enum_integer(PipeLayer::eGamepadButton::SIZE); i++)
        connect(this->buttons[i], &QPushButton::clicked, this, &Gamepad::on_buttonClick);

    for (int i=0; i<NUM_COMBO; i++)
        connect(this->comboBoxes[i], &QComboBox::currentIndexChanged, this, &Gamepad::on_comboIndexChanged);

    for (int i=0; i<NUM_CHECK; i++)
        connect(this->checkBoxes[i], &QCheckBox::clicked, this, &Gamepad::on_checkboxClick);

    for (int i=0; i<NUM_DOUBLESPIN; i++)
        connect(this->doubleSpin[i], &QDoubleSpinBox::valueChanged, this, &Gamepad::on_spinValue);

    for (int i=0; i<NUM_GROUP; i++)
        connect(this->groupBoxes[i], &QGroupBox::clicked, this, &Gamepad::on_groupClick);
}

Gamepad::~Gamepad()
{
    for(int i=0; i< magic_enum::enum_integer(PipeLayer::eGamepadButton::SIZE); i++)
        disconnect(this->buttons[i], &QPushButton::clicked, this, &Gamepad::on_buttonClick);

    for (int i=0; i<NUM_COMBO; i++)
        disconnect(this->comboBoxes[i], &QComboBox::currentIndexChanged, this, &Gamepad::on_comboIndexChanged);

    for (int i=0; i<NUM_CHECK; i++)
        disconnect(this->checkBoxes[i], &QCheckBox::clicked, this, &Gamepad::on_checkboxClick);

    for (int i=0; i<NUM_DOUBLESPIN; i++)
        disconnect(this->doubleSpin[i], &QDoubleSpinBox::valueChanged, this, &Gamepad::on_spinValue);

    for (int i=0; i<NUM_GROUP; i++)
        disconnect(this->groupBoxes[i], &QGroupBox::clicked, this, &Gamepad::on_groupClick);

    delete ui;

    delete [] buttons;
    //delete [] gyroRadios;
    delete [] comboBoxes;
    delete [] checkBoxes;
    delete [] doubleSpin;
    delete [] groupBoxes;
}

void Gamepad::Load(EventBase* event){
    this->DisableNotify = true;

    if (event->getEventType() != EventBase::eEventType::eGamepad){
        this->editingEvent.reset();
    } else {
        this->editingEvent.copy(event);
    }

    //button
    if (this->editingEvent.button) this->buttons[magic_enum::enum_integer(this->editingEvent.button.value())]->setChecked(true);

    //axis
    if (this->editingEvent.axis){
        ui->grpAxis->setChecked(true);
        ui->comboAxis->setCurrentIndex(magic_enum::enum_integer(this->editingEvent.axis->name));

        if (this->editingEvent.axis->direction){
            ui->cbxAxisDirection->setChecked(true);
            ui->comboAxisDirection->setCurrentIndex(magic_enum::enum_integer(this->editingEvent.axis->direction.value()));
        }

        if (this->editingEvent.axis->deadzone){
            ui->cbxAxisDeadzone->setChecked(true);
            ui->spinAxisDeadzone->setValue(this->editingEvent.axis->deadzone.value());
        }
    }

    //gyro
    if (this->editingEvent.gyro){
        ui->grpGyro->setChecked(true);
        ui->comboGyro->setCurrentIndex(magic_enum::enum_integer(this->editingEvent.gyro->name));

        if (this->editingEvent.gyro->direction){
            ui->cbxGyroDirection->setChecked(true);
            ui->comboGyroDirection->setCurrentIndex(magic_enum::enum_integer(this->editingEvent.gyro->direction.value()));
        }

        if (this->editingEvent.gyro->deadzone){
            ui->cbxGyroDeadzone->setChecked(true);
            ui->spinGyroDeadzone->setValue(this->editingEvent.gyro->deadzone.value());
        }

        if (this->editingEvent.gyro->axis){
            ui->cbxGyroAxis->setChecked(true);
            ui->comboGyroAxis->setCurrentIndex(magic_enum::enum_integer(this->editingEvent.gyro->axis.value()));
        }
    }

    //trigger
    if (this->editingEvent.trigger){
        ui->grpTrigger->setChecked(true);
        ui->comboTriggerAxis->setCurrentIndex(magic_enum::enum_integer(this->editingEvent.trigger->name));

        if (this->editingEvent.trigger->deadzone){
            ui->cbxTriggerDeadzone->setChecked(true);
            ui->spinTriggerDeadzone->setValue(this->editingEvent.trigger->deadzone.value());
        }
    }

    //dial
    if (this->editingEvent.dial){
        ui->grpDial->setChecked(true);
        ui->comboDialAxis->setCurrentIndex(magic_enum::enum_integer(this->editingEvent.dial->name));

        if (this->editingEvent.dial->direction){
            ui->cbxDialDirection->setChecked(true);
            ui->comboDialDirection->setCurrentIndex(magic_enum::enum_integer(this->editingEvent.dial->direction.value()));
        }
    }

    this->DisableNotify = false;
}

void Gamepad::Reset(){
    this->DisableNotify = true;

    this->editingEvent.reset();

    for(int i=0; i< magic_enum::enum_integer(PipeLayer::eGamepadButton::SIZE); i++)
        this->buttons[i]->setChecked(false);

    for (int i=0; i<NUM_COMBO; i++)
        this->comboBoxes[i]->setCurrentIndex(0);

    for (int i=0; i<NUM_CHECK; i++)
        this->checkBoxes[i]->setChecked(false);

    for (int i=0; i<NUM_DOUBLESPIN; i++)
        this->doubleSpin[i]->setValue(0.3f);

    for (int i=0; i<NUM_GROUP; i++)
        this->groupBoxes[i]->setChecked(false);

    this->DisableNotify = false;
}

void Gamepad::on_buttonClick(bool toggle){
    if (this->DisableNotify) return;
    QObject* senderObj = sender();
    if (senderObj == nullptr) return;

    PipeLayer::eGamepadButton key = magic_enum::enum_value<PipeLayer::eGamepadButton>(senderObj->property("Button").value<int>());

    if (!toggle) this->editingEvent.button = std::nullopt;
    else this->editingEvent.button = key;

    if (toggle == true){
        //find the previous key that has been toggled.
        for(int i=0; i< magic_enum::enum_integer(PipeLayer::eGamepadButton::SIZE); i++){
            if (this->buttons[i] != nullptr){
                if (this->buttons[i]->isChecked() != false && i != magic_enum::enum_integer(key)){ //if the key is checked and it isnt the key that was clicked.
                    this->buttons[i]->setChecked(false); //set it to false
                    break;
                }
            }
        }
    }

    emit notifyUpdate(this->editingEvent);
}

void Gamepad::on_comboIndexChanged(int index){
    if (this->DisableNotify) return;
    QObject* senderObj = sender();
    if (senderObj == nullptr) return;

#define ComboUpdate(var, _enum) this->editingEvent.var = magic_enum::enum_value<_enum>(index)

    switch (senderObj->property("id").toInt()){
    case 0: //Trigger Axis
        if (this->editingEvent.trigger)
            ComboUpdate(trigger->name, PipeLayer::eGamepadTrigger);
        break;
    case 1: //Axis Direction
        if (this->editingEvent.axis)
            ComboUpdate(axis->direction, PipeLayer::eGamepadAxisDirection);
        break;
    case 2: //Axis
        if (this->editingEvent.axis)
            ComboUpdate(axis->name, PipeLayer::eGamepadAxis);
        break;
    case 3: //Dial Axis
        if (this->editingEvent.dial)
            ComboUpdate(dial->name, PipeLayer::eGamepadDial);
        break;
    case 4: //Dial Direction
        if (this->editingEvent.dial)
            ComboUpdate(dial->direction, PipeLayer::eGamepadDialDirection);
        break;
    case 5: //Gyro Direction
        if (this->editingEvent.gyro)
            ComboUpdate(gyro->direction, PipeLayer::eGamepadGyroDirection);
        break;
    case 6: //Gyro
        if (this->editingEvent.gyro)
            ComboUpdate(gyro->name, PipeLayer::eGamepadGyro);
        break;
    case 7: //Gyro Axis
        if (this->editingEvent.gyro)
            ComboUpdate(gyro->axis, PipeLayer::eGamepadGyroAxis);
        break;
    }

#undef ComboUpdate

    emit notifyUpdate(this->editingEvent);
}

void Gamepad::on_checkboxClick(bool toggle){
    if (this->DisableNotify) return;
    QObject* senderObj = sender();
    if (senderObj == nullptr) return;

    switch (senderObj->property("id").toInt()){
    case 0: //Trigger Deadzone
        if (toggle){
            this->editingEvent.trigger->deadzone = 0.3f;
        } else {
            this->editingEvent.trigger->deadzone = std::nullopt;
        }
        ui->spinTriggerDeadzone->setValue(0.3f);
        break;
    case 1: //Axis Direction
        if (toggle){
            this->editingEvent.axis->direction = PipeLayer::eGamepadAxisDirection::horizontal;
        } else {
            this->editingEvent.axis->direction = std::nullopt;
        }
        ui->comboAxisDirection->setCurrentIndex(0);
        break;
    case 2: //Axis Deadzone
        if (toggle){
            this->editingEvent.axis->deadzone = 0.3f;
        } else {
            this->editingEvent.axis->deadzone = std::nullopt;
        }
        ui->spinAxisDeadzone->setValue(0.3f);
        break;
    case 3: //Dial Direction
        if (toggle){
            this->editingEvent.dial->direction = PipeLayer::eGamepadDialDirection::clockwise;
        } else {
            this->editingEvent.dial->direction = std::nullopt;
        }
        ui->comboDialDirection->setCurrentIndex(0);
        break;
    case 4: //Gyro Direction
        if (toggle){
            this->editingEvent.gyro->direction = PipeLayer::eGamepadGyroDirection::positive;
        } else {
            this->editingEvent.gyro->direction = std::nullopt;
        }
        ui->comboGyroDirection->setCurrentIndex(0);
        break;
    case 5: //Gyro Deadzone
        if (toggle){
            this->editingEvent.gyro->deadzone = 0.3f;
        } else {
            this->editingEvent.gyro->deadzone = std::nullopt;
        }
        ui->spinGyroDeadzone->setValue(0.3f);
        break;
    case 6: //Gyro Axis
        if (toggle){
            this->editingEvent.gyro->axis = PipeLayer::eGamepadGyroAxis::pitch;
        } else {
            this->editingEvent.gyro->axis = std::nullopt;
        }
        ui->comboGyroAxis->setCurrentIndex(0);
        break;
    }

    emit notifyUpdate(this->editingEvent);
}

void Gamepad::on_spinValue(double value){
    if (this->DisableNotify) return;
    QObject* senderObj = sender();
    if (senderObj == nullptr) return;

    switch (senderObj->property("id").toInt()){
    case 0: //Trigger Deadzone

        if (this->editingEvent.trigger) this->editingEvent.trigger->deadzone = value;
        break;
    case 1: //Axis Deadzone
        if (this->editingEvent.axis) this->editingEvent.axis->deadzone = value;
        break;
    case 2: //Gyro Deadzone
        if (this->editingEvent.gyro) this->editingEvent.gyro->deadzone = value;
        break;
    }

    emit notifyUpdate(this->editingEvent);
}

void Gamepad::on_groupClick(bool toggle){
    if (this->DisableNotify) return;
    QObject* senderObj = sender();
    if (senderObj == nullptr) return;

    switch (senderObj->property("id").toInt()){
    case 0: //Buttons
        if (!toggle) this->editingEvent.button = std::nullopt;
        for(int i=0; i< magic_enum::enum_integer(PipeLayer::eGamepadButton::SIZE); i++)
            this->buttons[i]->setChecked(false);
        break;
    case 1: //Trigger
        if (toggle){
            this->editingEvent.trigger = GamepadEvent::Trigger();
            this->editingEvent.trigger->name = PipeLayer::eGamepadTrigger::LeftTrigger;
        } else {
            this->editingEvent.trigger = std::nullopt;
        }
        ui->comboTriggerAxis->setCurrentIndex(0);
        ui->cbxAxisDeadzone->setChecked(false);
        ui->spinAxisDeadzone->setValue(0.3f);
        break;
    case 2: //Axis
        if (toggle){
            this->editingEvent.axis = GamepadEvent::Axis();
            this->editingEvent.axis->name = PipeLayer::eGamepadAxis::LeftStick;
        } else {
            this->editingEvent.axis = std::nullopt;
        }
        ui->comboAxis->setCurrentIndex(0);
        ui->cbxAxisDirection->setChecked(false);
        ui->comboAxisDirection->setCurrentIndex(0);
        ui->cbxAxisDeadzone->setChecked(false);
        ui->spinAxisDeadzone->setValue(0.3f);
        break;
    case 3: //Dial
        if (toggle){
            this->editingEvent.dial = GamepadEvent::Dial();
            this->editingEvent.dial->name = PipeLayer::eGamepadDial::LeftStickDial;
        } else {
            this->editingEvent.dial = std::nullopt;
        }
        ui->comboDialAxis->setCurrentIndex(0);
        ui->cbxDialDirection->setChecked(false);
        ui->comboDialDirection->setCurrentIndex(0);
        break;
    case 4: //Gyro
        if (toggle){
            this->editingEvent.gyro = GamepadEvent::Gyro();
            this->editingEvent.gyro->name = PipeLayer::eGamepadGyro::Gyro1;
        } else {
            this->editingEvent.gyro = std::nullopt;
        }

        ui->comboGyro->setCurrentIndex(0);
        ui->cbxGyroAxis->setChecked(false);
        ui->comboGyroAxis->setCurrentIndex(0);
        ui->cbxGyroDeadzone->setChecked(false);
        ui->spinGyroDeadzone->setValue(0.3f);
        ui->cbxGyroDirection->setChecked(false);
        ui->comboGyroDirection->setCurrentIndex(0);
        break;
    }

    emit notifyUpdate(this->editingEvent);
}

void Gamepad::SetupArrays(){
    this->buttons = new QPushButton*[magic_enum::enum_integer(PipeLayer::eGamepadButton::SIZE)];
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::South)] = this->ui->btnSouth;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::East)] = this->ui->btnEast;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::North)] = this->ui->btnNorth;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::West)] = this->ui->btnWest;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::Start)] = this->ui->btnStart;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::Select)] = this->ui->btnSelect;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::Guide)] = this->ui->btnGuide;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::QuickAccess)] = this->ui->btnQuickAccess;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::QuickAccess2)] = this->ui->btnQuickAccess2;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::Keyboard)] = this->ui->btnKeyboard;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::Screenshot)] = this->ui->btnScreenshot;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::DPadUp)] = this->ui->btnUp;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::DPadDown)] = this->ui->btnDown;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::DPadLeft)] = this->ui->btnLeft;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::DPadRight)] = this->ui->btnRight;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::LeftBumper)] = this->ui->btnLeftBumper;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::LeftTop)] = this->ui->btnLeftTop;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::LeftTrigger)] = this->ui->btnLeftTrigger;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::LeftPaddle1)] = this->ui->btnLeftPaddle1;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::LeftPaddle2)] = this->ui->btnLeftPaddle2;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::LeftPaddle3)] = this->ui->btnLeftPaddle3;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::LeftStick)] = this->ui->btnLeftStick;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::LeftStickTouch)] = this->ui->btnLeftStickTouch;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::LeftTouchpadTouch)] = this->ui->btnLeftTouch;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::LeftTouchpadPress)] = this->ui->btnLeftPress;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::RightBumper)] = this->ui->btnRightBumper;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::RightTop)] = this->ui->btnRightTop;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::RightTrigger)] = this->ui->btnRightTrigger;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::RightPaddle1)] = this->ui->btnRightPaddle1;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::RightPaddle2)] = this->ui->btnRightPaddle2;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::RightPaddle3)] = this->ui->btnRightPaddle3;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::RightStick)] = this->ui->btnRightStick;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::RightStickTouch)] = this->ui->btnRightStickTouch;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::RightTouchpadTouch)] = this->ui->btnRightTouch;
    this->buttons[magic_enum::enum_integer(PipeLayer::eGamepadButton::RightTouchpadPress)] = this->ui->btnRightPress;

    for(int i=0; i< magic_enum::enum_integer(PipeLayer::eGamepadButton::SIZE); i++)
        if (this->buttons[i] != nullptr)
            this->buttons[i]->setProperty("Button", i);

    this->comboBoxes = new QComboBox*[]{ //size 8
        this->ui->comboTriggerAxis,
        this->ui->comboAxisDirection,
        this->ui->comboAxis,
        this->ui->comboDialAxis,
        this->ui->comboDialDirection,
        this->ui->comboGyroDirection,
        this->ui->comboGyro,
        this->ui->comboGyroAxis
    };

    this->checkBoxes = new QCheckBox*[]{ //size 7
        this->ui->cbxTriggerDeadzone,
        this->ui->cbxAxisDirection,
        this->ui->cbxAxisDeadzone,
        this->ui->cbxDialDirection,
        this->ui->cbxGyroDirection,
        this->ui->cbxGyroDeadzone,
        this->ui->cbxGyroAxis
    };

    this->doubleSpin = new QDoubleSpinBox*[]{ //size 3
        this->ui->spinTriggerDeadzone,
        this->ui->spinAxisDeadzone,
        this->ui->spinGyroDeadzone
    };

    this->groupBoxes = new QGroupBox*[]{ //size 5
        this->ui->grpButtons,
        this->ui->grpTrigger,
        this->ui->grpAxis,
        this->ui->grpDial,
        this->ui->grpGyro
    };

    for (int i=0;i<NUM_COMBO;i++) this->comboBoxes[i]->setProperty("id", i);
    for (int i=0; i<NUM_CHECK; i++) this->checkBoxes[i]->setProperty("id", i);
    for (int i=0; i<NUM_DOUBLESPIN; i++) this->doubleSpin[i]->setProperty("id", i);
    for (int i=0; i<NUM_GROUP; i++) this->groupBoxes[i]->setProperty("id", i);
}

#undef NUM_COMBO
#undef NUM_CHECK
#undef NUM_DOUBLESPIN
#undef NUM_GROUP