struct HWND__;
struct HICON__;
struct tagPOINT { long x; long y; };
extern "C" __declspec(dllimport) int __stdcall GetSystemMetrics(int nIndex);
extern "C" __declspec(dllimport) long long GetWindowLongPtrW(HWND__* hWnd, int nIndex);
extern "C" __declspec(dllimport) int __stdcall GetCursorPos(tagPOINT* pPoint);
extern "C" __declspec(dllimport) long long __stdcall SendMessageW(HWND__* hWnd, unsigned int nMsg, unsigned long long wParam, long long lParam);
extern "C" __declspec(dllimport) HICON__* __stdcall SetCursor(HICON__* hCursor);

struct CursorSet_140B3BFF0
{
    HICON__** pCursors;                     // 0x00
    unsigned long long nFrames;            // 0x08
};
extern CursorSet_140B3BFF0* g_0000000141D64510;   // 0x0000000141D64510

// The window object kept in GWLP_USERDATA.
struct Window_140B3BE70
{
    char pad00[0xA8];
    CursorSet_140B3BFF0* pCursors;        // 0xA8
    unsigned long long nCursor;             // 0xB0
    char padB8[5];
    bool bCustomCursor;                     // 0xBD
};
void sub_0000000140B3BE70(HWND__* hWnd, bool bCustomCursor);   // 0x0000000140B3BE70
void sub_0000000140B3BFF0(void* hWnd, CursorSet_140B3BFF0* pCursorSet, unsigned int nTime);   // 0x0000000140B3BFF0
bool sub_00000001400A62C0(bool bFlag);   // 0x00000001400A62C0

struct Vector4
{
    float x, y, z, w;
    Vector4(float fX, float fY, float fZ, float fW) : x(fX), y(fY), z(fZ), w(fW) {}
};
struct IntRect
{
    int x, y, w, h;
    IntRect(int nX, int nY, int nW, int nH) : x(nX), y(nY), w(nW), h(nH) {}
};
struct Extents
{
    float f00, f04, f08, f0C, f10, f14;
    Extents() : f00(0.0f), f04(0.0f), f08(0.0f), f0C(0.0f), f10(0.0f), f14(0.0f) {}
};
struct Block60 { float f[6]; };
// How a sprite is drawn.
struct alignas(16) SpriteParams
{
    Vector4 tColor;                         // 0x00
    float f10;                              // 0x10
    int n14;                                // 0x14
    int nFrame;                             // 0x18
    bool b1C;                               // 0x1C
    bool b1D;                               // 0x1D
    bool b1E;                               // 0x1E
    IntRect tClip;                          // 0x20
    Extents t30;                            // 0x30
    float f48, f4C, f50, f54;               // 0x48
    bool b58;                               // 0x58
    float f5C;                              // 0x5C
    Block60 t60;                            // 0x60
    float f78, f7C, f80, f84, f88, f8C, f90, f94, f98, f9C, fA0;
    SpriteParams() : tColor(1.0f, 1.0f, 1.0f, 0.0f), f10(1.0f), n14(0), nFrame(0), b1C(false), b1D(false), b1E(false), tClip(0, 0, 0, 0),
        f48(0.0f), f4C(0.0f), f50(0.0f), f54(0.0f), b58(false), f5C(0.0f), t60(), f78(0.0f), f7C(0.0f), f80(0.0f), f84(0.0f), f88(0.0f), f8C(0.0f),
        f90(0.0f), f94(0.0f), f98(0.0f), f9C(0.0f), fA0(0.0f) {}
};
struct PairVector_140115F50
{
    float x, y;
};
struct Widget_140154A50
{
    char unk0x00[0x30];
    Widget_140154A50* pParent;              // 0x30
    char unk0x38[0x48];
    float fScale;                           // 0x80
    char unk0x84[0xB9 - 0x84];
    bool bRenderToHD;                       // 0xB9
};
// 0x0000000140154A50
static __declspec(noinline) float sub_0000000140154A50(Widget_140154A50* pNode)
{
    return (pNode->pParent ? sub_0000000140154A50(pNode->pParent) : 1.0f) * pNode->fScale;
}
inline float GetScale(Widget_140154A50* pNode) { return (pNode->pParent ? sub_0000000140154A50(pNode->pParent) : 1.0f) * pNode->fScale; }
extern Widget_140154A50* g_0000000141E076A8;   // 0x0000000141E076A8
// iblis: differs the parameters the caller really passes, and types of this unit
inline float UI_GetScale() { return g_0000000141E076A8 ? GetScale(g_0000000141E076A8) : 1.0f; }

struct Sheet
{
    char unk0x00[0xCC];
    int nFrames;                            // 0xCC
};
struct Cel
{
    char unk0x00[0x14];
    int nFrames;                            // 0x14
};
struct CursorSprite
{
    Sheet* pSheet;                          // 0x00
    Cel* pCel;                              // 0x08
    void* p10;
};
void sub_00000001405F4080(CursorSprite* pSprite, PairVector_140115F50* pPos, SpriteParams* pParams, float fScale);   // 0x00000001405F4080

struct CursorMode
{
    int nSprite;                            // 0x00
    int n04;
    float fSpeed;                           // 0x08
    CursorSet_140B3BFF0* pCursors;          // 0x10
};
extern CursorSprite g_00000001418FACC8[];   // 0x00000001418FACC8
// iblis: differs the parameters the caller really passes, and types of this unit
extern CursorMode g_00000001418FAD80[10];   // 0x00000001418FAD80
// iblis: differs the parameters the caller really passes, and types of this unit
extern CursorSet_140B3BFF0* g_0000000141DEBB40[10];   // 0x0000000141DEBB40
// iblis: differs the parameters the caller really passes, and types of this unit
extern int g_0000000141DEBBA8;   // 0x0000000141DEBBA8
extern int g_0000000141DEBBAC;   // 0x0000000141DEBBAC
extern HWND__* g_0000000141E07BB8;   // 0x0000000141E07BB8
// Switches the window between its own cursor set and the default one.
__forceinline void SetCustomCursor(HWND__* hWindow, bool bCustomCursor)
{
    ((Window_140B3BE70*)GetWindowLongPtrW(hWindow, -21))->bCustomCursor = bCustomCursor;
    tagPOINT tPoint;
    if (GetCursorPos(&tPoint))
    {
        long long lParam = (long long)(unsigned int)((unsigned short)tPoint.x | ((unsigned int)(unsigned short)tPoint.y << 16));
        if (SendMessageW(hWindow, 0x84, 0, lParam) == 1)
        {
            Window_140B3BE70* pWindow = (Window_140B3BE70*)GetWindowLongPtrW(hWindow, -21);
            HICON__** pCursor;
            CursorSet_140B3BFF0* pTable = pWindow->pCursors;
            if (pWindow->bCustomCursor)
                pCursor = &pTable->pCursors[pWindow->nCursor % pTable->nFrames];
            else
                pCursor = g_0000000141D64510->pCursors;
            SetCursor(*pCursor);
        }
    }
}

// Draws the item cursor: through the system when it can, otherwise as a sprite.
// 0x0000000140135280
void sub_0000000140135280(PairVector_140115F50 tPos)
{
    int nFrame = g_0000000141DEBBAC;
    HWND__* hWnd = g_0000000141E07BB8;
    if (GetSystemMetrics(19) && !sub_00000001400A62C0(false))
    {
        sub_0000000140B3BE70(hWnd, true);
        Window_140B3BE70* pWindow = (Window_140B3BE70*)GetWindowLongPtrW(hWnd, -21);
        CursorSet_140B3BFF0* pCursors = g_0000000141DEBB40[nFrame];
        if (pWindow->pCursors != pCursors)
            sub_0000000140B3BFF0(hWnd, pCursors, 0);
    }
    else
    {
        SetCustomCursor(hWnd, false);
        SpriteParams tParams;
        CursorSprite* pSprite = &g_00000001418FACC8[g_00000001418FAD80[g_0000000141DEBBA8].nSprite];
        tParams.nFrame = nFrame;
        sub_00000001405F4080(pSprite, &tPos, &tParams, UI_GetScale());
    }
}
