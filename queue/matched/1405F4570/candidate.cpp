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

struct SpriteHolder_1405F4570
{
    FirstSprite_1405FC1C0* pFirst;
    SecondSprite_1405FC1C0* pSecond;

    Size_1405F4570 GetFrameSize(int nDirection) const;
};

// The size of one direction's frame: the HD sprite's own size, or the SD sprite's frame for that direction.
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
