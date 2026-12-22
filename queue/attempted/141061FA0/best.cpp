extern int g_0000000141D38140;      // 0x0000000141D38140

struct Span_141061FA0
{
    unsigned long long nAddress;    // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nSize;             // 0x0C

    Span_141061FA0() : nAddress(0), nCount(0), nSize(0) {}
    Span_141061FA0(unsigned long long a, unsigned int n, unsigned int s) { nSize = s; nAddress = a; nCount = n; }
};
struct Extent_1410CC2F0 { unsigned int nOffset; unsigned int nSize; };
struct Layout_141061FA0
{
    int nInfo;                      // 0x00 (relative +0x08): negative: heap
    int nPad;
    union {
        unsigned int* pHeap;
        unsigned int aInline[1];
    };                              // +0x08
    const unsigned int* Data() const
    {
        if (nInfo < 0)
            return pHeap;
        return reinterpret_cast<const unsigned int*>((reinterpret_cast<unsigned long long>(this) + 11) & ~3ull);
    }
};
void sub_00000001410CC2F0(Layout_141061FA0* pLayout, Extent_1410CC2F0* pExtent); // 0x1410CC2F0

struct Object_141061FA0
{
    unsigned long long nBase;       // 0x00 (low 4 bits: tag)
    Layout_141061FA0 tLayout;       // 0x08
    char unk0x18[0x1C];
    unsigned int nCount;            // 0x34
    char unk0x38[4];
    unsigned int nFlags;            // 0x3C

    Span_141061FA0 sub_0000000141061FA0();
};

// 0x141061FA0
Span_141061FA0 Object_141061FA0::sub_0000000141061FA0()
{
    Object_141061FA0* pObject = this;
    unsigned int nFlags = pObject->nFlags;
    if (!(nFlags & 4))
        return Span_141061FA0();
    unsigned int nIndex = (nFlags >> 1) & 1;
    if (nIndex == static_cast<unsigned int>(g_0000000141D38140))
        return Span_141061FA0();
    unsigned int nCount = pObject->nCount;
    if (nCount) {
        const unsigned int* pData = pObject->tLayout.nInfo < 0
            ? pObject->tLayout.pHeap
            : reinterpret_cast<const unsigned int*>((reinterpret_cast<unsigned long long>(pObject) + 19) & ~3ull);
        unsigned int nEntry = pData[nIndex];
        if ((nEntry & 3) == 2 && (nEntry & 0x1C) == 0x1C) {
            Extent_1410CC2F0 tExtent;
            sub_00000001410CC2F0(&pObject->tLayout, &tExtent);
            return Span_141061FA0((pObject->nBase & ~0xFull) + tExtent.nOffset, nCount, tExtent.nSize);
        }
    }
    unsigned int nZero = 0;
    return Span_141061FA0(nZero, nZero, nZero);
}
