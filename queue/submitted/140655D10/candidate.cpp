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
extern HWND__* g_0000000141EF6E20;   // 0x0000000141EF6E20

struct Size_1405E9A20
{
    int nWidth;                                        // +0x00
    int nHeight;                                       // +0x04
};

struct UI
{
    char _unk0x00[0xB9];
    bool bEnabled;                                     // +0xB9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590
extern int g_00000001419F525C;   // 0x00000001419F525C

inline bool SpriteMode_140655D10()
{
    if (g_0000000141EF6910)
        return g_0000000141EF6910->bEnabled;
    return g_0000000141EDE590 > 0.0f;
}

// The mode in a struct of its own, which gives the original's register for it.
struct ModeBox_140655D10
{
    int nMode;                                         // +0x00
};

inline Size_1405E9A20 GetClassicSize_140655D10()
{
    Size_1405E9A20 tSize = {};
    ModeBox_140655D10 tMode;
    tMode.nMode = g_00000001419F525C;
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
// 0x0000000140655D10
Size_1405E9A20 sub_0000000140655D10()
{
    tagRECT tRect;
    GetClientRect(g_0000000141EF6E20, &tRect);
    const Size_1405E9A20 tWindow = { tRect.right - tRect.left, tRect.bottom - tRect.top };
    Size_1405E9A20 tSize = tWindow;
    tSize.nWidth = tSize.nWidth < 1280 ? 1280 : tSize.nWidth;
    tSize.nHeight = tSize.nHeight < 720 ? 720 : tSize.nHeight;
    if (!SpriteMode_140655D10())
    {
        const Size_1405E9A20 tClassic = GetClassicSize_140655D10();
        tSize.nWidth = tClassic.nWidth;
        tSize.nHeight = tClassic.nHeight;
    }
    return tSize;
}
