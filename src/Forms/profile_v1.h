#ifndef PROFILE_V1_H
#define PROFILE_V1_H

#include <QWidget>
#include <QCheckBox>

#include "mappingui_v1.h"

//#include "../DeviceProfileV1.h"
#include "../Profiles/ProfileBase.h"
#include "../Profiles/ProfileV1.h"

namespace Ui {
class Profile_v1;
}

class Profile_v1 : public QWidget
{
    Q_OBJECT

public:
    explicit Profile_v1(QWidget *parent = nullptr);
    ~Profile_v1();

public:
    void reset();
    //void load(PipeLayer::Device::Profile::V1 *profile);
    void load(ProfileBase *profile);

private slots:
    void onTbxProfileNameTextChanged(const QString &arg1);
    void onTbxProfileDescriptionTextChanged(const QString &arg1);
    void on_targetDevices_clicked(bool toggle);

signals:
    void profileNameChanged(QString name);

private:
    void SetupCheckboxes();

private:
    Ui::Profile_v1 *ui;

    MappingUI_V1 *mapping;

    ProfileV1 *profile;

    QCheckBox **checkboxes;
};

#endif // PROFILE_V1_H
