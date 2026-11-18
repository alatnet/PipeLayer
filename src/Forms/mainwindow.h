#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

//#include "profile_v1.h"

//#include "../DeviceProfileV1.h"
//#include "../Profiles/ProfileBase.h"
#include "profilemain.h"
#include "deviceprofilemain.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_refreshProfiles();

private:
    void RefreshProfiles();
    void RefreshDevices();
    void RefreshCapabilityMaps();

private:
    Ui::MainWindow *ui;
    ProfileMain* profileUI;
    DeviceProfileMain* deviceProfileUI;
    //Profile_v1 *profileUI;

private:
    //ProfileBase* currProfile;
};
#endif // MAINWINDOW_H
