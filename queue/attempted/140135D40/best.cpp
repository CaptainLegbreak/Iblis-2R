#include <math.h>

extern char g_0000000141E99E90[]; // 0x0000000141E99E90
void sub_0000000140135760(); // 0x0000000140135760
void sub_00000001415222E0(); // 0x00000001415222E0
extern "C" int atexit(void (*)());
struct Init_140135D40
{
    Init_140135D40()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct Vector2_1401362E0 { float x, y; };

// One controller's state in the input table (0x1C8 bytes each).
struct Pad_140135D40
{
    char pad00[0x20];
    float fLeftX;                   // 0x20
    float fLeftY;                   // 0x24
    float fRightX;                  // 0x28
    float fRightY;                  // 0x2C
    char pad30[0x98 - 0x30];
    bool bLeftUsed;                 // 0x98
    char pad99[0xC8 - 0x99];
    bool bRightUsed;                // 0xC8
    char padC9[0xF8 - 0xC9];
    bool bDirectionUsed;            // 0xF8
    char padF9[0x1C8 - 0xF9];
};

struct Input_1401362E0
{
    Vector2_1401362E0 GetDirection(unsigned int nPlayer);   // 0x00000001401362E0
    void MarkUsedSticks(unsigned int nPlayer);
};

inline bool Pushed_140135D40(float x, float y)
{
    return fabsf(x) >= 0.5f || fabsf(y) >= 0.5f;
}

// Marks which of the player's sticks and directions were pushed at least halfway.
// 0x0000000140135D40
void Input_1401362E0::MarkUsedSticks(unsigned int nPlayer)
{
    static Init_140135D40 s_tInit;
    Pad_140135D40* pPad = &reinterpret_cast<Pad_140135D40*>(g_0000000141E99E90)[nPlayer];
    if (Pushed_140135D40(pPad->fLeftX, pPad->fLeftY))
        pPad->bLeftUsed = true;
    if (Pushed_140135D40(pPad->fRightX, pPad->fRightY))
        pPad->bRightUsed = true;
    Vector2_1401362E0 tDirection = GetDirection(nPlayer);
    if (Pushed_140135D40(tDirection.x, tDirection.y))
        pPad->bDirectionUsed = true;
}
