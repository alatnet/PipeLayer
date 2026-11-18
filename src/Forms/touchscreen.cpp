#include "touchscreen.h"
#include "ui_touchscreen.h"

Touchscreen::Touchscreen(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Touchscreen)
{
    ui->setupUi(this);
}

Touchscreen::~Touchscreen()
{
    delete ui;
}

void Touchscreen::Load(EventBase* event){
    this->DisableNotify = true;

    if (event->getEventType() != EventBase::eEventType::eTouchscreen){
        this->editingEvent.reset();
    } else {
        this->editingEvent.copy(event);
    }

    if (this->editingEvent.motion){
        ui->grpMotion->setChecked(true);

        if (this->editingEvent.motion->region){
            ui->cbxRegion->setChecked(true);
            ui->comboRegion->setCurrentIndex(magic_enum::enum_integer(this->editingEvent.motion->region.value()));
        }

        if (this->editingEvent.motion->speed_pps){
            ui->cbxSpeedPPS->setChecked(true);
            ui->spinSpeedPPS->setValue(this->editingEvent.motion->speed_pps.value());
        }
    }

    if (this->editingEvent.button){
        ui->cbxButton->setChecked(true);
        ui->comboTouch->setCurrentIndex(magic_enum::enum_integer(this->editingEvent.button.value()));
    }

    this->DisableNotify = false;
}

void Touchscreen::Reset(){
    this->DisableNotify = true;

    this->editingEvent.reset();

    ui->grpMotion->setChecked(false);
    ui->cbxRegion->setChecked(false);
    ui->cbxSpeedPPS->setChecked(false);
    ui->cbxButton->setChecked(false);
    ui->comboRegion->setCurrentIndex(0);
    ui->comboTouch->setCurrentIndex(0);
    ui->spinSpeedPPS->setValue(800);

    this->DisableNotify = false;
}

void Touchscreen::on_grpMotion_clicked(bool checked){
    if (this->DisableNotify) return;

    if (checked){
        this->editingEvent.motion = TouchscreenEvent::TouchMotion();
        ui->comboRegion->setEnabled(false);
        ui->spinSpeedPPS->setEnabled(false);
    } else {
        this->editingEvent.motion = std::nullopt;
        ui->cbxRegion->setChecked(false);
        ui->cbxSpeedPPS->setChecked(false);
        ui->comboRegion->setCurrentIndex(0);
        ui->spinSpeedPPS->setValue(800);
    }

    emit notifyUpdate(this->editingEvent);
}

void Touchscreen::on_cbxRegion_clicked(bool checked){
    if (this->DisableNotify) return;

    if (checked){
        this->editingEvent.motion->region = PipeLayer::eTouchMotion::left;
    } else {
        this->editingEvent.motion->region = std::nullopt;
        ui->comboRegion->setCurrentIndex(0);
    }

    emit notifyUpdate(this->editingEvent);
}

void Touchscreen::on_comboRegion_currentIndexChanged(int index){
    if (this->DisableNotify) return;

    if (this->editingEvent.motion->region)
        this->editingEvent.motion->region = magic_enum::enum_cast<PipeLayer::eTouchMotion>(index);

    emit notifyUpdate(this->editingEvent);
}

void Touchscreen::on_cbxSpeedPPS_clicked(bool checked){
    if (this->DisableNotify) return;

    if (checked){
        this->editingEvent.motion->speed_pps = 800;
    } else {
        this->editingEvent.motion->speed_pps = std::nullopt;
        ui->spinSpeedPPS->setValue(800);
    }

    emit notifyUpdate(this->editingEvent);
}

void Touchscreen::on_spinSpeedPPS_valueChanged(int arg1){
    if (this->DisableNotify) return;

    if (this->editingEvent.motion->speed_pps)
        this->editingEvent.motion->speed_pps = arg1;

    emit notifyUpdate(this->editingEvent);
}

void Touchscreen::on_cbxButton_clicked(bool checked){
    if (this->DisableNotify) return;

    if (checked){
        this->editingEvent.button = PipeLayer::eTouch::Touch;
    } else {
        this->editingEvent.button = std::nullopt;
        ui->comboTouch->setCurrentIndex(0);
    }

    emit notifyUpdate(this->editingEvent);
}

void Touchscreen::on_comboTouch_currentIndexChanged(int index){
    if (this->DisableNotify) return;

    if (this->editingEvent.button)
        this->editingEvent.button = magic_enum::enum_cast<PipeLayer::eTouch>(index);

    emit notifyUpdate(this->editingEvent);
}
