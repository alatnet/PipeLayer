#ifndef ENUMS_H
#define ENUMS_H

#include <magic_enum/magic_enum.hpp>

namespace PipeLayer {
    enum class eKeyboard {
        KeyEsc,
        Key1,
        Key2,
        Key3,
        Key4,
        Key5,
        Key6,
        Key7,
        Key8,
        Key9,
        Key0,
        KeyMinus,
        KeyEqual,
        KeyBackspace,
        KeyTab,
        KeyQ,
        KeyW,
        KeyE,
        KeyR,
        KeyT,
        KeyY,
        KeyU,
        KeyI,
        KeyO,
        KeyP,
        KeyLeftBrace,
        KeyRightBrace,
        KeyEnter,
        KeyLeftCtrl,
        KeyA,
        KeyS,
        KeyD,
        KeyF,
        KeyG,
        KeyH,
        KeyJ,
        KeyK,
        KeyL,
        KeySemicolon,
        KeyApostrophe,
        KeyGrave,
        KeyLeftShift,
        KeyBackslash,
        KeyBrightnessDown,
        KeyBrightnessUp,
        KeyZ,
        KeyX,
        KeyC,
        KeyV,
        KeyB,
        KeyN,
        KeyM,
        KeyComma,
        KeyDot,
        KeySlash,
        KeyRightShift,
        KeyKpAsterisk,
        KeyLeftAlt,
        KeySpace,
        KeyCapslock,
        KeyF1,
        KeyF2,
        KeyF3,
        KeyF4,
        KeyF5,
        KeyF6,
        KeyF7,
        KeyF8,
        KeyF9,
        KeyF10,
        KeyNumlock,
        KeyScrollLock,
        KeyKp7,
        KeyKp8,
        KeyKp9,
        KeyKpMinus,
        KeyKp4,
        KeyKp5,
        KeyKp6,
        KeyKpPlus,
        KeyKp1,
        KeyKp2,
        KeyKp3,
        KeyKp0,
        KeyKpDot,
        KeyZenkakuhankaku,
        Key102nd,
        KeyF11,
        KeyF12,
        KeyRo,
        KeyKatakana,
        KeyHiragana,
        KeyHenkan,
        KeyKatakanaHiragana,
        KeyMuhenkan,
        KeyKpJpComma,
        KeyKpEnter,
        KeyRightCtrl,
        KeyKpSlash,
        KeySysrq,
        KeyRightAlt,
        KeyHome,
        KeyUp,
        KeyPageUp,
        KeyLeft,
        KeyRight,
        KeyEnd,
        KeyDown,
        KeyPageDown,
        KeyInsert,
        KeyDelete,
        KeyMute,
        KeyVolumeDown,
        KeyVolumeUp,
        KeyPower,
        KeyKpEqual,
        KeyPause,
        KeyKpComma,
        KeyHanja,
        KeyYen,
        KeyLeftMeta,
        KeyRightMeta,
        KeyCompose,
        KeyStop,
        KeyAgain,
        KeyProps,
        KeyUndo,
        KeyFront,
        KeyCopy,
        KeyOpen,
        KeyPaste,
        KeyFind,
        KeyCut,
        KeyHelp,
        KeyCalc,
        KeySleep,
        KeyWww,
        KeyBack,
        KeyForward,
        KeyEjectCD,
        KeyNextSong,
        KeyPlayPause,
        KeyPreviousSong,
        KeyStopCD,
        KeyRefresh,
        KeyEdit,
        KeyScrollUp,
        KeyScrollDown,
        KeyKpLeftParen,
        KeyKpRightParen,
        KeyF13,
        KeyF14,
        KeyF15,
        KeyF16,
        KeyF17,
        KeyF18,
        KeyF19,
        KeyF20,
        KeyF21,
        KeyF22,
        KeyF23,
        KeyF24,
        KeyProg1,
        SIZE
    };

    enum class eMouseButton {
        Left,
        Right,
        Middle,
        WheelUp,
        WheelDown,
        WheelLeft,
        WheelRight,
        Extra1,
        Extra2,
        SIZE
    };

    enum class eMouseMotion {
        horizontal,
        vertical,
        left,
        right,
        up,
        down,
        SIZE
    };

    enum class eTouchpadButton {
        LeftPad,
        RightPad,
        CenterPad,
        SIZE
    };

    enum class eTouch {
        Touch,
        Press,
        SIZE
    };

    enum class eTouchMotion {
        left,
        right,
        top,
        bottom,
        top_left,
        top_right,
        bottom_left,
        bottom_right,
        SIZE
    };

    enum class eGamepadButton {
        South,
        East,
        North,
        West,
        Start,
        Select,
        Guide,
        QuickAccess,
        QuickAccess2,
        Keyboard,
        Screenshot,
        DPadUp,
        DPadDown,
        DPadLeft,
        DPadRight,
        LeftBumper,
        LeftTop,
        LeftTrigger,
        LeftPaddle1,
        LeftPaddle2,
        LeftPaddle3,
        LeftStick,
        LeftStickTouch,
        LeftTouchpadTouch,
        LeftTouchpadPress,
        RightBumper,
        RightTop,
        RightTrigger,
        RightPaddle1,
        RightPaddle2,
        RightPaddle3,
        RightStick,
        RightStickTouch,
        RightTouchpadTouch,
        RightTouchpadPress,
        SIZE
    };

    enum class eGamepadGyro {
        Gyro1,
        Gyro2,
        Gyro3,
        SIZE
    };

    enum class eGamepadGyroDirection {
        positive,
        negative,
        SIZE
    };

    enum class eGamepadGyroAxis {
        pitch,
        roll,
        yaw,
        SIZE
    };

    enum class eGamepadTrigger {
        LeftTrigger,
        LeftTouchpadForce,
        LeftStickForce,
        RightTrigger,
        RightTouchpadForce,
        RightStickForce,
        SIZE
    };

    enum class eGamepadAxis {
        LeftStick,
        RightStick,
        Hat0,
        Hat1,
        Hat2,
        Hat3,
        SIZE
    };

    enum class eGamepadAxisDirection {
        horizontal,
        vertical,
        left,
        right,
        up,
        down,
        SIZE
    };

    enum class eGamepadDial {
        LeftStickDial,
        RightStickDial,
        SIZE
    };

    enum class eGamepadDialDirection {
        clockwise,
        counter_clockwise,
        SIZE
    };

    enum class eTargetDevices {
        deck,
        deck_uhid,
        ds5,
        ds5_edge,
        gamepad,
        hori_steam,
        keyboard,
        mouse,
        touchpad,
        touchscreen,
        xb360,
        xbox_elite,
        xbox_series,
        SIZE
    };

    enum class eTargetDevicesBits {
        deck = 1 << 0,
        deck_uhid = 1 << 1,
        ds5 = 1 << 2,
        ds5_edge = 1 << 3,
        gamepad = 1 << 4,
        hori_steam = 1 << 5,
        keyboard = 1 << 6,
        mouse = 1 << 7,
        touchpad = 1 << 8,
        touchscreen = 1 << 9,
        xb360 = 1 << 10,
        xbox_elite = 1 << 11,
        xbox_series = 1 << 12
    };

    enum class eInputMode{
        SINGLE, //Emits 2 keys, one that the user clicked and the previous key that was selected.
        MULTI //Emits keys that were toggled.
    };
}

namespace magic_enum {
    template <>
    struct customize::enum_range<PipeLayer::eKeyboard>{
        static constexpr int min = 0;
        static constexpr int max = 163;
    };
}
#endif // ENUMS_H
