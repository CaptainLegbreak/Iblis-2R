#include <intrin.h>
struct UI {char unknown00[0xB8];bool pending,bEnabled;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern float g_0000000141DEF328; // 0x0000000141DEF328
struct Direction_1405FC1C0 {int nCount;char padding[252];};
extern const Direction_1405FC1C0 g_00000001415CBD10[]; // 0x00000001415CBD10
struct FirstSprite_1405FC1C0 {char padding[0xC0];int nHeight;char gapC4[12];int nWidth;};
struct SecondSprite_1405FC1C0 {char padding[0x10];unsigned int nMask;int nFrame;unsigned int aOffsets[1];};
struct Frame_1405FC1C0 {unsigned int unknown;int nWidth,nHeight;};
inline bool SpriteMode_1405FC1C0() {if(g_0000000141E076A8)return g_0000000141E076A8->bEnabled;return g_0000000141DEF328>0.0f;}
// non-original: the scan's result slot starts at zero (the original stores it before the bsf).
inline unsigned int FirstBitOrdinal_1405F4570(unsigned int mask) {if(mask){unsigned long index=0;_BitScanForward(&index,mask);return index+1;}return 0;}

struct Size_1405F4570
{
    int nWidth;
    int nHeight;
    Size_1405F4570() : nWidth(0), nHeight(0) {}
    Size_1405F4570(int fW, int h) : nWidth(fW), nHeight(h) {}
};


// The callees' verified bodies, so the compiler knows which registers they leave alone (LTCG knew).
namespace
{
struct SpriteHolder_1405F4570
{
    FirstSprite_1405FC1C0* pFirst;
    SecondSprite_1405FC1C0* pSecond;

    Size_1405F4570 GetFrameSize(int nDirection) const;
};

// The size of one direction's frame: the HD sprite's own size, or the SD sprite's frame for that direction.
// 0x00000001405F4570
__declspec(noinline) Size_1405F4570 SpriteHolder_1405F4570::GetFrameSize(int nDirection) const
{
    Size_1405F4570 tSize;
    if (SpriteMode_1405FC1C0())
    {
        if (pFirst)
            tSize = Size_1405F4570(pFirst->nWidth, pFirst->nHeight);
    }
    else if (pSecond)
    {
        unsigned int index = FirstBitOrdinal_1405F4570(pSecond->nMask);
        int frame = g_00000001415CBD10[index].nCount * pSecond->nFrame + nDirection;
        unsigned int offset = pSecond->aOffsets[frame];
        const Frame_1405FC1C0* p = (const Frame_1405FC1C0*)((const char*)pSecond + offset);
        tSize = Size_1405F4570(p->nWidth, p->nHeight);
    }
    return tSize;
}


// A number from 0 to 7 that names how strongly a sprite covers what is behind it.
// 0x0000000140668D60
__declspec(noinline) int sub_0000000140668D60(float fValue, int nMode)
{
    switch (nMode)
    {
    case 0:
        if (0.0f > fValue)
            return 5;
        if (0.375f > fValue)
            return 0;
        if (0.625f > fValue)
            return 1;
        if (0.875f > fValue)
            return 2;
        return 5;
    case 1:
        return 3;
    case 2:
        return 4;
    }
    return 5;
}
}

struct Vector4
{
    float x, y, z, fW;
    Vector4(float fX, float fY, float fZ, float fW) : x(fX), y(fY), z(fZ), fW(fW) {}
};
struct IntRect
{
    int x, y, fW, h;
    IntRect(int nX, int nY, int nW, int nH) : x(nX), y(nY), fW(nW), h(nH) {}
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
struct Point_1405F4080
{
    int nX, nY;
};
struct Request_1400F55C0
{
    int nKind;                              // 0x00
    int n04;                                // 0x04
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    SecondSprite_1405FC1C0* p40;            // 0x40
    int nDirections;                        // 0x48
    int n4C;                                // 0x4C
    void* p50;                              // 0x50
    int nUnit;                                // 0x58
    int n5C;                                // 0x5C
};
struct ClipRect_1405F4080
{
    int nLeft, nRight, nTop, nBottom;
};
// noalias: the link had these four bodies and knew that they keep none of the addresses passed here
__declspec(noalias) void sub_000000014057AF60(FirstSprite_1405FC1C0* pSprite, const Point_1405F4080* pPos, float fScale, const SpriteParams* pParams);   // 0x000000014057AF60
int sub_0000000140668CC0(int nC0, int nC1, int nC2);   // 0x0000000140668CC0
__declspec(noalias) void sub_00000001404B84B0(Request_1400F55C0* pRequest, int nX, int nY, unsigned int nUnused, int nDrawMode, void* pPalette);   // 0x00000001404B84B0
__declspec(noalias) void sub_00000001404B8670(Request_1400F55C0* pRequest, int nX, int nY, unsigned int nUnused, int nDrawMode, int nColor);   // 0x00000001404B8670
// iblis: differs types of this unit
__declspec(noalias) void sub_00000001404B88C0(Request_1400F55C0* pRequest, int nX, int nY, const ClipRect_1405F4080* pClip, int nDrawMode);   // 0x00000001404B88C0

static inline int DrawModeOf(const SpriteParams* pParams) { return sub_0000000140668D60(pParams->f10, pParams->n14); }

// The palette's nearest colour to the tint, or none when the tint is white.
static inline int ColorOf(const SpriteParams* pParams)
{
    if (pParams->tColor.x == 1.0f && pParams->tColor.y == 1.0f && pParams->tColor.z == 1.0f)
        return 0;
    const Vector4 tColor = pParams->tColor;
    return sub_0000000140668CC0((int)(tColor.x * 255.0f), (int)(tColor.y * 255.0f), (int)(tColor.z * 255.0f));
}

// Draws a sprite: the HD one by its own path, the old one tinted, clipped or plain.
// safebuffers, non-original: the link knew that the drawing function stays inside the clip rectangle passed to it, our compiler
// would guard the rectangle with a cookie.
// 0x00000001405F4080
__declspec(safebuffers) void sub_00000001405F4080(SpriteHolder_1405F4570* pSprite, const Point_1405F4080* pPos, const SpriteParams* pParams, float fScale)
{
    if (SpriteMode_1405FC1C0())
    {
        if (pSprite->pFirst)
            sub_000000014057AF60(pSprite->pFirst, pPos, fScale, pParams);
        return;
    }
    if (!pSprite->pSecond)
        return;
    Request_1400F55C0 tRequest = {};
    tRequest.nKind = pParams->nFrame;
    tRequest.nDirections = pSprite->pSecond->nMask;
    tRequest.p40 = pSprite->pSecond;
    tRequest.nUnit = 0;
    const int nHeight = pParams->b1C ? 0 : pSprite->GetFrameSize(0).nHeight;
    if (pParams->tClip.x != 0 || pParams->tClip.y != 0 || pParams->tClip.fW != 0 || pParams->tClip.h != 0)
    {
        ClipRect_1405F4080 tClip;
        tClip.nLeft = pParams->tClip.x;
        tClip.nRight = pParams->tClip.x + pParams->tClip.fW;
        tClip.nTop = pParams->tClip.y;
        tClip.nBottom = pParams->tClip.y + pParams->tClip.h;
        sub_00000001404B88C0(&tRequest, pPos->nX, pPos->nY + nHeight, &tClip, DrawModeOf(pParams));
        return;
    }
    const int nColor = ColorOf(pParams);
    if (nColor == 0)
        sub_00000001404B84B0(&tRequest, pPos->nX, pPos->nY + nHeight, 0xFFFFFFFFu, DrawModeOf(pParams), nullptr);
    else
        sub_00000001404B8670(&tRequest, pPos->nX, pPos->nY + nHeight, 0, DrawModeOf(pParams), nColor);
}
