struct Color_1406754C0
{
    float r, g, b, a;
    Color_1406754C0(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}
};

struct Point { int x, y; };
struct Widget;
Point* PositionPhysical_140D096B0(Widget*, Point*);   // 0x0000000140667CC0

struct D2UIWidgetStrc;
Point* sub_00000001401891A0(const D2UIWidgetStrc* pWidget, Point* pSize);   // 0x00000001401891A0
// iblis: differs the member's size result, seen through its hidden result pointer, as the image reads it

struct Game_140683CB0;
extern Game_140683CB0* g_0000000141EF6968;   // 0x0000000141EF6968

struct Widget_1406754C0;
void sub_00000001406754C0(Widget_1406754C0* pWidget);   // 0x00000001406754C0
int sub_00000001400658B0(); // 0x1400658B0
int sub_0000000140065940(); // 0x140065940
void sub_00000001405276D0(int nX, int nY, int nWidth, int nHeight, const Color_1406754C0* pColor);   // 0x00000001405276D0

// Dims the screen around the game widget at 0x141EF6968 (four half-transparent black bands: above, left, right and
// below it), then draws as the base widget does.
// 0x00000001406879E0
void sub_00000001406879E0(Widget_1406754C0* pThis)
{
    if (Game_140683CB0* pGame = g_0000000141EF6968)
    {
        Point tPosScratch;
        Point tPos = *PositionPhysical_140D096B0((Widget*)pGame, &tPosScratch);
        Point tSizeScratch;
        Point tSize = *sub_00000001401891A0((const D2UIWidgetStrc*)pGame, &tSizeScratch);
        Color_1406754C0 tColor(0.0f, 0.0f, 0.0f, 0.5f);
        sub_00000001405276D0(0, 0, sub_00000001400658B0(), tPos.y, &tColor);
        sub_00000001405276D0(0, tPos.y, tPos.x, tPos.y + tSize.y, &tColor);
        sub_00000001405276D0(tPos.x + tSize.x, tPos.y, sub_00000001400658B0(), tPos.y + tSize.y, &tColor);
        sub_00000001405276D0(0, tPos.y + tSize.y, sub_00000001400658B0(), sub_0000000140065940(), &tColor);
    }
    sub_00000001406754C0(pThis);
}
