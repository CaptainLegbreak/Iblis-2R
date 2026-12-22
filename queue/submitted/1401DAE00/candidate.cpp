#include <intrin.h>
struct UI {char unknown00[0xB8];bool pending,bEnabled;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern float g_0000000141EDE590; // 0x0000000141EDE590
struct Direction_14066BB00 {int nCount;char padding[252];};
extern const Direction_14066BB00 g_00000001416B2480[]; // 0x00000001416B2480
struct FirstSprite_14066BB00 {char padding[0xC0];int nHeight;char gapC4[12];int nWidth;};
struct SecondSprite_14066BB00 {char padding[0x10];unsigned int nMask;int nFrame;unsigned int aOffsets[1];};
struct Frame_14066BB00 {unsigned int unknown;int nWidth,nHeight;};
inline bool SpriteMode_14066BB00() {if(g_0000000141EF6910)return g_0000000141EF6910->bEnabled;return g_0000000141EDE590>0.0f;}
// non-original: names the observed guarded first-set-bit ordinal operation.
inline unsigned int FirstBitOrdinal_14066BB00(unsigned int mask) {if(mask){unsigned long index;_BitScanForward(&index,mask);return index+1;}return 0;}
// non-original: the scan's result slot starts at zero (the original stores it before the bsf).
inline unsigned int FirstBitOrdinal_140663EB0(unsigned int mask) {if(mask){unsigned long index=0;_BitScanForward(&index,mask);return index+1;}return 0;}

struct Size_140663EB0
{
    int nWidth;
    int nHeight;
    Size_140663EB0() : nWidth(0), nHeight(0) {}
    Size_140663EB0(int w, int h) : nWidth(w), nHeight(h) {}
};


// Looks up a fixed key in the global registry and returns whether its object's flag at +8 is set.
struct Flag_14021BED0
{
    void* pVtbl;                            // 0x00
    bool bEnabled;                          // 0x08
};

struct Holder_14021BED0
{
    Flag_14021BED0* pFlag;                  // 0x00
};

struct Value_14021BED0
{
    char unk0x00[0x10];
    Holder_14021BED0* pHolder;              // 0x10
};

struct Node_14021BED0
{
    Node_14021BED0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Value_14021BED0* pValue;                // 0x10
};

struct Registry_14021BED0
{
    unsigned long long nBuckets;            // 0x00
    Node_14021BED0** ppBuckets;             // 0x08
};

extern void* g_0000000141EF6918;   // 0x0000000141EF6918

inline Node_14021BED0** FindLink_14021BED0(Registry_14021BED0* pRegistry, unsigned long long nHash, unsigned long long nKey)
{
    Node_14021BED0** ppLink = &pRegistry->ppBuckets[(pRegistry->nBuckets - 1) & nHash];
    for (Node_14021BED0* pNode = *ppLink; pNode && pNode->nKey != nKey; pNode = pNode->pNext)
        ppLink = &pNode->pNext;
    return ppLink;
}


// The node's scale times all its ancestors' scales.
struct sub_0000000140189160_Node
{
    char unk0x00[0x30];                    // +0x00
    sub_0000000140189160_Node* pParent;    // +0x30
    char unk0x38[0x48];                    // +0x38
    float fScale;                          // +0x80
};


// The callees' verified bodies, so the compiler knows which registers they leave alone (LTCG knew).
namespace
{
struct SpriteHolder_140663EB0
{
    FirstSprite_14066BB00* pFirst;
    SecondSprite_14066BB00* pSecond;

    Size_140663EB0 GetFrameSize(int nDirection) const;
};

// The size of one direction's frame: the HD sprite's own size, or the SD sprite's frame for that direction.
// 0x0000000140663EB0
__declspec(noinline) Size_140663EB0 SpriteHolder_140663EB0::GetFrameSize(int nDirection) const
{
    Size_140663EB0 tSize;
    if (SpriteMode_14066BB00())
    {
        if (pFirst)
            tSize = Size_140663EB0(pFirst->nWidth, pFirst->nHeight);
    }
    else if (pSecond)
    {
        unsigned int index = FirstBitOrdinal_140663EB0(pSecond->nMask);
        int frame = g_00000001416B2480[index].nCount * pSecond->nFrame + nDirection;
        unsigned int offset = pSecond->aOffsets[frame];
        const Frame_14066BB00* p = (const Frame_14066BB00*)((const char*)pSecond + offset);
        tSize = Size_140663EB0(p->nWidth, p->nHeight);
    }
    return tSize;
}

// 0x000000014021BED0
__declspec(noinline) bool sub_000000014021BED0_impl()
{
    Registry_14021BED0* pRegistry = static_cast<Registry_14021BED0*>(g_0000000141EF6918);
    if (!pRegistry->ppBuckets)
        return false;
    Node_14021BED0* pNode = *FindLink_14021BED0(pRegistry, 0xF171426DC91F2D97ULL, 0x825996A80BE4B12EULL);
    if (!pNode)
        return false;
    Flag_14021BED0* pFlag = pNode->pValue->pHolder->pFlag;
    return pFlag && pFlag->bEnabled;
}

// 0x0000000140189160
__declspec(noinline) float sub_0000000140189160_impl(sub_0000000140189160_Node* pNode)
{
    return (pNode->pParent ? sub_0000000140189160_impl(pNode->pParent) : 1.0f) * pNode->fScale;
}
}

inline bool sub_000000014021BED0() { return sub_000000014021BED0_impl(); }
inline float sub_0000000140189160(sub_0000000140189160_Node* pNode) { return sub_0000000140189160_impl(pNode); }

struct Widget_1401DAE00
{
    char pad000[0x30];
    sub_0000000140189160_Node* pParent;     // 0x30
    char pad038[0x80 - 0x38];
    float fScale;                           // 0x80
    char pad084[0x650 - 0x84];
    SpriteHolder_140663EB0 tSprites;        // 0x650
    char pad660[0x6A0 - 0x660];
    bool bEnabled;                          // 0x6A0
    char pad6A1[3];
    int nLevel;                             // 0x6A4
};

// The widget's sprite height (frame 0) when it is enabled at level 5 or above and the registry flag is clear (else
// 0), times its scale and all its ancestors' scales.
// 0x00000001401DAE00
int sub_00000001401DAE00(Widget_1401DAE00* pWidget)
{
    int nValue;
    if (pWidget->bEnabled && pWidget->nLevel > 4 && !sub_000000014021BED0())
        nValue = pWidget->tSprites.GetFrameSize(0).nHeight;
    else
        nValue = 0;
    float fScale = (pWidget->pParent ? sub_0000000140189160(pWidget->pParent) : 1.0f) * pWidget->fScale;
    return (int)(fScale * (float)nValue);
}
