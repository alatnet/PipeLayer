#include "profileadddialog.h"
#include "ui_profileadddialog.h"

ProfileAddDialog::ProfileAddDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ProfileAddDialog)
{
    ui->setupUi(this);
}

ProfileAddDialog::~ProfileAddDialog()
{
    delete ui;
}

QString ProfileAddDialog::getFileName(){
    return this->ui->tbxFileName->text();
}

QString ProfileAddDialog::getProfileName(){
    return this->ui->tbxProfileName->text();
}

void ProfileAddDialog::on_buttonBox_accepted() {
    this->status = DialogCode::Accepted;
}
