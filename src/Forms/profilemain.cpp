#include "profilemain.h"
#include "ui_profilemain.h"

#include <QDir>
#include <QTemporaryFile>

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
    QDir profilesDir = QDir("/usr/share/inputplumber/profiles");

    //Dialog box
    ProfileAddDialog d(this);
    d.exec();

    if (d.getStatus() == QDialog::DialogCode::Accepted){
        //create dummy profile
        ProfileV1 profile;
        profile.name = d.getProfileName();

        YAML::Emitter emitter;
        emitter << profile.serialize();

        //TODO
        //generate random file name.
        //QString dummyPath = "/tmp/";

        //QFile dummy = QFile(dummyPath);
        QTemporaryFile dummy;
        if (dummy.open()){
            dummy.write(emitter.c_str());
            dummy.close();

            //copy dummy profile to profile directory [requests admin]
            QString execStr = "pkexec cp -u " + dummy.fileName() + " /usr/share/inputplumber/profiles/" + d.getFileName();
            system(execStr.toStdString().c_str());

            //system("pkexec cp -u /tmp/profile.json /usr/share/inputplumber/profiles/profile.json");

            //cleanup dummy file
            //execStr = "rm " + dummyPath;
            //system(execStr.toStdString().c_str());
            //dummy.moveToTrash();
        }

        emit refreshProfiles();
    }
}

void ProfileMain::on_btnRemoveProfile_clicked(){
    QDir profilesDir = QDir("/usr/share/inputplumber/profiles");

    int index = this->ui->cbxProfilesYAML->currentIndex();
    QString filepathStr = this->ui->cbxProfilesYAML->itemData(index).toString();
    QDir filepath = QDir(filepathStr);

    QFile file(filepathStr);
    file.copy("");

    QString execStr = "pkexec rm " + filepathStr;

    system(execStr.toStdString().c_str());

    emit refreshProfiles();
}

void ProfileMain::on_btnSaveProfile_clicked(){
    QDir profilesDir = QDir("/usr/share/inputplumber/profiles");

    int index = this->ui->cbxProfilesYAML->currentIndex();
    QString filepathStr = this->ui->cbxProfilesYAML->itemData(index).toString();
    QDir filepath = QDir(filepathStr);

    //save
    YAML::Emitter emitter;
    emitter << this->currProfile->serialize();

    //TODO
    //generate random file name.
    //QString dummyPath = "/tmp/";

    //QFile dummy = QFile(dummyPath);
    QTemporaryFile dummy;
    if (dummy.open()){
        dummy.write(emitter.c_str());
        dummy.close();

        //copy dummy profile to profile directory [requests admin]
        QString execStr = "pkexec cp -u " + dummy.fileName() + " " + filepathStr;
        system(execStr.toStdString().c_str());

        //cleanup dummy file
        //execStr = "rm " + dummyPath;
        //system(execStr.toStdString().c_str());
        //dummy.moveToTrash();

        //system("pkexec cp -u /tmp/profile.json /usr/share/inputplumber/profiles/profile.json");
    }

    //copy profile to profile directory [requests admin]
    //system("pkexec cp -u /tmp/profile.json /usr/share/inputplumber/profiles/profile.json");

    //reload
    emit refreshProfiles();

    if (index >= 1 && index < this->ui->cbxProfilesYAML->count())
        this->ui->cbxProfilesYAML->setCurrentIndex(index);
}

