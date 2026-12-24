// One thing that a shader table holds: a header of 32 bytes and eight bytes for each field.
struct Item_1409B7DE0
{
    char unk0x00[0x18];
    unsigned int nFields;                   // 0x18
};
struct Group_1409B7DE0
{
    unsigned int nCount;                    // 0x00
    const Item_1409B7DE0* const* ppItems;   // 0x08
};
struct Desc_1409B7DE0
{
    Group_1409B7DE0 tFirst;                 // 0x00
    Group_1409B7DE0 tSecond;                // 0x10
    Group_1409B7DE0 tThird;                 // 0x20
    Group_1409B7DE0 tFourth;                // 0x30
};
struct Part_1409B7DE0
{
    unsigned int nOffset;                   // 0x00
    unsigned int nStride;                   // 0x04
    unsigned int nCount;                    // 0x08

    Part_1409B7DE0() : nOffset(0), nStride(0), nCount(0) {}
};
struct Layout_1409B7DE0
{
    Part_1409B7DE0 tFirst;                  // 0x00
    Part_1409B7DE0 tSecond;                 // 0x0C
    Part_1409B7DE0 tThird;                  // 0x18
    Part_1409B7DE0 tFourth;                 // 0x24
    unsigned int nSize;                     // 0x30

    Layout_1409B7DE0() : nSize(0) {}
};

__forceinline unsigned int Stride_1409B7DE0(const Item_1409B7DE0* const* ppItems, unsigned int nCount)
{
    unsigned int nMax = 0;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const Item_1409B7DE0* pItem = ppItems[i];
        unsigned int nSize = 32;
        if (pItem)
            nSize = pItem->nFields * 8 + 32;
        nMax = nMax > nSize ? nMax : nSize;
    }
    return (nMax + 31) & ~31u;
}
struct Builder_1409B7DE0
{
    Layout_1409B7DE0 sub_00000001409B7DE0(const Desc_1409B7DE0& tDesc);
};

// Lays the four groups of a table out one after the other: strides are multiples of 32, groups start at multiples of 64.
// 0x00000001409B7DE0
Layout_1409B7DE0 Builder_1409B7DE0::sub_00000001409B7DE0(const Desc_1409B7DE0& tDesc)
{
    Layout_1409B7DE0 tLayout;
    const unsigned int nFirsts = tDesc.tFirst.nCount;
    if (nFirsts)
    {
        tLayout.tFirst.nCount = nFirsts;
        tLayout.tFirst.nStride = Stride_1409B7DE0(tDesc.tFirst.ppItems, nFirsts);
        tLayout.nSize = tLayout.tFirst.nStride * nFirsts;
    }
    const unsigned int nSeconds = tDesc.tSecond.nCount;
    if (nSeconds)
    {
        tLayout.tSecond.nCount = nSeconds;
        tLayout.tSecond.nStride = Stride_1409B7DE0(tDesc.tSecond.ppItems, nSeconds);
        tLayout.tSecond.nOffset = (tLayout.nSize + 63) & ~63u;
        tLayout.nSize += tLayout.tSecond.nOffset + tLayout.tSecond.nStride * nSeconds;
    }
    const unsigned int nThirds = tDesc.tThird.nCount;
    if (nThirds)
    {
        tLayout.tThird.nCount = nThirds;
        tLayout.tThird.nStride = Stride_1409B7DE0(tDesc.tThird.ppItems, nThirds);
        tLayout.tThird.nOffset = (tLayout.nSize + 63) & ~63u;
        tLayout.nSize += tLayout.tThird.nOffset + tLayout.tThird.nStride * nThirds;
    }
    const unsigned int nFourths = tDesc.tFourth.nCount;
    if (nFourths)
    {
        tLayout.tFourth.nCount = nFourths;
        tLayout.tFourth.nStride = Stride_1409B7DE0(tDesc.tFourth.ppItems, nFourths);
        tLayout.tFourth.nOffset = (tLayout.nSize + 63) & ~63u;
        tLayout.nSize += tLayout.tFourth.nOffset + tLayout.tFourth.nStride * nFourths;
    }
    return tLayout;
}
