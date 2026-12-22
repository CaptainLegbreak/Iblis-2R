extern "C" float atanf(float);

struct UI
{
    char unk0x00[0xB9];
    bool bEnabled;                          // 0xB9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590

struct Camera_1405F9FB0
{
    char aPad000[0x12C];
    float fValue;   // 0x12C
};

struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30
Camera_1405F9FB0* sub_0000000140872F80();   // 0x0000000140872F80

struct Point_14019F480
{
    int nX;
    int nY;
};
Point_14019F480 sub_0000000140522AD0(Point_14019F480 tPoint, float fScale);   // 0x0000000140522AD0
// iblis: differs the callee takes the point by value and returns the scaled one, which this caller reads

struct Rect_14019F3A0
{
    int nX;
    int nY;
    int nWidth;
    int nHeight;
};

inline bool SpriteMode_14019F480()
{
    if (g_0000000141EF6910)
        return g_0000000141EF6910->bEnabled;
    return g_0000000141EDE590 > 0.0f;
}

// The camera value over the view's field of view in degrees (2 * atan(0.03)).
inline float Zoom_14019F480()
{
    sub_000000014085BA30();
    float fHalfAngle = atanf(0.03f);
    Camera_1405F9FB0* pCamera = sub_0000000140872F80();
    float fDegrees = (fHalfAngle + fHalfAngle) * 180.0f / 3.14159274f;
    return pCamera->fValue / fDegrees;
}

inline Point_14019F480 Center_14019F480(int nX, int nY, int nWidth, int nHeight)
{
    return { nX + nWidth / 2, nY + nHeight / 2 };
}

// Moves a rectangle so that its center sits where the zoomed view shows it; nothing to do in sprite mode.
// 0x000000014019F480
void sub_000000014019F480(Rect_14019F3A0* pRect)
{
    if (SpriteMode_14019F480())
        return;
    int nX = pRect->nX, nY = pRect->nY, nWidth = pRect->nWidth, nHeight = pRect->nHeight;
    float fZoom = 1.0f / Zoom_14019F480();
    Point_14019F480 tMoved = sub_0000000140522AD0(Center_14019F480(nX, nY, nWidth, nHeight), fZoom);
    pRect->nX = tMoved.nX - pRect->nWidth / 2;
    pRect->nY = tMoved.nY - pRect->nHeight / 2;
}
