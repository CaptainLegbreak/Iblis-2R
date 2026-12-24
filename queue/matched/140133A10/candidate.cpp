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
    int nWidth;
    int nHeight;
};
Size_14057AE80 sub_00000001405E63E0();   // 0x00000001405E63E0

struct UI
{
    char unk0x00[0x30];
    UI* pParent;                            // 0x30
    char unk0x38[0x48];
    float fScale;                           // 0x80
    char unk0x84[0xB9 - 0x84];
    bool bEnabled;                          // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328
static float sub_0000000140154A50(UI* pNode);

// The node's own scale times those of its parents.
// 0x0000000140154A50
static __declspec(noinline) float sub_0000000140154A50(UI* pNode)
{
    return (pNode->pParent ? sub_0000000140154A50(pNode->pParent) : 1.0f) * pNode->fScale;
}

inline float GetScale_140133A10(UI* pNode)
{
    if (pNode)
        return (pNode->pParent ? sub_0000000140154A50(pNode->pParent) : 1.0f) * pNode->fScale;
    return 1.0f;
}

inline bool SpriteMode_140133A10()
{
    if (g_0000000141E076A8)
        return g_0000000141E076A8->bEnabled;
    return g_0000000141DEF328 > 0.0f;
}

// The scale of the interface: the root node's in sprite mode, otherwise the window's height over the layout's.
// 0x0000000140133A10
float sub_0000000140133A10()
{
    if (SpriteMode_140133A10())
        return GetScale_140133A10(g_0000000141E076A8);
    tagRECT tRect;
    GetClientRect(g_0000000141E07BB8, &tRect);
    float fHeight = (float)(tRect.bottom - tRect.top);
    return fHeight / sub_00000001405E63E0().nHeight;
}
