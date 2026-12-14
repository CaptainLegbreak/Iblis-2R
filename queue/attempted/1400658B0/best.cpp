struct Rect_1400658B0 { int nLeft; int nTop; int nRight; int nBottom; };
struct Window_1400658B0;
extern Window_1400658B0* g_0000000141EF6E20;   // 0x0000000141EF6E20
struct UI_1400658B0 { char aUnk00[0xB9]; bool bEnabled; };
extern UI_1400658B0* g_0000000141EF6910;   // 0x0000000141EF6910
// iblis: differs this caller reads only the enabled flag
extern float g_0000000141EDE590;   // 0x0000000141EDE590
extern int g_000000014198C3C0;   // 0x000000014198C3C0
int GetRect_1400658B0(Window_1400658B0* hWnd, Rect_1400658B0* pRect);
// 0x00000001400658B0
int sub_00000001400658B0()
{
    bool bActive = g_0000000141EF6910 ? g_0000000141EF6910->bEnabled : g_0000000141EDE590 > 0.0f;
    if (!bActive)
        return g_000000014198C3C0;
    Rect_1400658B0 tRect;
    GetRect_1400658B0(g_0000000141EF6E20, &tRect);
    return tRect.nRight - tRect.nLeft;
}
