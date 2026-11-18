#ifndef DEVICEPROFILEMAIN_H
#define DEVICEPROFILEMAIN_H

#include <QWidget>
#include <QVector>
#include <QPair>
#include <optional>
#include <QDBusConnection>

namespace Ui {
class DeviceProfileMain;
}

class DeviceProfileMain : public QWidget
{
    Q_OBJECT

public:
    explicit DeviceProfileMain(QWidget *parent = nullptr);
    ~DeviceProfileMain();

public:
    void Reset();
    void RefreshProfiles(QVector<QPair<QString, QString>> Profiles);

signals:
    void updateStatusBar(QString message, int timeout=0);
    void clearStatusBar();

private slots:
    void on_btn_RefreshDevices_clicked();
    void on_tbl_ActiveProfiles_cellClicked(int row, int column);
    void on_btn_ApplyDeviceSettings_clicked();

public:
    bool RefreshCompositeDevices();

private:
    std::optional<QVariantMap> getCompositeDeviceInfo(uint id, const QDBusConnection& bus = QDBusConnection::systemBus());
    void setCompositeDeviceInterceptMode(uint id, uint mode, const QDBusConnection& bus = QDBusConnection::systemBus());
    void setCompositeDeviceProfile(uint id, QString path, const QDBusConnection& bus = QDBusConnection::systemBus());

private:
    Ui::DeviceProfileMain *ui;
};

#endif // DEVICEPROFILEMAIN_H
