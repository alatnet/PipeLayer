#include "touchpad.h"
#include "ui_touchpad.h"

Touchpad::Touchpad(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Touchpad)
{
    ui->setupUi(this);
}

Touchpad::~Touchpad()
{
    delete ui;
}

void Touchpad::Load(EventBase* event){
    this->DisableNotify = true;

    if (event->getEventType() != EventBase::eEventType::eTouchpad){
        this->editingEvent.reset();
    } else {
        this->editingEvent.copy(event);
    }

    if (this->editingEvent.name){
        ui->cbxPad->setChecked(true);
        ui->comboPad->setCurrentIndex(magic_enum::enum_integer(this->editingEvent.name.value()));
    }

    if (this->editingEvent.touch){
        ui->grpMotion->setChecked(true);

        if (this->editingEvent.touch->region){
            ui->cbxRegion->setChecked(true);
            ui->comboRegion->setCurrentIndex(magic_enum::enum_integer(this->editingEvent.touch->region.value()));
        }

        if (this->editingEvent.touch->speed_pps){
            ui->cbxSpeedPPS->setChecked(true);
            ui->spinSpeedPPS->setValue(this->editingEvent.touch->speed_pps.value());
        }
    }

    this->DisableNotify = false;
}

void Touchpad::Reset(){
    this->DisableNotify = true;

    this->editingEvent.reset();

    ui->cbxPad->setChecked(false);
    ui->cbxRegion->setChecked(false);
    ui->grpMotion->setChecked(false);
    ui->spinSpeedPPS->setValue(800);
    ui->comboRegion->setCurrentIndex(0);
    ui->comboPad->setCurrentIndex(0);

    this->DisableNotify = false;
}

void Touchpad::on_cbxPad_clicked(bool checked){
    if (this->DisableNotify) return;

    if (checked){
        this->editingEvent.name = PipeLayer::eTouchpadButton::LeftPad;
    } else {
        this->editingEvent.name = std::nullopt;
        ui->comboPad->setCurrentIndex(0);
    }

    emit notifyUpdate(this->editingEvent);
}

void Touchpad::on_comboPad_currentIndexChanged(int index){
    if (this->DisableNotify) return;

    if (this->editingEvent.name)
        this->editingEvent.name = magic_enum::enum_value<PipeLayer::eTouchpadButton>(index);

    emit notifyUpdate(this->editingEvent);
}

void Touchpad::on_grpMotion_clicked(bool checked){
    if (this->DisableNotify) return;

    if (checked){
        this->editingEvent.touch = TouchscreenEvent::TouchMotion();
        ui->comboRegion->setEnabled(false);
        ui->spinSpeedPPS->setEnabled(false);
    } else {
        this->editingEvent.touch = std::nullopt;
        ui->cbxRegion->setChecked(false);
        ui->cbxSpeedPPS->setChecked(false);
        ui->comboRegion->setCurrentIndex(0);
        ui->spinSpeedPPS->setValue(800);
    }

    emit notifyUpdate(this->editingEvent);
}

void Touchpad::on_cbxRegion_clicked(bool checked){
    if (this->DisableNotify) return;

    if (checked){
        this->editingEvent.touch->region = PipeLayer::eTouchMotion::left;
    } else {
        this->editingEvent.touch->region = std::nullopt;
        ui->comboRegion->setCurrentIndex(0);
    }

    emit notifyUpdate(this->editingEvent);
}

void Touchpad::on_comboRegion_currentIndexChanged(int index){
    if (this->DisableNotify) return;

    if (this->editingEvent.touch->region)
        this->editingEvent.touch->region = magic_enum::enum_cast<PipeLayer::eTouchMotion>(index);

    emit notifyUpdate(this->editingEvent);
}

void Touchpad::on_cbxSpeedPPS_clicked(bool checked){
    if (this->DisableNotify) return;

    if (checked){
        this->editingEvent.touch->speed_pps = 800;
    } else {
        this->editingEvent.touch->speed_pps = std::nullopt;
        ui->spinSpeedPPS->setValue(800);
    }

    emit notifyUpdate(this->editingEvent);
}

void Touchpad::on_spinSpeedPPS_valueChanged(int arg1){
    if (this->DisableNotify) return;

    if (this->editingEvent.touch->speed_pps)
        this->editingEvent.touch->speed_pps = arg1;

    emit notifyUpdate(this->editingEvent);
}
