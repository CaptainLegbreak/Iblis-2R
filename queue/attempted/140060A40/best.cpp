struct Rect_140060A40 { int nLeft; int nTop; int nRight; int nBottom; };
struct Window_140060A40;
extern Window_140060A40* g_0000000141E07BB8;   // 0x0000000141E07BB8
struct UI_140060A40 { char aUnk00[0xB9]; bool bEnabled; };
extern UI_140060A40* g_0000000141E076A8;   // 0x0000000141E076A8
// iblis: differs this caller reads only the enabled flag
extern float g_0000000141DEF328;   // 0x0000000141DEF328
extern int g_000000014189D3E4;   // 0x000000014189D3E4
int GetRect_140060A40(Window_140060A40* hWnd, Rect_140060A40* pRect);
// 0x0000000140060A40
int sub_0000000140060A40()
{
    bool bActive = g_0000000141E076A8 ? g_0000000141E076A8->bEnabled : g_0000000141DEF328 > 0.0f;
    if (!bActive)
        return g_000000014189D3E4;
    Rect_140060A40 tRect;
    GetRect_140060A40(g_0000000141E07BB8, &tRect);
    return tRect.nBottom - tRect.nTop;
}
