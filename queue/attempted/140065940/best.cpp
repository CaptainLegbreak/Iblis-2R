struct Rect_140065940 { int nLeft; int nTop; int nRight; int nBottom; };
struct Window_140065940;
extern Window_140065940* g_0000000141EF6E20;   // 0x0000000141EF6E20
struct UI_140065940 { char aUnk00[0xB9]; bool bEnabled; };
extern UI_140065940* g_0000000141EF6910;   // 0x0000000141EF6910
// iblis: differs this caller reads only the enabled flag
extern float g_0000000141EDE590;   // 0x0000000141EDE590
extern int g_000000014198C3C4;   // 0x000000014198C3C4
int GetRect_140065940(Window_140065940* hWnd, Rect_140065940* pRect);
// 0x0000000140065940
int sub_0000000140065940()
{
    bool bActive = g_0000000141EF6910 ? g_0000000141EF6910->bEnabled : g_0000000141EDE590 > 0.0f;
    if (!bActive)
        return g_000000014198C3C4;
    Rect_140065940 tRect;
    GetRect_140065940(g_0000000141EF6E20, &tRect);
    return tRect.nBottom - tRect.nTop;
}
