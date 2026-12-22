#include <math.h>

extern char g_0000000141F892A0[]; // 0x0000000141F892A0
void sub_00000001401619A0(); // 0x00000001401619A0
void sub_00000001415B0A60(); // 0x00000001415B0A60
extern "C" int atexit(void (*)());
struct Init_140161F80
{
    Init_140161F80()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

struct Vector2_140162570 { float x, y; };

// One controller's state in the input table (0x1C8 bytes each).
struct Pad_140161F80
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

struct Input_140162570
{
    Vector2_140162570 GetDirection(unsigned int nPlayer);   // 0x0000000140162570
    void MarkUsedSticks(unsigned int nPlayer);
};

inline bool Pushed_140161F80(float x, float y)
{
    return fabsf(x) >= 0.5f || fabsf(y) >= 0.5f;
}

// Marks which of the player's sticks and directions were pushed at least halfway.
// 0x0000000140161F80
void Input_140162570::MarkUsedSticks(unsigned int nPlayer)
{
    static Init_140161F80 s_tInit;
    Pad_140161F80* pPad = &reinterpret_cast<Pad_140161F80*>(g_0000000141F892A0)[nPlayer];
    if (Pushed_140161F80(pPad->fLeftX, pPad->fLeftY))
        pPad->bLeftUsed = true;
    if (Pushed_140161F80(pPad->fRightX, pPad->fRightY))
        pPad->bRightUsed = true;
    Vector2_140162570 tDirection = GetDirection(nPlayer);
    if (Pushed_140161F80(tDirection.x, tDirection.y))
        pPad->bDirectionUsed = true;
}
