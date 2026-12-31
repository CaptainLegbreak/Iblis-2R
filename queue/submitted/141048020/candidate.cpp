extern const unsigned char g_00000001415EA3A8[32];   // 0x00000001415EA3A8
extern const unsigned char g_00000001415EA990[32];   // 0x00000001415EA990
// The place of an entry in a list, in a struct of its own.
struct Index_141048020
{
    unsigned int nValue;                    // 0x00
};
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
    Place_141048020 sub_0000000141048020(Index_141048020 tEntry) const;   // 0x0000000141048020
};
struct Format { unsigned int f : 5; unsigned int g : 2; unsigned int a : 1; };
__forceinline bool Aligned(const unsigned int n) { return (n >> 7) & 1; }
__forceinline unsigned int SizeOf(const unsigned int& n) { const Format f = (const Format&)n; return Aligned(n) ? g_00000001415EA990[f.f] : g_00000001415EA3A8[f.f]; }
__forceinline unsigned int Align16(const unsigned int n) { return (n + 15) & ~15u; }
// Where an entry's data starts and how far apart its elements are, for entries laid out together or one after another.
// 0x0000000141048020
Place_141048020 Layout_141048020::sub_0000000141048020(const Index_141048020 tEntry) const
{
    Place_141048020 t = { 0, 0 };
    if (nFlags & 1)
    {
        unsigned int n = 0;
        for (unsigned int i = 0; i < tEntry.nValue; ++i)
        {
            n += SizeOf(Data()[i]);
            if (Aligned(Data()[i + 1]))
                n = Align16(n);
        }
        t.nOffset = n;
        t.nStride = nStride;
    }
    else
    {
        const unsigned int nV = nVertices;
        unsigned int n = 0;
        for (unsigned int i = 0; i < tEntry.nValue; ++i)
            n += Align16(SizeOf(Data()[i]) * nV);
        t.nOffset = n;
        t.nStride = SizeOf(Data()[tEntry.nValue]);
    }
    return t;
}
