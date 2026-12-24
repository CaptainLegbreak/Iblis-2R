#include "D2Assert.h"

struct HWND__;
struct tagRECT
{
    int left;
    int top;
    int right;
    int bottom;
};
extern "C" __declspec(dllimport) int __stdcall GetClientRect(HWND__* hWnd, tagRECT* pRect);
extern HWND__* g_0000000141E07BB8;   // 0x0000000141E07BB8

struct Size_14057AE80
{
    int nWidth;                                        // +0x00
    int nHeight;                                       // +0x04
};

struct UI
{
    char _unk0x00[0xB9];
    bool bEnabled;                                     // +0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328
extern int g_000000014190A1C4;   // 0x000000014190A1C4

inline bool SpriteMode_1405E63E0()
{
    if (g_0000000141E076A8)
        return g_0000000141E076A8->bEnabled;
    return g_0000000141DEF328 > 0.0f;
}

// The mode in a struct of its own, which gives the original's register for it.
struct ModeBox_1405E63E0
{
    int nMode;                                         // +0x00
};

inline Size_14057AE80 GetClassicSize_1405E63E0()
{
    Size_14057AE80 tSize = {};
    ModeBox_1405E63E0 tMode;
    tMode.nMode = g_000000014190A1C4;
    if (tMode.nMode == -1)
        goto Bad;
    switch (tMode.nMode)
    {
    case 0:
        tSize.nWidth = 640;
        tSize.nHeight = 480;
        break;
    case 1:
        tSize.nWidth = 800;
        tSize.nHeight = 600;
        break;
    default:
    Bad:
        D2_ASSERT(false);
    }
    return tSize;
}

// The size the interface is laid out at: the window's, but at least 1280 by 720; in classic graphics that of the
// chosen resolution.
// 0x00000001405E63E0
Size_14057AE80 sub_00000001405E63E0()
{
    tagRECT tRect;
    GetClientRect(g_0000000141E07BB8, &tRect);
    const Size_14057AE80 tWindow = { tRect.right - tRect.left, tRect.bottom - tRect.top };
    Size_14057AE80 tSize = tWindow;
    tSize.nWidth = tSize.nWidth < 1280 ? 1280 : tSize.nWidth;
    tSize.nHeight = tSize.nHeight < 720 ? 720 : tSize.nHeight;
    if (!SpriteMode_1405E63E0())
    {
        const Size_14057AE80 tClassic = GetClassicSize_1405E63E0();
        tSize.nWidth = tClassic.nWidth;
        tSize.nHeight = tClassic.nHeight;
    }
    return tSize;
}
