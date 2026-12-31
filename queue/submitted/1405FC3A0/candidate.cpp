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
    Vector4 t48;                            // 0x48
    bool b58;                               // 0x58
    float f5C;                              // 0x5C
    Block60 t60;                            // 0x60
    float f78, f7C, f80, f84, f88, f8C, f90, f94, f98, f9C, fA0;
    SpriteParams() : tColor(1.0f, 1.0f, 1.0f, 0.0f), f10(1.0f), n14(0), nFrame(0), b1C(false), b1D(false), b1E(false), tClip(0, 0, 0, 0),
        t48(0.0f, 0.0f, 0.0f, 0.0f), b58(false), f5C(0.0f), t60(), f78(0.0f), f7C(0.0f), f80(0.0f), f84(0.0f), f88(0.0f), f8C(0.0f),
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
};
// The verified body, so the compiler knows which registers it leaves alone.
// 0x0000000140154A50
static __declspec(noinline) float sub_0000000140154A50(Widget_140154A50* pNode)
{
    return (pNode->pParent ? sub_0000000140154A50(pNode->pParent) : 1.0f) * pNode->fScale;
}
inline float GetScale(Widget_140154A50* pNode) { return (pNode->pParent ? sub_0000000140154A50(pNode->pParent) : 1.0f) * pNode->fScale; }
float sub_00000001405E6500();   // 0x00000001405E6500
struct Sprite;
void sub_00000001405F4080(Sprite* pSprite, PairVector_140115F50* pPos, SpriteParams* pParams, float fScale);   // 0x00000001405F4080
// iblis: differs types of this unit

struct ImageWidget : Widget_140154A50
{
    Sprite* pSprite;                        // 0x88
    char unk0x90[4];
    float f94;                              // 0x94
    int n98;                                // 0x98
    Vector4 tColor;                         // 0x9C
    IntRect tClip;                          // 0xAC
    bool bBC;                               // 0xBC
    bool bBD;                               // 0xBD
    bool bBE;                               // 0xBE
    bool bUnscaled;                         // 0xBF
    Extents tC0;                            // 0xC0
    Vector4 tD8;                            // 0xD8
    bool bE8;                               // 0xE8
    unsigned char nE9;                      // 0xE9
    Block60 tEC;                            // 0xEC
};

// Draws one frame of the widget's image.
// 0x00000001405FC3A0
void sub_00000001405FC3A0(ImageWidget* pWidget, int nFrame, PairVector_140115F50* pPos)
{
    if (!pWidget->pSprite)
        return;
    SpriteParams tParams;
    tParams.nFrame = nFrame;
    tParams.tColor = pWidget->tColor;
    tParams.f10 = pWidget->f94;
    tParams.n14 = pWidget->n98;
    tParams.tClip = pWidget->tClip;
    tParams.b1C = pWidget->bBC;
    tParams.b1E = pWidget->bBE;
    if (pWidget->bE8)
    {
        tParams.b58 = pWidget->bE8;
        tParams.f5C = (float)pWidget->nE9;
        tParams.t60 = pWidget->tEC;
    }
    else if (pWidget->bBD)
    {
        tParams.b1D = pWidget->bBD;
        tParams.t30 = pWidget->tC0;
        tParams.t48 = pWidget->tD8;
    }
    float fScale = pWidget->bUnscaled ? sub_00000001405E6500() : GetScale(pWidget);
    sub_00000001405F4080(pWidget->pSprite, pPos, &tParams, fScale);
}
