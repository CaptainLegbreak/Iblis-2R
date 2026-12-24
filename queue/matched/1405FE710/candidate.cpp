// iblis: std:c++17
struct Color_1405FE710
{
    float r, g, b, a;
};
struct Point_1405FE710
{
    int x;
    int y;
    Point_1405FE710() : x(0), y(0) {}
    Point_1405FE710(int nX, int nY) : x(nX), y(nY) {}
    Point_1405FE710(const Point_1405FE710& t) : x(t.x), y(t.y) {}
    Point_1405FE710& operator=(const Point_1405FE710& t) { x = t.x; y = t.y; return *this; }
    Point_1405FE710 operator+(const Point_1405FE710& t) const { Point_1405FE710 r(*this); r.x += t.x; r.y += t.y; return r; }
    Point_1405FE710& operator+=(const Point_1405FE710& t) { x += t.x; y += t.y; return *this; }
};
struct Control
{
    char unk0x000[0x610];
    int nCurrentFrame;                      // 0x610
    float fAlpha;                           // 0x614
    char unk0x618[4];
    Color_1405FE710 tColor;                 // 0x61C
    char unk0x62C[0xBC];
    int nFrame;                             // 0x6E8
    int nPressedFrame;                      // 0x6EC
    int nHoveredFrame;                      // 0x6F0
    int nDisabledFrame;                     // 0x6F4
    Color_1405FE710 tNormalTint;            // 0x6F8
    Color_1405FE710 tDisabledTint;          // 0x708
    char unk0x718[0x70];
    Point_1405FE710 tTextPosition;          // 0x788
    char unk0x790[0x1B8];
    Point_1405FE710 tPressedOffset;         // 0x948
    Point_1405FE710 tTextOffset;            // 0x950
    char unk0x958[0x68];
    Point_1405FE710 tTextShift;             // 0x9C0
};

inline void SetTextPosition(Control* pControl, Point_1405FE710 tPosition)
{
    pControl->tTextPosition = pControl->tTextShift + tPosition;
}

// Shows a control as disabled: its frame and tint, or the normal ones where it has none of its own, and its text in place.
// 0x00000001405FE710
void sub_00000001405FE710(Control* pControl)
{
    int nFrame;
    if (pControl->nDisabledFrame >= 0)
    {
        nFrame = pControl->nDisabledFrame;
        pControl->nCurrentFrame = nFrame;
    }
    else
    {
        nFrame = pControl->nFrame;
        pControl->nCurrentFrame = nFrame;
    }
    pControl->tColor = pControl->nDisabledFrame >= 0 ? pControl->tDisabledTint : pControl->tNormalTint;
    if (pControl->nDisabledFrame >= 0)
        pControl->fAlpha = pControl->tDisabledTint.a;
    else
        pControl->fAlpha = pControl->tNormalTint.a;
    if (nFrame == pControl->nPressedFrame)
        SetTextPosition(pControl, pControl->tTextOffset + pControl->tPressedOffset);
    else
        SetTextPosition(pControl, pControl->tTextOffset);
}
