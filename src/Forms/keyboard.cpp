#include "keyboard.h"
#include "ui_keyboard.h"

#include "../Events/KeyboardEvent.h"

Keyboard::Keyboard(PipeLayer::eInputMode inputMode, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Keyboard)
    , inputMode(inputMode)
{
    ui->setupUi(this);

    this->SetupButtonArray();

    for(int i=0; i< magic_enum::enum_integer(PipeLayer::eKeyboard::SIZE); i++){
        connect(this->buttons[i], &QPushButton::clicked, this, &Keyboard::on_buttonClicked);
    }
}

Keyboard::~Keyboard()
{
    for(int i=0; i< magic_enum::enum_integer(PipeLayer::eKeyboard::SIZE); i++) disconnect(this->buttons[i], &QPushButton::clicked, this, &Keyboard::on_buttonClicked);

    delete ui;
    delete[] this->buttons;
}

void Keyboard::Reset(){
    for(int i=0; i< magic_enum::enum_integer(PipeLayer::eKeyboard::SIZE); i++){
        if (this->buttons[i] != nullptr) this->buttons[i]->setChecked(false);
    }
}

void Keyboard::setKey(PipeLayer::eKeyboard key, bool checked){
    if (this->buttons[magic_enum::enum_integer(key)] == nullptr) return;
    this->buttons[magic_enum::enum_integer(key)]->setChecked(checked);
}

bool Keyboard::isValid(PipeLayer::eKeyboard key){
    return this->buttons[magic_enum::enum_integer(key)] != nullptr;
}

QVector<PipeLayer::eKeyboard> Keyboard::getKeys(){
    QVector<PipeLayer::eKeyboard> ret;
    for(int i=0; i< magic_enum::enum_integer(PipeLayer::eKeyboard::SIZE); i++){
        if (this->buttons[i] != nullptr){
            if (this->buttons[i]->isChecked()) ret.push_back(magic_enum::enum_value<PipeLayer::eKeyboard>(i));
        }
    }

    return ret;
}

void Keyboard::on_buttonClicked(bool toggle){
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

    KeyboardEvent event;

    if (toggle) event.key = key;
    else event.key = PipeLayer::eKeyboard::SIZE;

    emit notifyUpdate(event);
}

void Keyboard::SetupButtonArray(){
    this->buttons = new QPushButton*[magic_enum::enum_integer(PipeLayer::eKeyboard::SIZE)];
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyEsc)] = this->ui->btnESC;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::Key1)] = this->ui->btn1;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::Key2)] = this->ui->btn2;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::Key3)] = this->ui->btn3;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::Key4)] = this->ui->btn4;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::Key5)] = this->ui->btn5;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::Key6)] = this->ui->btn6;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::Key7)] = this->ui->btn7;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::Key8)] = this->ui->btn8;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::Key9)] = this->ui->btn9;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::Key0)] = this->ui->btn0;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyMinus)] = this->ui->btnMinus;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyEqual)] = this->ui->btnEquals;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyBackspace)] = this->ui->btnBksp;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyTab)] = this->ui->btnTab;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyQ)] = this->ui->btnQ;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyW)] = this->ui->btnW;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyE)] = this->ui->btnE;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyR)] = this->ui->btnR;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyT)] = this->ui->btnT;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyY)] = this->ui->btnY;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyU)] = this->ui->btnU;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyI)] = this->ui->btnI;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyO)] = this->ui->btnO;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyP)] = this->ui->btnP;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyLeftBrace)] = this->ui->btnBracketLeft;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyRightBrace)] = this->ui->btnBracketRight;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyEnter)] = this->ui->btnEnter;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyLeftCtrl)] = this->ui->btnLeftCtrl;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyA)] = this->ui->btnA;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyS)] = this->ui->btnS;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyD)] = this->ui->btnD;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF)] = this->ui->btnF;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyG)] = this->ui->btnG;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyH)] = this->ui->btnH;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyJ)] = this->ui->btnJ;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyK)] = this->ui->btnK;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyL)] = this->ui->btnL;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeySemicolon)] = this->ui->btnColon;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyApostrophe)] = this->ui->btnQuote;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyGrave)] = this->ui->btnTild;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyLeftShift)] = this->ui->btnLeftShift;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyBackslash)] = this->ui->btnBackslash;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyBrightnessDown)] = this->ui->btnBrightDown;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyBrightnessUp)] = this->ui->btnBrightUp;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyZ)] = this->ui->btnZ;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyX)] = this->ui->btnX;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyC)] = this->ui->btnC;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyV)] = this->ui->btnV;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyB)] = this->ui->btnB;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyN)] = this->ui->btnN;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyM)] = this->ui->btnM;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyComma)] = this->ui->btnComma;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyDot)] = this->ui->btnPeriod;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeySlash)] = this->ui->btnSlash;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyRightShift)] = this->ui->btnRightShift;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKpAsterisk)] = this->ui->btnKpAsterisk;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyLeftAlt)] = this->ui->btnLeftAlt;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeySpace)] = this->ui->btnSpace;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyCapslock)] = this->ui->btnCapsLock;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF1)] = this->ui->btnF1;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF2)] = this->ui->btnF2;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF3)] = this->ui->btnF3;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF4)] = this->ui->btnF4;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF5)] = this->ui->btnF5;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF6)] = this->ui->btnF6;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF7)] = this->ui->btnF7;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF8)] = this->ui->btnF8;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF9)] = this->ui->btnF9;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF10)] = this->ui->btnF10;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyNumlock)] = this->ui->btnNumLock;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyScrollLock)] = this->ui->btnScrollLock;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKp7)] = this->ui->btnKp7;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKp8)] = this->ui->btnKp8;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKp9)] = this->ui->btnKp9;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKpMinus)] = this->ui->btnKpMinus;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKp4)] = this->ui->btnKp4;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKp5)] = this->ui->btnKp5;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKp6)] = this->ui->btnKp6;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKpPlus)] = this->ui->btnKpPlus;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKp1)] = this->ui->btnKp1;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKp2)] = this->ui->btnKp2;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKp3)] = this->ui->btnKp3;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKp0)] = this->ui->btnKp0;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKpDot)] = this->ui->btnKpPeriod;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyZenkakuhankaku)] = this->ui->btnZenka;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::Key102nd)] = this->ui->btn102nd;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF11)] = this->ui->btnF11;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyF12)] = this->ui->btnF12;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyRo)] = this->ui->btnRo;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKatakana)] = this->ui->btnKata;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyHiragana)] = this->ui->btnHira;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyHenkan)] = this->ui->btnHenkan;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKatakanaHiragana)] = this->ui->btnKataHira;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyMuhenkan)] = this->ui->btnMuhen;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKpJpComma)] = this->ui->btnKpJpComma;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKpEnter)] = this->ui->btnKpEnter;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyRightCtrl)] = this->ui->btnRightCtrl;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKpSlash)] = this->ui->btnKpBackslash;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeySysrq)] = this->ui->btnSysrq;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyRightAlt)] = this->ui->btnRightAlt;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyHome)] = this->ui->btnHome;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyUp)] = this->ui->btnUp;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyPageUp)] = this->ui->btnPageUp;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyLeft)] = this->ui->btnLeft;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyRight)] = this->ui->btnRight;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyEnd)] = this->ui->btnEnd;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyDown)] = this->ui->btnDown;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyPageDown)] = this->ui->btnPageDown;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyInsert)] = this->ui->btnInsert;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyDelete)] = this->ui->btnDelete;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyMute)] = this->ui->btnMute;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyVolumeDown)] = this->ui->btnVolDown;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyVolumeUp)] = this->ui->btnVolUp;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyPower)] = this->ui->btnPower;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKpEqual)] = this->ui->btnKpMinus;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyPause)] = this->ui->btnBreak;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyKpComma)] = this->ui->btnKpComma;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyHanja)] = this->ui->btnHanja;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyYen)] = this->ui->btnYen;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyLeftMeta)] = this->ui->btnLeftMeta;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyRightMeta)] = this->ui->btnRightMeta;
    this->buttons[magic_enum::enum_integer(PipeLayer::eKeyboard::KeyCompose)] = this->ui->btnMenu;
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