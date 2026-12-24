struct Rect_1400609B0 { int nLeft; int nTop; int nRight; int nBottom; };
struct Window_1400609B0;
extern Window_1400609B0* g_0000000141E07BB8;   // 0x0000000141E07BB8
struct UI_1400609B0 { char aUnk00[0xB9]; bool bEnabled; };
extern UI_1400609B0* g_0000000141E076A8;   // 0x0000000141E076A8
// iblis: differs this caller reads only the enabled flag
extern float g_0000000141DEF328;   // 0x0000000141DEF328
extern int g_000000014189D3E0;   // 0x000000014189D3E0
int GetRect_1400609B0(Window_1400609B0* hWnd, Rect_1400609B0* pRect);
// 0x00000001400609B0
int sub_00000001400609B0()
{
    bool bActive = g_0000000141E076A8 ? g_0000000141E076A8->bEnabled : g_0000000141DEF328 > 0.0f;
    if (!bActive)
        return g_000000014189D3E0;
    Rect_1400609B0 tRect;
    GetRect_1400609B0(g_0000000141E07BB8, &tRect);
    return tRect.nRight - tRect.nLeft;
}
