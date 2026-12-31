// Two tables of 1090 40-bit big-endian values guarded by a state word: 2 while an entry is being written, 1 after.
struct Table_140AF7BB0
{
    int nState;                             // 0x00
    unsigned int nCount;                    // 0x04
    unsigned int nIndex;                    // 0x08
    char pad0C[4];
    unsigned long long nOldSecond;          // 0x10
    unsigned long long nOldFirst;           // 0x18
    unsigned char aFirst[1090][5];          // 0x20
    unsigned char aSecond[1090][5];         // 0x156A
};
// Where a stored item lies: a 40-bit big-endian offset and a 32-bit little-endian size.
struct Span_140AF79C0
{
    unsigned char aOffset[5];               // 0x00
    unsigned char aSize[4];                 // 0x05
};

// Size classes, two for each power of two.
extern const unsigned long long g_00000001415C1A50[52];   // 0x00000001415C1A50

inline unsigned long long Read40_140AF7BB0(const unsigned char* p)
{
    unsigned long long n = 0;
    for (unsigned int i = 0; i < 5; ++i)
        n = (n << 8) | p[i];
    return n;
}
inline unsigned int ReadSize(const unsigned char* p)
{
    unsigned int n = 0;
    for (int i = 3; i >= 0; --i)
        n = (n << 8) | p[i];
    return n;
}
inline void Write40_140AF7BB0(unsigned char* p, unsigned long long n)
{
    for (int i = 4; i >= 0; --i)
    {
        p[i] = (unsigned char)n;
        n >>= 8;
    }
}
inline unsigned int GetSizeClass(unsigned long long nSize)
{
    unsigned int i = 0;
    for (; i < 52; ++i)
    {
        if (g_00000001415C1A50[i] > nSize)
            break;
    }
    return i - 1;
}
inline void AddFreeSpan(Table_140AF7BB0* pTable, unsigned long long nOffset, unsigned long long nSize)
{
    Write40_140AF7BB0(pTable->aFirst[pTable->nCount], nSize);
    Write40_140AF7BB0(pTable->aSecond[pTable->nCount], nOffset);
    ++pTable->nCount;
}

// Walks the gaps between the spans (sorted by offset), cut at each 1 GB boundary: the first pass counts them by size
// class, the second adds as many of each class as the count allows to the table.
// 0x0000000140AF79C0
void sub_0000000140AF79C0(Table_140AF7BB0* pTable, const Span_140AF79C0* const* ppSpans, unsigned int nSpans, bool bAdd, unsigned int* pCounts)
{
    if (!nSpans)
        return;
    unsigned long long nPos = 0;
    for (unsigned int i = 0; i < nSpans; ++i)
    {
        const unsigned long long nStart = Read40_140AF7BB0(ppSpans[i]->aOffset);
        const unsigned long long nEnd = nStart + ReadSize(ppSpans[i]->aSize);
        while (nPos < nStart)
        {
            unsigned long long nNext = (nPos + 0x40000000) & ~0x3FFFFFFFull;
            if (nNext <= nPos || nNext > nStart)
                nNext = nStart;
            const unsigned long long nSize = nNext - nPos;
            if (nSize >= 0x40)
            {
                const unsigned int nClass = GetSizeClass(nSize);
                if (!bAdd)
                {
                    ++pCounts[nClass];
                }
                else if (pCounts[nClass])
                {
                    --pCounts[nClass];
                    AddFreeSpan(pTable, nPos, nSize);
                }
            }
            nPos = nNext;
        }
        if (nEnd > nPos)
            nPos = nEnd;
    }
}
