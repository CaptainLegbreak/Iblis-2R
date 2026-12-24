extern int g_0000000141C48F60;      // 0x0000000141C48F60

struct Span_140FDDCD0
{
    unsigned long long nAddress;    // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nSize;             // 0x0C

    Span_140FDDCD0() : nAddress(0), nCount(0), nSize(0) {}
    Span_140FDDCD0(unsigned long long a, unsigned int n, unsigned int s) { nSize = s; nAddress = a; nCount = n; }
};
struct Extent_141048020 { unsigned int nOffset; unsigned int nSize; };
struct Layout_140FDDCD0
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
void sub_0000000141048020(Layout_140FDDCD0* pLayout, Extent_141048020* pExtent); // 0x141048020

struct Object_140FDDCD0
{
    unsigned long long nBase;       // 0x00 (low 4 bits: tag)
    Layout_140FDDCD0 tLayout;       // 0x08
    char unk0x18[0x1C];
    unsigned int nCount;            // 0x34
    char unk0x38[4];
    unsigned int nFlags;            // 0x3C

    Span_140FDDCD0 sub_0000000140FDDCD0();
};

// 0x140FDDCD0
Span_140FDDCD0 Object_140FDDCD0::sub_0000000140FDDCD0()
{
    Object_140FDDCD0* pObject = this;
    unsigned int nFlags = pObject->nFlags;
    if (!(nFlags & 4))
        return Span_140FDDCD0();
    unsigned int nIndex = (nFlags >> 1) & 1;
    if (nIndex == static_cast<unsigned int>(g_0000000141C48F60))
        return Span_140FDDCD0();
    unsigned int nCount = pObject->nCount;
    if (nCount) {
        const unsigned int* pData = pObject->tLayout.nInfo < 0
            ? pObject->tLayout.pHeap
            : reinterpret_cast<const unsigned int*>((reinterpret_cast<unsigned long long>(pObject) + 19) & ~3ull);
        unsigned int nEntry = pData[nIndex];
        if ((nEntry & 3) == 2 && (nEntry & 0x1C) == 0x1C) {
            Extent_141048020 tExtent;
            sub_0000000141048020(&pObject->tLayout, &tExtent);
            return Span_140FDDCD0((pObject->nBase & ~0xFull) + tExtent.nOffset, nCount, tExtent.nSize);
        }
    }
    unsigned int nZero = 0;
    return Span_140FDDCD0(nZero, nZero, nZero);
}
