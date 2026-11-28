#include "profilemain.h"
#include "ui_profilemain.h"

#include <QDir>
#include <QTemporaryFile>
#include <QMessageBox>

#include "../Profiles/ProfileFactory.h"
#include "../Profiles//ProfileV1.h"

#include "profileadddialog.h"

ProfileMain::ProfileMain(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ProfileMain)
    , profileUI(new Profile_v1)
    , currProfile(nullptr)
{
    ui->setupUi(this);

    ui->areaProfile->layout()->addWidget(this->profileUI);
    this->profileUI->show();

    connect(this->profileUI, &Profile_v1::profileNameChanged, this, &ProfileMain::on_profileNameChanged);
}

ProfileMain::~ProfileMain()
{
    disconnect(this->profileUI, &Profile_v1::profileNameChanged, this, &ProfileMain::on_profileNameChanged);

    delete ui;
    delete profileUI;

    if (currProfile != nullptr) delete currProfile;
}

void ProfileMain::Reset(){
    ui->cbxProfilesYAML->clear();
    this->profileUI->reset();
}

void ProfileMain::on_cbxProfilesYAML_currentIndexChanged(int index) {
    this->profileUI->reset();
    if (index == 0) return;

    QString profilePath = ui->cbxProfilesYAML->itemData(index).toString();

    if (profilePath == ""){
        delete this->currProfile;
        this->currProfile = nullptr;
        return;
    }

    if (this->currProfile != nullptr) delete this->currProfile;

    this->currProfile = ProfileFactory::createProfile(1);

    YAML::Node profileYAMLData = YAML::LoadFile(profilePath.toStdString());
    this->currProfile->deserialize(profileYAMLData);
    this->profileUI->load(this->currProfile);
}

void ProfileMain::on_profileNameChanged(QString name){
    int index = ui->cbxProfilesYAML->currentIndex();
    ui->cbxProfilesYAML->setItemText(index, name);
}

void ProfileMain::RefreshProfiles(QVector<QPair<QString, QString>> profiles){
    ui->cbxProfilesYAML->clear();
    ui->cbxProfilesYAML->addItem("","");

    for (QPair<QString, QString> profile : profiles)
        ui->cbxProfilesYAML->addItem(profile.first, profile.second);
}

void ProfileMain::on_btnAddProfile_clicked(){
    //Dialog box
    ProfileAddDialog d(this);
    d.exec();

    if (d.getStatus() == QDialog::DialogCode::Accepted){
        //create dummy profile
        ProfileV1 profile;
        profile.name = d.getProfileName();

        YAML::Emitter emitter;
        emitter << profile.serialize();

        QTemporaryFile dummy;
        if (dummy.open()){
            dummy.write(emitter.c_str());
            dummy.close();
            dummy.setPermissions(
                QFile::Permission::ReadOwner | QFile::Permission::WriteOwner |
                QFile::Permission::ReadGroup | QFile::Permission::ReadOther
            );

            //copy dummy profile to profile directory [requests admin]
            QString execStr = "pkexec cp -u " + dummy.fileName() + " /usr/share/inputplumber/profiles/" + d.getFileName() + ".yaml";
            system(execStr.toStdString().c_str());
        }

        emit refreshProfiles();
    }
}

void ProfileMain::on_btnRemoveProfile_clicked(){
    int index = this->ui->cbxProfilesYAML->currentIndex();
    QString filepathStr = this->ui->cbxProfilesYAML->itemData(index).toString();
    QString profileName = this->ui->cbxProfilesYAML->currentText();

    QMessageBox msg(this);
    msg.setText("Removal of profile is permanent.");
    msg.setInformativeText("Are you sure you wish to remove \"" + profileName + "\"?");
    msg.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
    msg.setDefaultButton(QMessageBox::No);
    int ret = msg.exec();

    if (ret == QMessageBox::Yes){
        QString execStr = "pkexec rm " + filepathStr;
        system(execStr.toStdString().c_str());
        emit refreshProfiles();
    }
}

void ProfileMain::on_btnSaveProfile_clicked(){
    int index = this->ui->cbxProfilesYAML->currentIndex();
    QString filepathStr = this->ui->cbxProfilesYAML->itemData(index).toString();

    //save
    YAML::Emitter emitter;
    emitter << this->currProfile->serialize();
    QTemporaryFile dummy;
    if (dummy.open()){
        dummy.write(emitter.c_str());
        dummy.close();
        dummy.setPermissions(
            QFile::Permission::ReadOwner | QFile::Permission::WriteOwner |
            QFile::Permission::ReadGroup | QFile::Permission::ReadOther
        );

        //copy dummy profile to profile directory [requests admin]
        QString execStr = "pkexec cp -u " + dummy.fileName() + " " + filepathStr;
        system(execStr.toStdString().c_str());
    }
    //reload
    emit refreshProfiles();

    if (index >= 1 && index < this->ui->cbxProfilesYAML->count())
        this->ui->cbxProfilesYAML->setCurrentIndex(index);
}

