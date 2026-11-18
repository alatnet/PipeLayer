#include "Forms/mainwindow.h"

#include <QApplication>
#include <QLocale>
#include <QTranslator>

//#include <iostream>

//#include "Profiles/ProfileV1.h"

int main(int argc, char *argv[])
{
    // ProfileV1 profile;
    // //YAML::Node data = YAML::LoadFile("/usr/share/inputplumber/profiles/fcs_test.yaml");
    // YAML::Node data = YAML::LoadFile("/usr/share/inputplumber/profiles/mouse_keyboard_wasd.yaml");
    // //YAML::Node data = YAML::LoadFile("/usr/share/inputplumber/profiles/test.yaml");
    // profile.deserialize(data);

    // YAML::Node testOut = profile.serialize();

    // YAML::Emitter out;
    // out << testOut;

    // std::cout<<out.c_str()<<std::endl;

    QApplication a(argc, argv);

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "PipeLayer_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            a.installTranslator(&translator);
            break;
        }
    }
    MainWindow w;
    w.show();
    return QApplication::exec();
}

//https://doc.qt.io/qt-6/qtdbus-index.html
