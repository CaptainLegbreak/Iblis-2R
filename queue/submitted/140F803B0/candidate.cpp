// iblis: std:c++17
// Merges another settings block into this one: the larger list of entries keeps its storage and the other's entries
// are appended to it, the three optional ranges the source sets are copied, then the base fields are merged.
struct Pair_1407EED70
{
    void* p0;   // 0x00
    void* p8;   // 0x08
};

struct Settings_1407EED70
{
    unsigned int nFlags;        // 0x00
    char pad04[0x4];
    Pair_1407EED70 tPair08;     // 0x08
    Pair_1407EED70 tPair18;     // 0x18
    Pair_1407EED70 tPair28;     // 0x28
    Pair_1407EED70 tPair38;     // 0x38
    char pad48[0x8];
    int n50;                    // 0x50
    char pad54[0x4];
    void* p58;                  // 0x58
};

void sub_00000001407EED70(Settings_1407EED70* pThis, const Settings_1407EED70* pOther);   // 0x00000001407EED70

struct Entry_140F803B0
{
    void* aValues[3];               // 0x00
};

template <class T> inline void Swap_140F803B0(T& a, T& b);

struct EntryArray_140F803B0
{
    Entry_140F803B0* pData;         // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C

    bool sub_00000001407EFEA0(unsigned int nCapacity);   // 0x00000001407EFEA0

    void Absorb(EntryArray_140F803B0& tOther)
    {
        if (nSize < tOther.nSize)
        {
            Swap_140F803B0(pData, tOther.pData);
            Swap_140F803B0(nSize, tOther.nSize);
            Swap_140F803B0(nCapacity, tOther.nCapacity);
        }
        unsigned int nCount = tOther.nSize;
        if (nCount && (nSize + nCount <= nCapacity || sub_00000001407EFEA0(nSize + nCount)))
        {
            Entry_140F803B0* pSlot = &pData[nSize];
            Entry_140F803B0* pEnd = pSlot + tOther.nSize;
            for (Entry_140F803B0* pSource = tOther.pData; pSlot < pEnd; ++pSlot, ++pSource)
            {
                if (pSlot)
                    *pSlot = *pSource;
            }
            nSize += tOther.nSize;
        }
    }
};

template <class T> inline void Swap_140F803B0(T& a, T& b)
{
    T tTemp = a;
    a = b;
    b = tTemp;
}

struct Range_140F803B0
{
    void* pBegin;                   // 0x00
    void* pEnd;                     // 0x08
};

struct Settings_140F803B0 : Settings_1407EED70
{
    char pad60[0x8];
    Range_140F803B0 tRange68;       // 0x68  set when flag 1
    Range_140F803B0 tRange78;       // 0x78  set when flag 2
    Range_140F803B0 tRange88;       // 0x88  set when flag 4
    EntryArray_140F803B0 tEntries;  // 0x98
};

// 0x0000000140F803B0
void sub_0000000140F803B0(Settings_140F803B0* pThis, Settings_140F803B0* pOther)
{
    [&]() { pThis->tEntries.Absorb(pOther->tEntries); }();
    // non-original: a lambda around the rest; its copies give the values the original's registers
    [&, pOther]() mutable
    {
        if (pOther->nFlags & 4)
            pThis->tRange88 = pOther->tRange88;
        if (pOther->nFlags & 1)
            pThis->tRange68 = pOther->tRange68;
        if (pOther->nFlags & 2)
            pThis->tRange78 = pOther->tRange78;
        sub_00000001407EED70(pThis, pOther);
    }();
}
