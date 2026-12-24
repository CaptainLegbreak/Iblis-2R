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
// non-original: names the observed guarded first-set-bit ordinal operation.
inline unsigned int FirstBitOrdinal_1405FC1C0(unsigned int mask) {if(mask){unsigned long index;_BitScanForward(&index,mask);return index+1;}return 0;}
// non-original: the scan's result slot starts at zero (the original stores it before the bsf).
inline unsigned int FirstBitOrdinal_1405F4570(unsigned int mask) {if(mask){unsigned long index=0;_BitScanForward(&index,mask);return index+1;}return 0;}

struct Size_1405F4570
{
    int nWidth;
    int nHeight;
    Size_1405F4570() : nWidth(0), nHeight(0) {}
    Size_1405F4570(int w, int h) : nWidth(w), nHeight(h) {}
};


// Looks up a fixed key in the global registry and returns whether its object's flag at +8 is set.
struct Flag_1401D87B0
{
    void* pVtbl;                            // 0x00
    bool bEnabled;                          // 0x08
};

struct Holder_1401D87B0
{
    Flag_1401D87B0* pFlag;                  // 0x00
};

struct Value_1401D87B0
{
    char unk0x00[0x10];
    Holder_1401D87B0* pHolder;              // 0x10
};

struct Node_1401D87B0
{
    Node_1401D87B0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Value_1401D87B0* pValue;                // 0x10
};

struct Registry_1401D87B0
{
    unsigned long long nBuckets;            // 0x00
    Node_1401D87B0** ppBuckets;             // 0x08
};

extern void* g_0000000141E076B0;   // 0x0000000141E076B0

inline Node_1401D87B0** FindLink_1401D87B0(Registry_1401D87B0* pRegistry, unsigned long long nHash, unsigned long long nKey)
{
    Node_1401D87B0** ppLink = &pRegistry->ppBuckets[(pRegistry->nBuckets - 1) & nHash];
    for (Node_1401D87B0* pNode = *ppLink; pNode && pNode->nKey != nKey; pNode = pNode->pNext)
        ppLink = &pNode->pNext;
    return ppLink;
}


// The node's scale times all its ancestors' scales.
struct sub_0000000140154A50_Node
{
    char unk0x00[0x30];                    // +0x00
    sub_0000000140154A50_Node* pParent;    // +0x30
    char unk0x38[0x48];                    // +0x38
    float fScale;                          // +0x80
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

// 0x00000001401D87B0
__declspec(noinline) bool sub_00000001401D87B0_impl()
{
    Registry_1401D87B0* pRegistry = static_cast<Registry_1401D87B0*>(g_0000000141E076B0);
    if (!pRegistry->ppBuckets)
        return false;
    Node_1401D87B0* pNode = *FindLink_1401D87B0(pRegistry, 0xF171426DC91F2D97ULL, 0x825996A80BE4B12EULL);
    if (!pNode)
        return false;
    Flag_1401D87B0* pFlag = pNode->pValue->pHolder->pFlag;
    return pFlag && pFlag->bEnabled;
}

// 0x0000000140154A50
__declspec(noinline) float sub_0000000140154A50_impl(sub_0000000140154A50_Node* pNode)
{
    return (pNode->pParent ? sub_0000000140154A50_impl(pNode->pParent) : 1.0f) * pNode->fScale;
}
}

inline bool sub_00000001401D87B0() { return sub_00000001401D87B0_impl(); }
inline float sub_0000000140154A50(sub_0000000140154A50_Node* pNode) { return sub_0000000140154A50_impl(pNode); }

struct Widget_140198390
{
    char pad000[0x30];
    sub_0000000140154A50_Node* pParent;     // 0x30
    char pad038[0x80 - 0x38];
    float fScale;                           // 0x80
    char pad084[0x650 - 0x84];
    SpriteHolder_1405F4570 tSprites;        // 0x650
    char pad660[0x6A0 - 0x660];
    bool bEnabled;                          // 0x6A0
    char pad6A1[3];
    int nLevel;                             // 0x6A4
};

// The widget's sprite height (frame 0) when it is enabled at level 5 or above and the registry flag is clear (else
// 0), times its scale and all its ancestors' scales.
// 0x0000000140198390
int sub_0000000140198390(Widget_140198390* pWidget)
{
    int nValue;
    if (pWidget->bEnabled && pWidget->nLevel > 4 && !sub_00000001401D87B0())
        nValue = pWidget->tSprites.GetFrameSize(0).nHeight;
    else
        nValue = 0;
    float fScale = (pWidget->pParent ? sub_0000000140154A50(pWidget->pParent) : 1.0f) * pWidget->fScale;
    return (int)(fScale * (float)nValue);
}
