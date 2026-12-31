struct Place_141048020
{
    unsigned int nOffset;                   // 0x00
    unsigned int nStride;                   // 0x04
};
// A list of formats: the entries sit in place, at the next multiple of four, or elsewhere when the top bit of the count is set.
struct Layout_141048020
{
    int nCount;                             // 0x00
    char a04[4];
    union
    {
        const unsigned int* pHeap;          // 0x08
        char aInline[0x20];                 // 0x08
    };
    unsigned int nVertices;                 // 0x28
    unsigned int nElements;                 // 0x2C
    unsigned int nStride;                   // 0x30
    unsigned int nFlags;                    // 0x34

    __forceinline const unsigned int* Data() const
    {
        return nCount < 0 ? pHeap : (const unsigned int*)(((unsigned long long)aInline + 3) & ~3ull);
    }
    Place_141048020 sub_0000000141048020(unsigned int nEntry) const;   // 0x0000000141048020
};
struct Stream_140FDFBB0
{
    const char* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline Stream_140FDFBB0() : pData(nullptr), nCount(0), nStride(0) {}
    __forceinline Stream_140FDFBB0(const char* p, const unsigned int n, const unsigned int s) : pData(p), nCount(n), nStride(s) {}
};
struct Buffer_140FDFBB0
{
    unsigned long long nData;               // 0x00: the low four bits hold flags
    Layout_141048020 tLayout;               // 0x08
};
__forceinline unsigned int Kind(const unsigned int n) { return n & 3; }
__forceinline unsigned int Size(const unsigned int n) { return (n >> 2) & 7; }
// Where an entry of the buffer lies when its format is of kind 2 and size 7; otherwise nothing.
// 0x0000000140FDFBB0
Stream_140FDFBB0 sub_0000000140FDFBB0(const Buffer_140FDFBB0& tBuffer, const unsigned int nEntry)
{
    const unsigned int nCount = tBuffer.tLayout.nElements;
    if (nCount)
    {
        const unsigned int nFormat = tBuffer.tLayout.Data()[nEntry];
        if (Kind(nFormat) == 2 && Size(nFormat) == 7)
        {
            const Place_141048020 tPlace = tBuffer.tLayout.sub_0000000141048020(nEntry);
            return Stream_140FDFBB0((const char*)(tBuffer.nData & ~15ull) + tPlace.nOffset, nCount, tPlace.nStride);
        }
    }
    return Stream_140FDFBB0();
}
