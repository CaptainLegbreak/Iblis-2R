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
    int nWidth;
    int nHeight;
};
Size_1405E9A20 sub_0000000140655D10();   // 0x0000000140655D10

struct UI
{
    char unk0x00[0x30];
    UI* pParent;                            // 0x30
    char unk0x38[0x48];
    float fScale;                           // 0x80
    char unk0x84[0xB9 - 0x84];
    bool bEnabled;                          // 0xB9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590
static float sub_0000000140189160(UI* pNode);

// The node's own scale times those of its parents.
// 0x0000000140189160
static __declspec(noinline) float sub_0000000140189160(UI* pNode)
{
    return (pNode->pParent ? sub_0000000140189160(pNode->pParent) : 1.0f) * pNode->fScale;
}

inline float GetScale_14015EE90(UI* pNode)
{
    if (pNode)
        return (pNode->pParent ? sub_0000000140189160(pNode->pParent) : 1.0f) * pNode->fScale;
    return 1.0f;
}

inline bool SpriteMode_14015EE90()
{
    if (g_0000000141EF6910)
        return g_0000000141EF6910->bEnabled;
    return g_0000000141EDE590 > 0.0f;
}

// The scale of the interface: the root node's in sprite mode, otherwise the window's height over the layout's.
// 0x000000014015EE90
float sub_000000014015EE90()
{
    if (SpriteMode_14015EE90())
        return GetScale_14015EE90(g_0000000141EF6910);
    tagRECT tRect;
    GetClientRect(g_0000000141EF6E20, &tRect);
    float fHeight = (float)(tRect.bottom - tRect.top);
    return fHeight / sub_0000000140655D10().nHeight;
}
