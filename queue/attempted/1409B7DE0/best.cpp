struct Item_1409B7DE0
{
    char unk00[0x18];
    unsigned int nParts;                    // 0x18
};
struct ItemList_1409B7DE0
{
    unsigned int nCount;                    // 0x00
    Item_1409B7DE0* const* ppItems;         // 0x08
};
// The four kinds of items that share a block of memory.
struct ItemLists_1409B7DE0
{
    ItemList_1409B7DE0 aLists[4];           // 0x00
};
struct Part_1409B7DE0
{
    unsigned int nOffset;                   // 0x00
    unsigned int nStride;                   // 0x04
    unsigned int nCount;                    // 0x08

    __forceinline Part_1409B7DE0() : nOffset(0), nStride(0), nCount(0) {}
};
struct Sizes_1409B7DE0
{
    Part_1409B7DE0 aParts[4];               // 0x00
    unsigned int nTotal;                    // 0x30

    __forceinline Sizes_1409B7DE0() : nTotal(0) {}
};
struct Owner_1409B7DE0
{
    Sizes_1409B7DE0 GetSizes(const ItemLists_1409B7DE0& tLists);
};
__forceinline unsigned int Align_1409B7DE0(unsigned int n, unsigned int nAlign) { return (n + nAlign - 1) & ~(nAlign - 1); }
__forceinline void Add_1409B7DE0(Sizes_1409B7DE0& tSizes, Part_1409B7DE0& tPart, const ItemList_1409B7DE0& tList)
{
    const unsigned int nCount = tList.nCount;
    if (nCount)
    {
        unsigned int nStride = 0;
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const Item_1409B7DE0* pItem = tList.ppItems[i];
            unsigned int nSize = 0x20;
            if (pItem)
                nSize = pItem->nParts * 8 + 0x20;
            nStride = nStride > nSize ? nStride : nSize;
        }
        nStride = Align_1409B7DE0(nStride, 0x20);
        const unsigned int nAligned = nStride;
        tPart.nStride = nAligned;
        const unsigned int nOffset = Align_1409B7DE0(tSizes.nTotal, 0x40);
        tPart.nOffset = nOffset;
        tPart.nCount = nCount;
        tSizes.nTotal += nOffset + nAligned * nCount;
    }
}

// Where each of the four kinds goes in the block, how far apart its items are, and how large the block is.
// 0x00000001409B7DE0
Sizes_1409B7DE0 Owner_1409B7DE0::GetSizes(const ItemLists_1409B7DE0& tLists)
{
    Sizes_1409B7DE0 tSizes;
    Add_1409B7DE0(tSizes, tSizes.aParts[0], tLists.aLists[0]);
    Add_1409B7DE0(tSizes, tSizes.aParts[1], tLists.aLists[1]);
    Add_1409B7DE0(tSizes, tSizes.aParts[2], tLists.aLists[2]);
    Add_1409B7DE0(tSizes, tSizes.aParts[3], tLists.aLists[3]);
    return tSizes;
}
