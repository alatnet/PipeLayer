#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDir>

#include <QVector>
#include <QPair>

#include <string>

#include <yaml-cpp/yaml.h>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , deviceProfileUI(new DeviceProfileMain)
    , profileUI(new ProfileMain)
{
    ui->setupUi(this);

    connect(this->deviceProfileUI, &DeviceProfileMain::updateStatusBar, ui->statusbar, &QStatusBar::showMessage);
    connect(this->deviceProfileUI, &DeviceProfileMain::clearStatusBar, ui->statusbar, &QStatusBar::clearMessage);

    connect(this->profileUI, &ProfileMain::refreshProfiles, this, &MainWindow::on_refreshProfiles);

    ui->tabMain->layout()->addWidget(this->deviceProfileUI);
    this->deviceProfileUI->show();

    ui->tabProfiles->layout()->addWidget(this->profileUI);
    this->profileUI->show();

    //Refresh all Composite Devices
    this->ui->statusbar->showMessage("Updating Composite Device List");
    this->deviceProfileUI->RefreshCompositeDevices();

    //Refresh Profiles
    this->ui->statusbar->showMessage("Updating Profile List");
    this->RefreshProfiles();

    this->ui->statusbar->showMessage("Updating Device List");
    this->RefreshDevices();

    this->ui->statusbar->showMessage("Updating Capability Map List");
    this->RefreshCapabilityMaps();

    this->ui->statusbar->clearMessage();
}

MainWindow::~MainWindow()
{
    disconnect(this->deviceProfileUI, &DeviceProfileMain::updateStatusBar, ui->statusbar, &QStatusBar::showMessage);
    disconnect(this->deviceProfileUI, &DeviceProfileMain::clearStatusBar, ui->statusbar, &QStatusBar::clearMessage);

    disconnect(this->profileUI, &ProfileMain::refreshProfiles, this, &MainWindow::on_refreshProfiles);

    delete ui;
    delete profileUI;
}

void MainWindow::on_refreshProfiles(){
    this->RefreshProfiles();
}

//=======================================
//Refresh Information
//=======================================
void MainWindow::RefreshProfiles(){
    QDir profilesDir = QDir("/usr/share/inputplumber/profiles");
    profilesDir.setFilter(QDir::Files | QDir::NoDotAndDotDot);
    QFileInfoList profiles = profilesDir.entryInfoList();

    QVector<QPair<QString, QString>> profileList;

    this->profileUI->Reset();
    this->deviceProfileUI->Reset();

    for (const QFileInfo entry : profiles){
        auto filepath = entry.absoluteFilePath();
        YAML::Node profile;

        try {
            profile = YAML::LoadFile(filepath.toStdString());
        } catch(std::exception e) {
            continue;
        }

        QString profileName = QString(profile["name"].as<std::string>().c_str());
        profileList.push_back({profileName, filepath});
    }

    this->profileUI->RefreshProfiles(profileList);
    this->deviceProfileUI->RefreshProfiles(profileList);
}

void MainWindow::RefreshDevices(){
    QDir devicesDir = QDir("/usr/share/inputplumber/devices");
    QDir devicesD_Dir = QDir("/etc/inputplumber/devices.d/"); //may not have
    devicesDir.setFilter(QDir::Files | QDir::NoDotAndDotDot);
    devicesD_Dir.setFilter(QDir::Files | QDir::NoDotAndDotDot);

    QFileInfoList devicesList = devicesDir.entryInfoList();

    auto devicesYAMLTbl = this->ui->tbl_DevicesYAML;
    devicesYAMLTbl->clearContents();
    devicesYAMLTbl->setRowCount(0);

    for (const QFileInfo entry : devicesList){
        auto filepath = entry.absoluteFilePath();
        YAML::Node device;

        try {
            device = YAML::LoadFile(filepath.toStdString());
        } catch(std::exception e) {
            continue;
        }

        int row = devicesYAMLTbl->rowCount();
        devicesYAMLTbl->insertRow(row);
        devicesYAMLTbl->setItem(row, 1, new QTableWidgetItem(entry.fileName()));
        devicesYAMLTbl->setItem(row, 2, new QTableWidgetItem("No"));

        QString deviceName = QString(device["name"].as<std::string>().c_str());

        devicesYAMLTbl->setItem(row, 0, new QTableWidgetItem(deviceName));
    }

    if (devicesD_Dir.exists()){
        devicesList = devicesD_Dir.entryInfoList();

        for (const QFileInfo entry : devicesList){
            auto filepath = entry.absoluteFilePath();
            YAML::Node device;

            try {
                device = YAML::LoadFile(filepath.toStdString());
            } catch (std::exception e) {
                continue;
            }

            int row = devicesYAMLTbl->rowCount();
            devicesYAMLTbl->insertRow(row);
            devicesYAMLTbl->setItem(row, 1, new QTableWidgetItem(entry.fileName()));
            devicesYAMLTbl->setItem(row, 2, new QTableWidgetItem("Yes"));

            QString deviceName = QString(device["name"].as<std::string>().c_str());

            devicesYAMLTbl->setItem(row, 0, new QTableWidgetItem(deviceName));
        }
    }

    devicesYAMLTbl->resizeColumnsToContents();
}

void MainWindow::RefreshCapabilityMaps(){
    QDir mapsDir = QDir("/usr/share/inputplumber/capability_maps/");
    mapsDir.setFilter(QDir::Files | QDir::NoDotAndDotDot);

    QFileInfoList mapsList = mapsDir.entryInfoList();

    auto mapsYAMLTbl = this->ui->tbl_CapabilityMapYAML;
    mapsYAMLTbl->clearContents();
    mapsYAMLTbl->setRowCount(0);

    for (const QFileInfo entry : mapsList){
        auto filepath = entry.absoluteFilePath();
        YAML::Node capabilityMap;

        try {
            capabilityMap = YAML::LoadFile(filepath.toStdString());
        } catch(std::exception e) {
            continue;
        }

        int row = mapsYAMLTbl->rowCount();
        mapsYAMLTbl->insertRow(row);

        mapsYAMLTbl->setItem(row, 1, new QTableWidgetItem(entry.fileName()));
        mapsYAMLTbl->setItem(row, 2, new QTableWidgetItem("No"));

        QString mapName = QString(capabilityMap["name"].as<std::string>().c_str());
        QString mapID = QString(capabilityMap["id"].as<std::string>().c_str());
        QString mapVersion = QString(capabilityMap["version"].as<std::string>().c_str());

        mapsYAMLTbl->setItem(row, 0, new QTableWidgetItem(mapName));
        mapsYAMLTbl->setItem(row, 2, new QTableWidgetItem(mapID));
        mapsYAMLTbl->setItem(row, 3, new QTableWidgetItem(mapVersion));
    }

    mapsYAMLTbl->resizeColumnsToContents();
}
//=======================================

