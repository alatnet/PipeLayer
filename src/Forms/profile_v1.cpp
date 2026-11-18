#include "profile_v1.h"
#include "ui_profile_v1.h"

#include "../Enums.h"

Profile_v1::Profile_v1(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Profile_v1)
    , mapping(new MappingUI_V1)
    , profile(nullptr)
{
    ui->setupUi(this);

    ui->areaMapping->layout()->addWidget(this->mapping);
    mapping->show();

    this->SetupCheckboxes();

    for (int i = 0; i < magic_enum::enum_integer(PipeLayer::eTargetDevices::SIZE); i++){
        connect(this->checkboxes[i], &QCheckBox::clicked, this, &Profile_v1::on_targetDevices_clicked);
    }
}

Profile_v1::~Profile_v1()
{
    delete ui;
    delete mapping;
    delete [] checkboxes;
}

void Profile_v1::reset(){
    for (int i=0; i<magic_enum::enum_integer(PipeLayer::eTargetDevices::SIZE); i++)
        this->checkboxes[i]->setChecked(false);

    ui->grpTargetDevices->setChecked(false);

    ui->tbxProfileName->clear();

    this->mapping->reset();
}

void Profile_v1::load(ProfileBase *profileIn){
    this->profile = static_cast<ProfileV1*>(profileIn);

    ui->tbxProfileName->setText(this->profile->name);

    if (this->profile->targetDevices)
        for (int i = 0; i < magic_enum::enum_integer(PipeLayer::eTargetDevices::SIZE); i++)
            this->checkboxes[i]->setChecked(this->profile->targetDevices->data & 1 << i);
    else
        for (int i = 0; i < magic_enum::enum_integer(PipeLayer::eTargetDevices::SIZE); i++)
            this->checkboxes[i]->setChecked(false);

    this->mapping->load(profile);
}

void Profile_v1::SetupCheckboxes(){
    this->checkboxes = new QCheckBox*[magic_enum::enum_integer(PipeLayer::eTargetDevices::SIZE)];
    this->checkboxes[magic_enum::enum_integer(PipeLayer::eTargetDevices::deck)] = ui->cbTargetDeck;
    this->checkboxes[magic_enum::enum_integer(PipeLayer::eTargetDevices::deck_uhid)] = ui->cbTargetDeckUHID;
    this->checkboxes[magic_enum::enum_integer(PipeLayer::eTargetDevices::ds5)] = ui->cbTargetDS5;
    this->checkboxes[magic_enum::enum_integer(PipeLayer::eTargetDevices::ds5_edge)] = ui->cbTargetDS5Edge;
    this->checkboxes[magic_enum::enum_integer(PipeLayer::eTargetDevices::gamepad)] = ui->cbTargetGamepad;
    this->checkboxes[magic_enum::enum_integer(PipeLayer::eTargetDevices::hori_steam)] = ui->cbTargetHoriSteam;
    this->checkboxes[magic_enum::enum_integer(PipeLayer::eTargetDevices::keyboard)] = ui->cbTargetKeyboard;
    this->checkboxes[magic_enum::enum_integer(PipeLayer::eTargetDevices::mouse)] = ui->cbTargetMouse;
    this->checkboxes[magic_enum::enum_integer(PipeLayer::eTargetDevices::touchpad)] = ui->cbTargetTouchpad;
    this->checkboxes[magic_enum::enum_integer(PipeLayer::eTargetDevices::touchscreen)] = ui->cbTargetTouchscreen;
    this->checkboxes[magic_enum::enum_integer(PipeLayer::eTargetDevices::xb360)] = ui->cbTargetXB360;
    this->checkboxes[magic_enum::enum_integer(PipeLayer::eTargetDevices::xbox_elite)] = ui->cbTargetXBoxElite;
    this->checkboxes[magic_enum::enum_integer(PipeLayer::eTargetDevices::xbox_series)] = ui->cbTargetXBoxSeries;

    for (int i = 0; i < magic_enum::enum_integer(PipeLayer::eTargetDevices::SIZE); i++){
        this->checkboxes[i]->setProperty("id", i);
    }
}

//=======================================
//SLOTS
//=======================================
void Profile_v1::on_tbxProfileName_textChanged(){
    if (this->profile == nullptr) return;

    this->profile->name = ui->tbxProfileName->text();
    emit profileNameChanged(this->profile->name);
}

void Profile_v1::on_targetDevices_clicked(bool toggle){
    if (this->profile == nullptr) return;

    QObject* senderObj = sender();
    if (senderObj == nullptr) return;

    int targetID = senderObj->property("id").value<int>();

    PipeLayer::eTargetDevices target = magic_enum::enum_value<PipeLayer::eTargetDevices>(targetID);

    uint16_t data = this->profile->targetDevices->data;

    if (toggle)
        data |= ( 1 << targetID);
    else
        data &= ~(1 << targetID);

    this->profile->targetDevices->data = data;
}
//=======================================
