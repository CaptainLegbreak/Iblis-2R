struct HWND__;
struct tagRECT
{
    int left;
    int top;
    int right;
    int bottom;
};
extern "C" __declspec(dllimport) int GetClientRect(HWND__* hWnd, tagRECT* pRect);

struct UI
{
    char pad0[0xB9];
    bool bEnabled;   // 0xB9
};

struct Size_140060AD0
{
    int nWidth;
    int nHeight;
};

extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328
extern HWND__* g_0000000141E07BB8;   // 0x0000000141E07BB8
extern int g_000000014189D3E0;   // 0x000000014189D3E0
extern int g_000000014189D3E4;   // 0x000000014189D3E4

// Returns the window's client size when the UI is on (or the fallback scale is positive), otherwise the stored size.
// 0x0000000140060AD0
Size_140060AD0 sub_0000000140060AD0()
{
    union
    {
        tagRECT tRect;
        Size_140060AD0 tSize;
    };
    bool bWindow = g_0000000141E076A8 ? g_0000000141E076A8->bEnabled : g_0000000141DEF328 > 0.0f;
    if (bWindow)
    {
        GetClientRect(g_0000000141E07BB8, &tRect);
        int nHeight = tRect.bottom - tRect.top;
        tSize.nWidth = tRect.right - tRect.left;
        tSize.nHeight = nHeight;
    }
    else
    {
        tSize.nWidth = g_000000014189D3E0;
        tSize.nHeight = g_000000014189D3E4;
    }
    return tSize;
}
