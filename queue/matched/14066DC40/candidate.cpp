// 0x000000014066DC40  image widget: sets its sprite and refits when the frame size changes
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

namespace {
struct Size_140663EB0
{
    int nWidth;
    int nHeight;
    Size_140663EB0() : nWidth(0), nHeight(0) {}
    Size_140663EB0(int w, int h) : nWidth(w), nHeight(h) {}
};

struct SpriteHolder_140663EB0
{
    FirstSprite_14066BB00* pFirst;
    SecondSprite_14066BB00* pSecond;

    __declspec(noinline) Size_140663EB0 GetFrameSize(int nDirection) const;   // 0x0000000140663EB0
};

// The size of one direction's frame: the HD sprite's own size, or the SD sprite's frame for that direction.
__declspec(noinline)
// 0x0000000140663EB0
Size_140663EB0 SpriteHolder_140663EB0::GetFrameSize(int nDirection) const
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

}

struct sub_000000014066C040_Panel;
void sub_000000014066BB00(sub_000000014066C040_Panel* pThis);   // 0x000000014066BB00
struct sub_000000014066C040_Panel
{
    char unk0x00[0x88];
    SpriteHolder_140663EB0* pActive;   // 0x88

    void SetSprite(SpriteHolder_140663EB0* p)
    {
        pActive = p;
        sub_000000014066BB00(this);
    }
};

namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct D2UIWidgetStrc {char _unk0x00[0x30];D2UIWidgetStrc* pParent;char _unk0x38[0x1a];bool bFitToParent;char _unk0x53[0x1d];D2UIRectStrc tRect;float fScale;
 __declspec(noinline)
 D2UIRectStrc GetRect()const; // 0x0000000140667940
};
__declspec(noinline)
// 0x0000000140667940
D2UIRectStrc D2UIWidgetStrc::GetRect()const {if(bFitToParent){const D2UIRectStrc parent=pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return tRect;}
__forceinline D2UIRectStrc InlineRect(const D2UIWidgetStrc* p){if(p->bFitToParent){const auto parent=p->pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return p->tRect;}
}

struct Image_14066DC40 : D2UIWidgetStrc
{
    char pad88[0x580 - 0x88];
    sub_000000014066C040_Panel tPanel;      // 0x580

    void SetSprite(SpriteHolder_140663EB0* pSprite);
    void sub_000000014066DE50(bool bFit);   // 0x000000014066DE50
};

inline Size_140663EB0 FrameSize(const SpriteHolder_140663EB0* pSprite)
{
    return pSprite ? pSprite->GetFrameSize(0) : Size_140663EB0();
}

// 0x000000014066DC40
void Image_14066DC40::SetSprite(SpriteHolder_140663EB0* pSprite)
{
    SpriteHolder_140663EB0* pOld = tPanel.pActive;
    if (pSprite == pOld)
        return;
    tPanel.SetSprite(pSprite);
    const Size_140663EB0 tOld = FrameSize(pOld);
    const Size_140663EB0 tNew = FrameSize(pSprite);
    if (tNew.nWidth == tOld.nWidth && tNew.nHeight == tOld.nHeight)
        return;
    const D2UIRectStrc tRect = InlineRect(this);
    const bool bFit = tRect.tSize.nX == tOld.nWidth && tRect.tSize.nY == tOld.nHeight;
    sub_000000014066DE50(bFit);
}
