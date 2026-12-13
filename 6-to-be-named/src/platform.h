#ifndef UNITY_BUILD
#include <base.h>

#endif

#pragma once
// Anything that both the platform and game layers need to "see" goes in this file

/*
***************************************************************************************************************************
BELOW ARE PORTIONS OF THE INTERFACE THE PLATFORM LAYER NEEDS TO IMPLEMENT
***************************************************************************************************************************
*/

typedef enum {
    LLOG_NONE = 0,
    LLOG_DEBUG,
    LLOG_INFO,
    LLOG_WARN,
    LLOG_ERROR,
    LLOG_COUNT,
    LLOG_FATAL,
} LogLevel;

#define PlatformLogDef(name) void(name)(LogLevel level, const char* fmt, ...)
LCORE PlatformLogDef(PlatformLog);
typedef PlatformLogDef(PlatformLogFunc);

// This basically follows the window vkey assignments.
// https://learn.microsoft.com/en-us/windows/win32/inputdev/virtual-key-codes
// As a reminder, I can essentially use the windows virtual keycodes in place of these lkeys.
// TODO: I should probably just get rid of these lkeys tbh and just use the windows keycodes
typedef enum {
    LKEY_NONE = 0,
    LKEY_LBUTTON = 0x01,     // Left mouse button
    LKEY_RBUTTON = 0x02,     // Right mouse button
    LKEY_CANCEL = 0x03,      // Control-break processing
    LKEY_MBUTTON = 0x04,     // Middle mouse button
    LKEY_XBUTTON1 = 0x05,    // X1 mouse button
    LKEY_XBUTTON2 = 0x06,    // X2 mouse button
    LKEY_BACK = 0x08,        // Backspace key
    LKEY_TAB = 0x09,         // Tab key
    LKEY_CLEAR = 0x0C,       // Clear key
    LKEY_ENTER = 0x0D,       // Enter key. *changed from RETURN to ENTER
    LKEY_SHIFT = 0x10,       // Shift key
    LKEY_CONTROL = 0x11,     // Ctrl key
    LKEY_MENU = 0x12,        // Alt key
    LKEY_PAUSE = 0x13,       // Pause key
    LKEY_CAPITAL = 0x14,     // Caps lock key
    LKEY_KANA = 0x15,        // IME Kana mode
    LKEY_HANGUL = 0x15,      // IME Hangul mode
    LKEY_IME_ON = 0x16,      // IME On
    LKEY_JUNJA = 0x17,       // IME Junja mode
    LKEY_FINAL = 0x18,       // IME final mode
    LKEY_HANJA = 0x19,       // IME Hanja mode
    LKEY_KANJI = 0x19,       // IME Kanji mode
    LKEY_IME_OFF = 0x1A,     // IME Off
    LKEY_ESCAPE = 0x1B,      // Esc key
    LKEY_CONVERT = 0x1C,     // IME convert
    LKEY_NONCONVERT = 0x1D,  // IME nonconvert
    LKEY_ACCEPT = 0x1E,      // IME accept
    LKEY_MODECHANGE = 0x1F,  // IME mode change request
    LKEY_SPACE = 0x20,       // Spacebar
    LKEY_PRIOR = 0x21,       // Page up
    LKEY_NEXT = 0x22,        // Page down
    LKEY_END = 0x23,         // End
    LKEY_HOME = 0x24,        // Home
    LKEY_LEFT = 0x25,        // Left arrow
    LKEY_UP = 0x26,          // Up arrow
    LKEY_RIGHT = 0x27,       // Right arrow
    LKEY_DOWN = 0x28,        // Down arrow
    LKEY_SELECT = 0x29,      // Select
    LKEY_PRINT = 0x2A,       // Print
    LKEY_EXECUTE = 0x2B,     // Execute
    LKEY_SNAPSHOT = 0x2C,    // Print screen
    LKEY_INSERT = 0x2D,      // Insert
    LKEY_DELETE = 0x2E,      // Delete
    LKEY_HELP = 0x2F,        // Help
    LKEY_0 = 0x30,           // 0 key
    LKEY_1 = 0x31,           // 1 key
    LKEY_2 = 0x32,           // 2 key
    LKEY_3 = 0x33,           // 3 key
    LKEY_4 = 0x34,           // 4 key
    LKEY_5 = 0x35,           // 5 key
    LKEY_6 = 0x36,           // 6 key
    LKEY_7 = 0x37,           // 7 key
    LKEY_8 = 0x38,           // 8 key
    LKEY_9 = 0x39,           // 9 key
    LKEY_A = 0x41,
    LKEY_B = 0x42,
    LKEY_C = 0x43,
    LKEY_D = 0x44,
    LKEY_E = 0x45,
    LKEY_F = 0x46,
    LKEY_G = 0x47,
    LKEY_H = 0x48,
    LKEY_I = 0x49,
    LKEY_J = 0x4A,
    LKEY_K = 0x4B,
    LKEY_L = 0x4C,
    LKEY_M = 0x4D,
    LKEY_N = 0x4E,
    LKEY_O = 0x4F,
    LKEY_P = 0x50,
    LKEY_Q = 0x51,
    LKEY_R = 0x52,
    LKEY_S = 0x53,
    LKEY_T = 0x54,
    LKEY_U = 0x55,
    LKEY_V = 0x56,
    LKEY_W = 0x57,
    LKEY_X = 0x58,
    LKEY_Y = 0x59,
    LKEY_Z = 0x5A,
    LKEY_LWIN = 0x5B,
    LKEY_RWIN = 0x5C,
    LKEY_APPS = 0x5D,
    LKEY_SLEEP = 0x5F,
    LKEY_NUMPAD0 = 0x60,
    LKEY_NUMPAD1 = 0x61,
    LKEY_NUMPAD2 = 0x62,
    LKEY_NUMPAD3 = 0x63,
    LKEY_NUMPAD4 = 0x64,
    LKEY_NUMPAD5 = 0x65,
    LKEY_NUMPAD6 = 0x66,
    LKEY_NUMPAD7 = 0x67,
    LKEY_NUMPAD8 = 0x68,
    LKEY_NUMPAD9 = 0x69,
    LKEY_MULTIPLY = 0x6A,
    LKEY_ADD = 0x6B,
    LKEY_SEPARATOR = 0x6C,
    LKEY_SUBTRACT = 0x6D,
    LKEY_DECIMAL = 0x6E,
    LKEY_DIVIDE = 0x6F,
    LKEY_F1 = 0x70,
    LKEY_F2 = 0x71,
    LKEY_F3 = 0x72,
    LKEY_F4 = 0x73,
    LKEY_F5 = 0x74,
    LKEY_F6 = 0x75,
    LKEY_F7 = 0x76,
    LKEY_F8 = 0x77,
    LKEY_F9 = 0x78,
    LKEY_F10 = 0x79,
    LKEY_F11 = 0x7A,
    LKEY_F12 = 0x7B,
    LKEY_F13 = 0x7C,
    LKEY_F14 = 0x7D,
    LKEY_F15 = 0x7E,
    LKEY_F16 = 0x7F,
    LKEY_F17 = 0x80,
    LKEY_F18 = 0x81,
    LKEY_F19 = 0x82,
    LKEY_F20 = 0x83,
    LKEY_F21 = 0x84,
    LKEY_F22 = 0x85,
    LKEY_F23 = 0x86,
    LKEY_F24 = 0x87,
    LKEY_NUMLOCK = 0x90,
    LKEY_SCROLL = 0x91,
    LKEY_LSHIFT = 0xA0,
    LKEY_RSHIFT = 0xA1,
    LKEY_LCONTROL = 0xA2,  // left control
    LKEY_RCONTROL = 0xA3,  // right control
    LKEY_LMENU = 0xA4,
    LKEY_RMENU = 0xA5,
    LKEY_BROWSER_BACK = 0xA6,
    LKEY_BROWSER_FORWARD = 0xA7,
    LKEY_BROWSER_REFRESH = 0xA8,
    LKEY_BROWSER_STOP = 0xA9,
    LKEY_BROWSER_SEARCH = 0xAA,
    LKEY_BROWSER_FAVORITES = 0xAB,
    LKEY_BROWSER_HOME = 0xAC,
    LKEY_VOLUME_MUTE = 0xAD,
    LKEY_VOLUME_DOWN = 0xAE,
    LKEY_VOLUME_UP = 0xAF,
    LKEY_MEDIA_NEXT_TRACK = 0xB0,
    LKEY_MEDIA_PREV_TRACK = 0xB1,
    LKEY_MEDIA_STOP = 0xB2,
    LKEY_MEDIA_PLAY_PAUSE = 0xB3,
    LKEY_LAUNCH_MAIL = 0xB4,
    LKEY_LAUNCH_MEDIA_SELECT = 0xB5,
    LKEY_LAUNCH_APP1 = 0xB6,
    LKEY_LAUNCH_APP2 = 0xB7,
    LKEY_OEM_1 = 0xBA,
    LKEY_OEM_PLUS = 0xBB,
    LKEY_OEM_COMMA = 0xBC,
    LKEY_OEM_MINUS = 0xBD,
    LKEY_OEM_PERIOD = 0xBE,
    LKEY_OEM_2 = 0xBF,
    LKEY_OEM_3 = 0xC0,
    LKEY_OEM_4 = 0xDB,
    LKEY_OEM_5 = 0xDC,
    LKEY_OEM_6 = 0xDD,
    LKEY_OEM_7 = 0xDE,
    LKEY_OEM_8 = 0xDF,
    LKEY_OEM_102 = 0xE2,
    LKEY_PROCESSKEY = 0xE5,
    LKEY_PACKET = 0xE7,
    LKEY_ATTN = 0xF6,
    LKEY_CRSEL = 0xF7,
    LKEY_EXSEL = 0xF8,
    LKEY_EREOF = 0xF9,
    LKEY_PLAY = 0xFA,
    LKEY_ZOOM = 0xFB,
    LKEY_NONAME = 0xFC,
    LKEY_PA1 = 0xFD,
    LKEY_OEM_CLEAR = 0xFE,
    LKEY_COUNT,
} LKey;

typedef struct {
    i32 half_transitions;  // number of half transitions made this frame (up -> down is 1)
    bool ended_down;       // ended down this frame.
} PlatformButtonState;

typedef struct {
    // Where the virtualized cursor is in screen space. Mostly used for determing if we clicked a UI element.
    // The coordinates are guaranteed to be integer coordinates, no floating portion.
    // NOTE: We assume that 0, 0 is the bottom left
    Vec2 cursor_pos_screen;

    PlatformButtonState buttons[LKEY_COUNT];
} PlatformControllerState;

// 0 is keyboard + mouse, rest are controllers
#define MAX_CONTROLLERS 5

typedef struct {
    PlatformControllerState controllers[MAX_CONTROLLERS];
} PlatformInput;

// TODO: Do we really need this? maybe can remove.
#define PlatformScreendWidthDef(name) u32(name)(void)
PlatformScreendWidthDef(PlatformScreenWidth);
typedef PlatformScreendWidthDef(PlatformScreenWidthFunc);

#define PlatformScreendHeightDef(name) u32(name)(void)
PlatformScreendHeightDef(PlatformScreenHeight);
typedef PlatformScreendHeightDef(PlatformScreenHeightFunc);

#define PlatformInitDef(name) void(name)(u32 width, u32 height, u32 target_fps)
LCORE PlatformInitDef(PlatformInit);
typedef PlatformInitDef(PlatformInitFunc);

typedef u32 SoundId;

const SoundId NULLSOUND = 0;

typedef enum {
    SF_NONE = 0,
    SF_PLAY_INFINITE = 1 << 0,
} SoundFlag;

typedef struct {
    SoundFlag flags;
    u32 limit;
    // how much to pitch up or down the sound. Its a multiplier. e.g. 2.0 is twice as fast (e.g. one octage up). 0.5 is
    // half as fast (e.g. one octave down).
    // NOTE: for the moment, this also changes the speed which is maybe less desirable. We should consider a pitch shift
    // effect (XAPO).
    f32 pitch;
} SoundParams;

static const SoundParams SOUND_PARAMS_ZERO = {.flags = 0, .limit = 0, .pitch = 1.0f};

#define SoundParamsZero() SOUND_PARAMS_ZERO

#define PlatformInitAudioDef(name) void(name)(byte * buffer, isize cap)
PlatformInitAudioDef(PlatformInitAudio);
typedef PlatformInitAudioDef(PlatformInitAudioFunc);

#define PlatformClearSoundsDef(name) void(name)(void)
PlatformClearSoundsDef(PlatformClearSounds);
typedef PlatformClearSoundsDef(PlatformClearSoundsFunc);

// Can load canonical wav files: http://soundfile.sapp.org/doc/WaveFormat/
#define PlatformLoadSoundDef(name) SoundId(name)(const char* filename)
PlatformLoadSoundDef(PlatformLoadSound);
typedef PlatformLoadSoundDef(PlatformLoadSoundFunc);

// limit = 0, means no limit
#define PlatformPlaySoundProDef(name) void(name)(SoundId id, SoundParams params)
PlatformPlaySoundProDef(PlatformPlaySoundPro);
typedef PlatformPlaySoundProDef(PlatformPlaySoundProFunc);

// Skipped because body fully defined in header.
static void PlatformPlaySound(SoundId id, SoundFlag flags) {
    PlatformPlaySoundPro(id, (SoundParams){.flags = flags, .limit = 0, .pitch = 1.0f});
}

#define PlatformSoundCountPlayingDef(name) u32(name)(SoundId id)
PlatformSoundCountPlayingDef(PlatformSoundCountPlaying);
typedef PlatformSoundCountPlayingDef(PlatformSoundCountPlayingFunc);

#define PlatformStopSoundDef(name) void(name)(SoundId id)
PlatformStopSoundDef(PlatformStopSound);
typedef PlatformStopSoundDef(PlatformStopSoundFunc);

// Read all contents of :filename: into a byte buffer allocated on :perm:. The buffer
// will have length and capacity equal to the lenght of the file (no null terminator at end).
#define PlatformReadFileBytesDef(name) ByteBuffer(name)(Arena * perm, const char* filename)
PlatformReadFileBytesDef(PlatformReadFileBytes);
typedef PlatformReadFileBytesDef(PlatformReadFileBytesFunc);

typedef struct {
    // General
    PlatformLogFunc* Log;
    PlatformInitFunc* Init;
    PlatformScreenWidthFunc* ScreenWidth;
    PlatformScreenHeightFunc* ScreenHeight;

    // Audio
    PlatformInitAudioFunc* InitAudio;
    PlatformClearSoundsFunc* ClearSounds;
    PlatformLoadSoundFunc* LoadSound;
    PlatformPlaySoundProFunc* PlaySoundPro;
    PlatformSoundCountPlayingFunc* SoundCountPlaying;
    PlatformStopSoundFunc* StopSound;

    // File I/O
    PlatformReadFileBytesFunc* ReadFileBytes;
} PlatformApi;

/*
***************************************************************************************************************************
BELOW IS PORTIONS OF THE INTERFACE THE GAME LAYER NEEDS TO IMPLEMENT
***************************************************************************************************************************
*/

typedef struct {
    PlatformApi platform;

    bool game_is_initialized;
    byte* game_memory;
    isize game_memory_size;
} GameMemory;

typedef struct {
    bool down;
    // True if button ended up this frame and was down the last frame.
    // TODO: I'm not sure I can rely on this or if this is a good idea. Basically since we have decoupled the game
    // simulation updates from the renderer this will be true for multiple simulation ticks (but only for one GameTick).
    // Luckily I don't seem to use this too much really.
    bool pressed;
} GameButtonState;

typedef enum {
    GB_ACTION_UP = 0,
    GB_ACTION_DOWN,
    GB_ACTION_LEFT,
    GB_ACTION_RIGHT,
    GB_LEFT_SHOULDER,
    GB_RIGHT_SHOULDER,
    GB_QUIT,
    GB_COUNT,
} GameButtonType;

typedef struct {
    // The idea behind this is to virtualize a game controller. Instead of the game checking was the physical button A
    // pressed or was the physical Key WASD pressed, check was the "bottom button on the controller" pressed. The
    // platform layer then just fills out this struct and passes it to the game. This does mean that we only support a
    // limited number of actions in the game, but we can just keep filling this out (e.g. imagine the question " was the
    // Debug Menu Start button pressed").

    // This should be normalized between [-1, 1]
    Vec2 left_stick;

    // Where the virtualized cursor is in screen space. Mostly used for determing if we clicked a UI element.
    // The coordinates are guaranteed to be integer coordinates, no floating portion.
    // NOTE: We assume that 0, 0 is the bottom left
    Vec2 cursor_pos;
    // Where the virtualized cursor is (this could be the mouse or a cursor controlled by the controller)
    // Ideally this is in game space.
    Vec2 cursor_pos_world;

    union {
        GameButtonState buttons[GB_COUNT];
        struct {
            GameButtonState action_up;
            GameButtonState action_down;
            GameButtonState action_left;
            GameButtonState action_right;
            GameButtonState left_shoulder;
            GameButtonState right_shoulder;
            GameButtonState action_quit;
        };
    };

    // Dpad essentially on our virtual keyboard.
    union {
        GameButtonState moves[4];
        struct {
            GameButtonState move_up;
            GameButtonState move_down;
            GameButtonState move_left;
            GameButtonState move_right;
        };
    };
} GameControllerState;

typedef struct {
    GameControllerState controllers[MAX_CONTROLLERS];
} GameInput;

#define GetController(input, idx) (&(input)->controllers[(idx)])

void GameMapInput(PlatformInput* platform_input, GameInput* game_input);

bool GameShouldQuit(GameInput* game_input);

void GameInit();

void GameTick(GameMemory* memory, GameInput* input, f64 dt);

Vec2 GameScreenToWorld2D(Vec2 pos_screen);

LCORE i32 GameGetUpdateTicksThisFrame();
