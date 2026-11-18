#include "keyboardmisc.h"
#include "ui_keyboardmisc.h"

KeyboardMisc::KeyboardMisc(PipeLayer::eInputMode inputMode, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::KeyboardMisc)
    , inputMode(inputMode)
{
    ui->setupUi(this);

    this->SetupButtonArray();

    for(int i=0; i< magic_enum::enum_integer(PipeLayer::eKeyboard::SIZE); i++){
        connect(this->buttons[i], &QPushButton::clicked, this, &KeyboardMisc::on_buttonClicked);
    }
}

KeyboardMisc::~KeyboardMisc()
{
    for(int i=0; i< magic_enum::enum_integer(PipeLayer::eKeyboard::SIZE); i++) disconnect(this->buttons[i], &QPushButton::clicked, this, &KeyboardMisc::on_buttonClicked);

    delete ui;
    delete [] buttons;
}

void KeyboardMisc::Reset(){
    for(int i=0; i< magic_enum::enum_integer(PipeLayer::eKeyboard::SIZE); i++){
        if (this->buttons[i] != nullptr) this->buttons[i]->setChecked(false);
    }
}

void KeyboardMisc::setKey(PipeLayer::eKeyboard key, bool checked){
    if (this->buttons[magic_enum::enum_integer(key)] == nullptr) return;
    this->buttons[magic_enum::enum_integer(key)]->setChecked(checked);
}

bool KeyboardMisc::isValid(PipeLayer::eKeyboard key){
    return this->buttons[magic_enum::enum_integer(key)] != nullptr;
}

QVector<PipeLayer::eKeyboard> KeyboardMisc::getKeys(){
    QVector<PipeLayer::eKeyboard> ret;
    for(int i=0; i< magic_enum::enum_integer(PipeLayer::eKeyboard::SIZE); i++){
        if (this->buttons[i] != nullptr){
            if (this->buttons[i]->isChecked()) ret.push_back(magic_enum::enum_value<PipeLayer::eKeyboard>(i));
        }
    }

    return ret;
}

void KeyboardMisc::on_buttonClicked(bool toggle){
    QObject* senderObj = sender();
    if (senderObj == nullptr) return;
    PipeLayer::eKeyboard key = magic_enum::enum_value<PipeLayer::eKeyboard>(senderObj->property("Key").value<int>());

    //emit keyToggled(key, toggle); //emit that the key clicked on was toggled

    if (this->inputMode == PipeLayer::eInputMode::SINGLE){
        if (toggle == true){
            //find the previous key that has been toggled.
            for(int i=0; i< magic_enum::enum_integer(PipeLayer::eKeyboard::SIZE); i++){
                if (this->buttons[i] != nullptr){
                    if (this->buttons[i]->isChecked() != false && i != magic_enum::enum_integer(key)){ //if the key is checked and it isnt the key that was clicked.
                        this->buttons[i]->setChecked(false); //set it to false
                        //emit keyToggled(magic_enum::enum_value<PipeLayer::eKeyboard>(i), false); //emit that it was set to false;
                        break;
                    }
                }
            }
        }
    }

    emit notifyUpdate();
}

void KeyboardMisc::SetupButtonArray(){
    this->buttons = new QPushButton*[magic_enum::enum_integer(PipeLayer::eKeyboard::SIZE)];
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyEsc)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::Key1)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::Key2)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::Key3)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::Key4)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::Key5)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::Key6)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::Key7)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::Key8)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::Key9)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::Key0)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyMinus)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyEqual)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyBackspace)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyTab)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyQ)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyW)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyE)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyR)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyT)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyY)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyU)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyI)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyO)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyP)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyLeftBrace)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyRightBrace)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyEnter)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyLeftCtrl)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyA)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyS)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyD)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyG)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyH)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyJ)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyK)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyL)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeySemicolon)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyApostrophe)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyGrave)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyLeftShift)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyBackslash)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyBrightnessDown)] = this->ui->btnBrightDown;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyBrightnessUp)] = this->ui->btnBrightUp;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyZ)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyX)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyC)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyV)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyB)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyN)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyM)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyComma)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyDot)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeySlash)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyRightShift)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKpAsterisk)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyLeftAlt)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeySpace)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyCapslock)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF1)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF2)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF3)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF4)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF5)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF6)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF7)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF8)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF9)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF10)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyNumlock)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyScrollLock)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKp7)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKp8)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKp9)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKpMinus)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKp4)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKp5)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKp6)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKpPlus)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKp1)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKp2)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKp3)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKp0)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKpDot)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyZenkakuhankaku)] = this->ui->btnZenka;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::Key102nd)] = this->ui->btn102nd;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF11)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF12)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyRo)] = this->ui->btnRo;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKatakana)] = this->ui->btnKata;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyHiragana)] = this->ui->btnHira;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyHenkan)] = this->ui->btnHenkan;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKatakanaHiragana)] = this->ui->btnKataHira;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyMuhenkan)] = this->ui->btnMuhen;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKpJpComma)] = this->ui->btnKpJpComma;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKpEnter)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyRightCtrl)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKpSlash)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeySysrq)] = this->ui->btnSysrq;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyRightAlt)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyHome)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyUp)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyPageUp)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyLeft)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyRight)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyEnd)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyDown)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyPageDown)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyInsert)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyDelete)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyMute)] = this->ui->btnMute;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyVolumeDown)] = this->ui->btnVolDown;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyVolumeUp)] = this->ui->btnVolUp;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyPower)] = this->ui->btnPower;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKpEqual)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyPause)] = this->ui->btnPause;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKpComma)] = this->ui->btnKpComma;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyHanja)] = this->ui->btnHanja;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyYen)] = this->ui->btnYen;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyLeftMeta)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyRightMeta)] = nullptr;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyCompose)] = this->ui->btnCompose;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyStop)] = this->ui->btnStop;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyAgain)] = this->ui->btnAgain;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyProps)] = this->ui->btnProps;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyUndo)] = this->ui->btnUndo;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyFront)] = this->ui->btnFront;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyCopy)] = this->ui->btnCopy;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyOpen)] = this->ui->btnOpen;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyPaste)] = this->ui->btnPaste;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyFind)] = this->ui->btnFind;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyCut)] = this->ui->btnCut;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyHelp)] = this->ui->btnHelp;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyCalc)] = this->ui->btnCalc;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeySleep)] = this->ui->btnSleep;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyWww)] = this->ui->btnWWW;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyBack)] = this->ui->btnBack;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyForward)] = this->ui->btnForward;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyEjectCD)] = this->ui->btnEjectCD;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyNextSong)] = this->ui->btnNextSong;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyPlayPause)] = this->ui->btnPlayPause;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyPreviousSong)] = this->ui->btnPrevSong;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyStopCD)] = this->ui->btnStopCD;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyRefresh)] = this->ui->btnRefresh;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyEdit)] = this->ui->btnEdit;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyScrollUp)] = this->ui->btnScrollUp;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyScrollDown)] = this->ui->btnScrollDown;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKpLeftParen)] = this->ui->btnKpLeftParen;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKpRightParen)] = this->ui->btnKpRightParan;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF13)] = this->ui->btnF13;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF14)] = this->ui->btnF14;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF15)] = this->ui->btnF15;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF16)] = this->ui->btnF16;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF17)] = this->ui->btnF17;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF18)] = this->ui->btnF18;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF19)] = this->ui->btnF19;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF20)] = this->ui->btnF20;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF21)] = this->ui->btnF21;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF22)] = this->ui->btnF22;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF23)] = this->ui->btnF23;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF24)] = this->ui->btnF24;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyProg1)] = this->ui->btnProg1;

    for(int i=0; i< magic_enum::enum_integer(PipeLayer::eKeyboard::SIZE); i++)
        if (this->buttons[i] != nullptr)
            this->buttons[i]->setProperty("Key", i);
}