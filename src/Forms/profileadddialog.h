#ifndef PROFILEADDDIALOG_H
#define PROFILEADDDIALOG_H

#include <QDialog>

namespace Ui {
class ProfileAddDialog;
}

class ProfileAddDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ProfileAddDialog(QWidget *parent = nullptr);
    ~ProfileAddDialog();

public:
    DialogCode getStatus() { return this->status; }
    QString getFileName();
    QString getProfileName();

private slots:
    void on_buttonBox_accepted();

private:
    Ui::ProfileAddDialog *ui;

private:
    DialogCode status = DialogCode::Rejected;
};

#endif // PROFILEADDDIALOG_H
