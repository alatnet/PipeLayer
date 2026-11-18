#include "mouse.h"
#include "ui_mouse.h"

Mouse::Mouse(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Mouse)
{
    ui->setupUi(this);

    this->SetupArrays();

    for(int i=0; i< magic_enum::enum_integer(PipeLayer::eMouseButton::SIZE); i++)
        connect(this->buttons[i], &QPushButton::clicked, this, &Mouse::on_buttonClick);
}

Mouse::~Mouse()
{

    for(int i=0; i< magic_enum::enum_integer(PipeLayer::eMouseButton::SIZE); i++)
        disconnect(this->buttons[i], &QPushButton::clicked, this, &Mouse::on_buttonClick);

    delete ui;

    delete [] buttons;
}

void Mouse::Load(EventBase* event){
    this->DisableNotify = true;

    if (event->getEventType() != EventBase::eEventType::eMouse){
        this->editingEvent.reset();
    } else {
        this->editingEvent.copy(event);
    }

    if (this->editingEvent.button){
        ui->grpButtons->setChecked(true);
        this->buttons[magic_enum::enum_integer(this->editingEvent.button.value())]->setChecked(true);
    }

    if (this->editingEvent.motion) {
        ui->grpMotion->setChecked(true);

        if (this->editingEvent.motion->direction){
            ui->cbxDirection->setChecked(true);
            ui->comboDirection->setCurrentIndex(magic_enum::enum_integer(this->editingEvent.motion->direction.value()));
        }

        if (this->editingEvent.motion->speed_pps){
            ui->cbxSpeedPPS->setChecked(true);
            ui->spinSpeedPPS->setValue(this->editingEvent.motion->speed_pps.value());
        }
    }
    this->DisableNotify = false;
}

void Mouse::Reset(){
    this->DisableNotify = true;

    this->editingEvent.reset();

    ui->grpMotion->setChecked(false);
    ui->grpButtons->setChecked(false);

    ui->cbxSpeedPPS->setChecked(false);
    ui->spinSpeedPPS->setValue(800);

    ui->cbxDirection->setChecked(false);
    ui->comboDirection->setCurrentIndex(0);

    for(int i=0; i< magic_enum::enum_integer(PipeLayer::eMouseButton::SIZE); i++)
        if (this->buttons[i] != nullptr) this->buttons[i]->setChecked(false);

    this->DisableNotify = false;
}

void Mouse::SetupArrays(){
    this->buttons = new QPushButton*[magic_enum::enum_integer(PipeLayer::eMouseButton::SIZE)];

    this->buttons[magic_enum::enum_integer(PipeLayer::eMouseButton::Left)] = this->ui->btnMouseLeft;
    this->buttons[magic_enum::enum_integer(PipeLayer::eMouseButton::Right)] = this->ui->btnMouseRight;
    this->buttons[magic_enum::enum_integer(PipeLayer::eMouseButton::Middle)] = this->ui->btnMouseMiddle;
    this->buttons[magic_enum::enum_integer(PipeLayer::eMouseButton::WheelUp)] = this->ui->btnMouseWheelUp;
    this->buttons[magic_enum::enum_integer(PipeLayer::eMouseButton::WheelDown)] = this->ui->btnMouseWheelDown;
    this->buttons[magic_enum::enum_integer(PipeLayer::eMouseButton::WheelLeft)] = this->ui->btnMouseWheelLeft;
    this->buttons[magic_enum::enum_integer(PipeLayer::eMouseButton::WheelRight)] = this->ui->btnMouseWheelRight;
    this->buttons[magic_enum::enum_integer(PipeLayer::eMouseButton::Extra1)] = this->ui->btnMouseExtra1;
    this->buttons[magic_enum::enum_integer(PipeLayer::eMouseButton::Extra2)] = this->ui->btnMouseExtra2;

    for(int i=0; i< magic_enum::enum_integer(PipeLayer::eMouseButton::SIZE); i++)
        if (this->buttons[i] != nullptr)
            this->buttons[i]->setProperty("Button", i);
}

void Mouse::on_buttonClick(bool toggle){
    if (this->DisableNotify) return;

    QObject* senderObj = sender();
    if (senderObj == nullptr) return;

    PipeLayer::eMouseButton key = magic_enum::enum_value<PipeLayer::eMouseButton>(senderObj->property("Button").value<int>());

    if (!toggle) this->editingEvent.button = std::nullopt;
    else this->editingEvent.button = key;

    if (toggle == true){
        //find the previous key that has been toggled.
        for(int i=0; i< magic_enum::enum_integer(PipeLayer::eMouseButton::SIZE); i++){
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

/*void Mouse::on_grpButtons_clicked(bool checked){
    if (this->DisableNotify) return;

    if (!checked){
        this->editingEvent.button = std::nullopt;

        for(int i=0; i< magic_enum::enum_integer(PipeLayer::eMouseButton::SIZE); i++)
            if (this->buttons[i] != nullptr) this->buttons[i]->setChecked(false);
    }

    emit notifyUpdate(this->editingEvent);
}*/

void Mouse::on_grpMotion_clicked(bool checked){
    if (this->DisableNotify) return;

    if (checked){
        this->editingEvent.motion = MouseEvent::MouseMotion();
    } else {
        this->editingEvent.motion = std::nullopt;

        ui->cbxSpeedPPS->setChecked(false);
        ui->spinSpeedPPS->setValue(800);

        ui->cbxDirection->setChecked(false);
        ui->comboDirection->setCurrentIndex(0);
    }

    emit notifyUpdate(this->editingEvent);
}

void Mouse::on_cbxDirection_clicked(bool checked){
    if (this->DisableNotify) return;

    if (checked){
        this->editingEvent.motion->direction = PipeLayer::eMouseMotion::horizontal;
    } else {
        this->editingEvent.motion->direction = std::nullopt;
        ui->comboDirection->setCurrentIndex(0);
    }

    emit notifyUpdate(this->editingEvent);
}

void Mouse::on_cbxSpeedPPS_clicked(bool checked){
    if (this->DisableNotify) return;

    if (checked){
        this->editingEvent.motion->speed_pps = 800;
    } else {
        this->editingEvent.motion->speed_pps = std::nullopt;
        ui->spinSpeedPPS->setValue(800);
    }

    emit notifyUpdate(this->editingEvent);
}

void Mouse::on_comboDirection_currentIndexChanged(int index){
    if (this->DisableNotify) return;

    if (this->editingEvent.motion->direction)
        this->editingEvent.motion->direction = magic_enum::enum_value<PipeLayer::eMouseMotion>(index);

    emit notifyUpdate(this->editingEvent);
}

void Mouse::on_spinSpeedPPS_valueChanged(int arg1){
    if (this->DisableNotify) return;

    if (this->editingEvent.motion->speed_pps)
        this->editingEvent.motion->speed_pps = arg1;

    emit notifyUpdate(this->editingEvent);
}
