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

struct Size_1400659D0
{
    int nWidth;
    int nHeight;
};

extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590
extern HWND__* g_0000000141EF6E20;   // 0x0000000141EF6E20
extern int g_000000014198C3C0;   // 0x000000014198C3C0
extern int g_000000014198C3C4;   // 0x000000014198C3C4

// Returns the window's client size when the UI is on (or the fallback scale is positive), otherwise the stored size.
// 0x00000001400659D0
Size_1400659D0 sub_00000001400659D0()
{
    union
    {
        tagRECT tRect;
        Size_1400659D0 tSize;
    };
    bool bWindow = g_0000000141EF6910 ? g_0000000141EF6910->bEnabled : g_0000000141EDE590 > 0.0f;
    if (bWindow)
    {
        GetClientRect(g_0000000141EF6E20, &tRect);
        int nHeight = tRect.bottom - tRect.top;
        tSize.nWidth = tRect.right - tRect.left;
        tSize.nHeight = nHeight;
    }
    else
    {
        tSize.nWidth = g_000000014198C3C0;
        tSize.nHeight = g_000000014198C3C4;
    }
    return tSize;
}
