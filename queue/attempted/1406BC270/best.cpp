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

    __forceinline Size_140663EB0 GetFrameSize(int nDirection) const;
};

// The size of one direction's frame: the HD sprite's own size, or the SD sprite's frame for that direction.
__forceinline Size_140663EB0 SpriteHolder_140663EB0::GetFrameSize(int nDirection) const
{
    Size_140663EB0 tSize;
    if (SpriteMode_14066BB00())
    {
        if (pFirst)
            tSize = Size_140663EB0(pFirst->nWidth, pFirst->nHeight);
    }
    else if (pSecond)
    {
        unsigned int index = FirstBitOrdinal_14066BB00(pSecond->nMask);
        int frame = g_00000001416B2480[index].nCount * pSecond->nFrame + nDirection;
        unsigned int offset = pSecond->aOffsets[frame];
        const Frame_14066BB00* p = (const Frame_14066BB00*)((const char*)pSecond + offset);
        tSize = Size_140663EB0(p->nWidth, p->nHeight);
    }
    return tSize;
}

}


template <class T> __forceinline const T& Max_1406BC270(const T& a, const T& b) { return a < b ? b : a; }

struct Grid_1406BC270
{
    char pad00[0x88];
    SpriteHolder_140663EB0* pSprite;        // 0x88
    char pad90[0x168 - 0x90];
    int aCells[9][8];                       // 0x168  frames in each cell
    int aCounts[9];                         // 0x288
    Size_140663EB0 aDims[3];                // 0x2AC  column widths in nWidth, row heights in nHeight
};

// Measures a 3x3 grid of frames: each column's width and each row's height is the largest frame in it.
// 0x00000001406BC270
void sub_00000001406BC270(Grid_1406BC270* pGrid)
{
    pGrid->aDims[0] = Size_140663EB0();
    pGrid->aDims[1] = Size_140663EB0();
    pGrid->aDims[2] = Size_140663EB0();
    if (!pGrid->pSprite)
        return;
    for (int nRow = 0, i = 0; i < 9; ++nRow)
    {
        for (unsigned long long nCol = 0; nCol < 3; ++nCol, ++i)
        {
            for (int* p = pGrid->aCells[i]; p != pGrid->aCells[i] + pGrid->aCounts[i]; ++p)
            {
                Size_140663EB0 tSize = pGrid->pSprite->GetFrameSize(*p);
                pGrid->aDims[nCol].nWidth = Max_1406BC270(pGrid->aDims[nCol].nWidth, tSize.nWidth);
                pGrid->aDims[nRow].nHeight = Max_1406BC270(pGrid->aDims[nRow].nHeight, tSize.nHeight);
            }
        }
    }
}
