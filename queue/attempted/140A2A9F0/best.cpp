struct Item_140A2A9F0
{
    char unk00[0x18];
    unsigned int nParts;                    // 0x18
};
struct ItemList_140A2A9F0
{
    unsigned int nCount;                    // 0x00
    Item_140A2A9F0* const* ppItems;         // 0x08
};
// The four kinds of items that share a block of memory.
struct ItemLists_140A2A9F0
{
    ItemList_140A2A9F0 aLists[4];           // 0x00
};
struct Part_140A2A9F0
{
    unsigned int nOffset;                   // 0x00
    unsigned int nStride;                   // 0x04
    unsigned int nCount;                    // 0x08

    __forceinline Part_140A2A9F0() : nOffset(0), nStride(0), nCount(0) {}
};
struct Sizes_140A2A9F0
{
    Part_140A2A9F0 aParts[4];               // 0x00
    unsigned int nTotal;                    // 0x30

    __forceinline Sizes_140A2A9F0() : nTotal(0) {}
};
struct Owner_140A2A9F0
{
    Sizes_140A2A9F0 GetSizes(const ItemLists_140A2A9F0& tLists);
};
__forceinline unsigned int Align_140A2A9F0(unsigned int n, unsigned int nAlign) { return (n + nAlign - 1) & ~(nAlign - 1); }
__forceinline void Add_140A2A9F0(Sizes_140A2A9F0& tSizes, Part_140A2A9F0& tPart, const ItemList_140A2A9F0& tList)
{
    const unsigned int nCount = tList.nCount;
    if (nCount)
    {
        unsigned int nStride = 0;
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const Item_140A2A9F0* pItem = tList.ppItems[i];
            unsigned int nSize = 0x20;
            if (pItem)
                nSize = pItem->nParts * 8 + 0x20;
            nStride = nStride > nSize ? nStride : nSize;
        }
        nStride = Align_140A2A9F0(nStride, 0x20);
        const unsigned int nAligned = nStride;
        tPart.nStride = nAligned;
        const unsigned int nOffset = Align_140A2A9F0(tSizes.nTotal, 0x40);
        tPart.nOffset = nOffset;
        tPart.nCount = nCount;
        tSizes.nTotal += nOffset + nAligned * nCount;
    }
}

// Where each of the four kinds goes in the block, how far apart its items are, and how large the block is.
// 0x0000000140A2A9F0
Sizes_140A2A9F0 Owner_140A2A9F0::GetSizes(const ItemLists_140A2A9F0& tLists)
{
    Sizes_140A2A9F0 tSizes;
    Add_140A2A9F0(tSizes, tSizes.aParts[0], tLists.aLists[0]);
    Add_140A2A9F0(tSizes, tSizes.aParts[1], tLists.aLists[1]);
    Add_140A2A9F0(tSizes, tSizes.aParts[2], tLists.aLists[2]);
    Add_140A2A9F0(tSizes, tSizes.aParts[3], tLists.aLists[3]);
    return tSizes;
}
