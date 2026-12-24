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

    __forceinline Size_1405F4570 GetFrameSize(int nDirection) const;
};

// The size of one direction's frame: the HD sprite's own size, or the SD sprite's frame for that direction.
__forceinline Size_1405F4570 SpriteHolder_1405F4570::GetFrameSize(int nDirection) const
{
    Size_1405F4570 tSize;
    if (SpriteMode_1405FC1C0())
    {
        if (pFirst)
            tSize = Size_1405F4570(pFirst->nWidth, pFirst->nHeight);
    }
    else if (pSecond)
    {
        unsigned int index = FirstBitOrdinal_1405FC1C0(pSecond->nMask);
        int frame = g_00000001415CBD10[index].nCount * pSecond->nFrame + nDirection;
        unsigned int offset = pSecond->aOffsets[frame];
        const Frame_1405FC1C0* p = (const Frame_1405FC1C0*)((const char*)pSecond + offset);
        tSize = Size_1405F4570(p->nWidth, p->nHeight);
    }
    return tSize;
}

}


template <class T> __forceinline const T& Max_14064CAC0(const T& a, const T& b) { return a < b ? b : a; }

struct Grid_14064CAC0
{
    char pad00[0x88];
    SpriteHolder_1405F4570* pSprite;        // 0x88
    char pad90[0x168 - 0x90];
    int aCells[9][8];                       // 0x168  frames in each cell
    int aCounts[9];                         // 0x288
    Size_1405F4570 aDims[3];                // 0x2AC  column widths in nWidth, row heights in nHeight
};

// Measures a 3x3 grid of frames: each column's width and each row's height is the largest frame in it.
// 0x000000014064CAC0
void sub_000000014064CAC0(Grid_14064CAC0* pGrid)
{
    pGrid->aDims[0] = Size_1405F4570();
    pGrid->aDims[1] = Size_1405F4570();
    pGrid->aDims[2] = Size_1405F4570();
    if (!pGrid->pSprite)
        return;
    for (int nRow = 0, i = 0; i < 9; ++nRow)
    {
        for (unsigned long long nCol = 0; nCol < 3; ++nCol, ++i)
        {
            for (int* p = pGrid->aCells[i]; p != pGrid->aCells[i] + pGrid->aCounts[i]; ++p)
            {
                Size_1405F4570 tSize = pGrid->pSprite->GetFrameSize(*p);
                pGrid->aDims[nCol].nWidth = Max_14064CAC0(pGrid->aDims[nCol].nWidth, tSize.nWidth);
                pGrid->aDims[nRow].nHeight = Max_14064CAC0(pGrid->aDims[nRow].nHeight, tSize.nHeight);
            }
        }
    }
}
