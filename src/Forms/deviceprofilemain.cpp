#include "deviceprofilemain.h"
#include "ui_deviceprofilemain.h"

#include <QDir>

#include <QDBusInterface>
#include <QDBusReply>

#include <magic_enum/magic_enum.hpp>

enum class eInterceptMode {
    NONE = 0,
    PASS = 1,
    ALL = 2,
    GAMEPAD_ONLY = 3
};

DeviceProfileMain::DeviceProfileMain(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DeviceProfileMain)
{
    ui->setupUi(this);
}

DeviceProfileMain::~DeviceProfileMain()
{
    delete ui;
}

void DeviceProfileMain::Reset(){
    this->ui->lbl_DeviceName->setText("Unknown");
    this->ui->cbx_DeviceInterceptMode->setCurrentIndex(0);
    this->ui->cbx_DeviceProfile->setCurrentIndex(0);
}

void DeviceProfileMain::RefreshProfiles(QVector<QPair<QString, QString>> profiles){
    this->ui->cbx_DeviceProfile->clear();
    this->ui->cbx_DeviceProfile->addItem("","");

    for (QPair<QString, QString> profile : profiles)
        this->ui->cbx_DeviceProfile->addItem(profile.first, profile.second);
}

bool DeviceProfileMain::RefreshCompositeDevices(){
    auto connection = QDBusConnection::systemBus();

    if (!connection.isConnected()){
        emit updateStatusBar("Cannot connect to te D-Bus system bus.");
        return false;
    }

    std::optional<QVariantMap> data = {};

    auto activeProfilesTbl = this->ui->tbl_ActiveProfiles;
    activeProfilesTbl->clearContents();
    activeProfilesTbl->setRowCount(0);

    for(uint id=0;;id++){
        data = this->getCompositeDeviceInfo(id, connection);
        if (!data) break;

        auto info = data.value();

        int row = activeProfilesTbl->rowCount();
        activeProfilesTbl->insertRow(row);
        activeProfilesTbl->setItem(row, 0, new QTableWidgetItem(info["Name"].toString()));

        eInterceptMode interceptMode = magic_enum::enum_cast<eInterceptMode>(info["InterceptMode"].toInt()).value();
        QString interceptModeStr = "";
        interceptModeStr += magic_enum::enum_name(interceptMode);

        activeProfilesTbl->setItem(
            row,
            1,
            new QTableWidgetItem(
                interceptModeStr
            )
        );
        activeProfilesTbl->setItem(row, 2, new QTableWidgetItem(info["ProfileName"].toString()));
    }

    activeProfilesTbl->resizeColumnsToContents();

    return true;
}

//=======================================
//SLOTS
//=======================================
void DeviceProfileMain::on_btn_RefreshDevices_clicked() {
    emit updateStatusBar("Updating Composite Devices");
    if (this->RefreshCompositeDevices()) emit clearStatusBar();

    this->ui->lbl_DeviceName->setText("Unknown");
    this->ui->cbx_DeviceInterceptMode->setCurrentIndex(0);
    this->ui->cbx_DeviceProfile->setCurrentIndex(0);
}

void DeviceProfileMain::on_tbl_ActiveProfiles_cellClicked(int row, int column) {
    auto activeProfilesTbl = this->ui->tbl_ActiveProfiles;

    QString name = activeProfilesTbl->item(row, 0)->text();
    eInterceptMode interceptMode = magic_enum::enum_cast<eInterceptMode>(activeProfilesTbl->item(row, 1)->text().toStdString()).value();
    QString profile = activeProfilesTbl->item(row, 2)->text();

    this->ui->lbl_DeviceName->setText(name);
    this->ui->cbx_DeviceInterceptMode->setCurrentIndex(magic_enum::enum_integer(interceptMode));

    this->ui->cbx_DeviceProfile->setCurrentIndex(this->ui->cbx_DeviceProfile->count()-1);

    for (int i = 0; i < this->ui->cbx_DeviceProfile->count(); i++){
        QString profileCBXStr = this->ui->cbx_DeviceProfile->itemText(i);
        if (profileCBXStr == profile){
            this->ui->cbx_DeviceProfile->setCurrentIndex(i);
            break;
        }
    }
}

void DeviceProfileMain::on_btn_ApplyDeviceSettings_clicked() {
    uint deviceID = this->ui->tbl_ActiveProfiles->currentRow();
    uint interceptMode = this->ui->cbx_DeviceInterceptMode->currentIndex();
    QString profilePath = this->ui->cbx_DeviceProfile->itemData(this->ui->cbx_DeviceProfile->currentIndex()).toString();

    this->setCompositeDeviceInterceptMode(deviceID, interceptMode);
    if (!profilePath.isEmpty()) this->setCompositeDeviceProfile(deviceID, profilePath);

    this->on_btn_RefreshDevices_clicked();
}
//=======================================

//=======================================
//Composite Device Manipulation
//=======================================
std::optional<QVariantMap> DeviceProfileMain::getCompositeDeviceInfo(uint id, const QDBusConnection& bus){
    QString idStr = "/org/shadowblip/InputPlumber/CompositeDevice";
    idStr += std::to_string(id);

    QDBusInterface iface(
        "org.shadowblip.InputPlumber",
        idStr,
        "org.freedesktop.DBus.Properties",
        bus
    );

    if (iface.isValid()){
        QDBusReply<QVariantMap> all = iface.call(
            "GetAll",
            "org.shadowblip.Input.CompositeDevice"
        );

        if (all.isValid()){
            return all.value();
        }
    }

    return {};
}

void DeviceProfileMain::setCompositeDeviceInterceptMode(uint id, uint mode, const QDBusConnection& bus){
    QString idStr = "/org/shadowblip/InputPlumber/CompositeDevice";
    idStr += std::to_string(id);

    QDBusInterface iface(
        "org.shadowblip.InputPlumber",
        idStr,
        "org.freedesktop.DBus.Properties",
        bus
    );

    if (iface.isValid())
        iface.call(
            "Set",
            "org.shadowblip.Input.CompositeDevice",
            "InterceptMode",
            QVariant::fromValue(QDBusVariant(mode))
        );
}

void DeviceProfileMain::setCompositeDeviceProfile(uint id, QString path, const QDBusConnection& bus){
    QString idStr = "/org/shadowblip/InputPlumber/CompositeDevice";
    idStr += std::to_string(id);

    QDBusInterface iface(
        "org.shadowblip.InputPlumber",
        idStr,
        "org.shadowblip.Input.CompositeDevice",
        bus
    );

    if (iface.isValid()) iface.call("LoadProfilePath", path);
}
//=======================================