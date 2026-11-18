#ifndef PROFILEMAIN_H
#define PROFILEMAIN_H

#include <QWidget>
#include <QVector>
#include <QPair>

#include "profile_v1.h"
#include "../Profiles/ProfileBase.h"

namespace Ui {
class ProfileMain;
}

class ProfileMain : public QWidget
{
    Q_OBJECT

public:
    explicit ProfileMain(QWidget *parent = nullptr);
    ~ProfileMain();

public:
    void Reset();
    void RefreshProfiles(QVector<QPair<QString, QString>> Profiles);

signals:
    void refreshProfiles();

private slots:
    void on_cbxProfilesYAML_currentIndexChanged(int index);
    void on_profileNameChanged(QString name);

    void on_btnAddProfile_clicked();

    void on_btnRemoveProfile_clicked();

    void on_btnSaveProfile_clicked();

private:
    Ui::ProfileMain *ui;
    Profile_v1 *profileUI;

private:
    ProfileBase* currProfile;
};

#endif // PROFILEMAIN_H
