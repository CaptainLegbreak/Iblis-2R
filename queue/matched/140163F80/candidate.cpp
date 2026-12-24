extern "C" float atanf(float);

struct UI
{
    char unk0x00[0xB9];
    bool bEnabled;                          // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328

struct Camera_14058B180
{
    char aPad000[0x12C];
    float fValue;   // 0x12C
};

struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
Camera_14058B180* sub_0000000140801D40();   // 0x0000000140801D40

struct Point_140163F80
{
    int nX;
    int nY;
};
Point_140163F80 sub_00000001404B4200(Point_140163F80 tPoint, float fScale);   // 0x00000001404B4200
// iblis: differs the callee takes the point by value and returns the scaled one, which this caller reads

struct Rect_140163EA0
{
    int nX;
    int nY;
    int nWidth;
    int nHeight;
};

inline bool SpriteMode_140163F80()
{
    if (g_0000000141E076A8)
        return g_0000000141E076A8->bEnabled;
    return g_0000000141DEF328 > 0.0f;
}

// The camera value over the view's field of view in degrees (2 * atan(0.03)).
inline float Zoom_140163F80()
{
    sub_00000001407EA880();
    float fHalfAngle = atanf(0.03f);
    Camera_14058B180* pCamera = sub_0000000140801D40();
    float fDegrees = (fHalfAngle + fHalfAngle) * 180.0f / 3.14159274f;
    return pCamera->fValue / fDegrees;
}

inline Point_140163F80 Center_140163F80(int nX, int nY, int nWidth, int nHeight)
{
    return { nX + nWidth / 2, nY + nHeight / 2 };
}

// Moves a rectangle so that its center sits where the zoomed view shows it; nothing to do in sprite mode.
// 0x0000000140163F80
void sub_0000000140163F80(Rect_140163EA0* pRect)
{
    if (SpriteMode_140163F80())
        return;
    int nX = pRect->nX, nY = pRect->nY, nWidth = pRect->nWidth, nHeight = pRect->nHeight;
    float fZoom = 1.0f / Zoom_140163F80();
    Point_140163F80 tMoved = sub_00000001404B4200(Center_140163F80(nX, nY, nWidth, nHeight), fZoom);
    pRect->nX = tMoved.nX - pRect->nWidth / 2;
    pRect->nY = tMoved.nY - pRect->nHeight / 2;
}
