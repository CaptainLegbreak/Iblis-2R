// 0x00000001405FE300  image widget: sets its sprite and refits when the frame size changes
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

namespace {
struct Size_1405F4570
{
    int nWidth;
    int nHeight;
    Size_1405F4570() : nWidth(0), nHeight(0) {}
    Size_1405F4570(int w, int h) : nWidth(w), nHeight(h) {}
};

struct SpriteHolder_1405F4570
{
    FirstSprite_1405FC1C0* pFirst;
    SecondSprite_1405FC1C0* pSecond;

    __declspec(noinline) Size_1405F4570 GetFrameSize(int nDirection) const;   // 0x00000001405F4570
};

// The size of one direction's frame: the HD sprite's own size, or the SD sprite's frame for that direction.
__declspec(noinline)
// 0x00000001405F4570
Size_1405F4570 SpriteHolder_1405F4570::GetFrameSize(int nDirection) const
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

}

struct sub_00000001405FC700_Panel;
void sub_00000001405FC1C0(sub_00000001405FC700_Panel* pThis);   // 0x00000001405FC1C0
struct sub_00000001405FC700_Panel
{
    char unk0x00[0x88];
    SpriteHolder_1405F4570* pActive;   // 0x88

    void SetSprite(SpriteHolder_1405F4570* p)
    {
        pActive = p;
        sub_00000001405FC1C0(this);
    }
};

namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct D2UIWidgetStrc {char _unk0x00[0x30];D2UIWidgetStrc* pParent;char _unk0x38[0x1a];bool bFitToParent;char _unk0x53[0x1d];D2UIRectStrc tRect;float fScale;
 __declspec(noinline)
 D2UIRectStrc GetRect()const; // 0x00000001405F8000
};
__declspec(noinline)
// 0x00000001405F8000
D2UIRectStrc D2UIWidgetStrc::GetRect()const {if(bFitToParent){const D2UIRectStrc parent=pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return tRect;}
__forceinline D2UIRectStrc InlineRect(const D2UIWidgetStrc* p){if(p->bFitToParent){const auto parent=p->pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return p->tRect;}
}

struct Image_1405FE300 : D2UIWidgetStrc
{
    char pad88[0x580 - 0x88];
    sub_00000001405FC700_Panel tPanel;      // 0x580

    void SetSprite(SpriteHolder_1405F4570* pSprite);
    void sub_00000001405FE510(bool bFit);   // 0x00000001405FE510
};

inline Size_1405F4570 FrameSize(const SpriteHolder_1405F4570* pSprite)
{
    return pSprite ? pSprite->GetFrameSize(0) : Size_1405F4570();
}

// 0x00000001405FE300
void Image_1405FE300::SetSprite(SpriteHolder_1405F4570* pSprite)
{
    SpriteHolder_1405F4570* pOld = tPanel.pActive;
    if (pSprite == pOld)
        return;
    tPanel.SetSprite(pSprite);
    const Size_1405F4570 tOld = FrameSize(pOld);
    const Size_1405F4570 tNew = FrameSize(pSprite);
    if (tNew.nWidth == tOld.nWidth && tNew.nHeight == tOld.nHeight)
        return;
    const D2UIRectStrc tRect = InlineRect(this);
    const bool bFit = tRect.tSize.nX == tOld.nWidth && tRect.tSize.nY == tOld.nHeight;
    sub_00000001405FE510(bFit);
}
