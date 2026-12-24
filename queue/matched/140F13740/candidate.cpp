// iblis: std:c++17
// Merges another settings block into this one: the larger list of entries keeps its storage and the other's entries
// are appended to it, the three optional values the source sets are copied, then the base fields are merged.
struct Pair_14077DC50
{
    void* p0;   // 0x00
    void* p8;   // 0x08
};

struct Settings_14077DC50
{
    unsigned int nFlags;        // 0x00
    char pad04[0x4];
    Pair_14077DC50 tPair08;     // 0x08
    Pair_14077DC50 tPair18;     // 0x18
    Pair_14077DC50 tPair28;     // 0x28
    Pair_14077DC50 tPair38;     // 0x38
    char pad48[0x8];
    int n50;                    // 0x50
    char pad54[0x4];
    void* p58;                  // 0x58
};

void sub_000000014077DC50(Settings_14077DC50* pThis, const Settings_14077DC50* pOther);   // 0x000000014077DC50

struct Entry_140F13740
{
    void* aValues[2];               // 0x00
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

template <class T> inline void Swap_140F13740(T& a, T& b);

struct EntryArray_140F13740
{
    Entry_140F13740* pData;         // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C

    bool sub_00000001407A5400(unsigned int nCapacity);   // 0x00000001407A5400

    void Absorb(EntryArray_140F13740& tOther)
    {
        if (nSize < tOther.nSize)
        {
            Swap_140F13740(pData, tOther.pData);
            Swap_140F13740(nSize, tOther.nSize);
            Swap_140F13740(nCapacity, tOther.nCapacity);
        }
        unsigned int nCount = tOther.nSize;
        if (nCount && (nSize + nCount <= nCapacity || sub_00000001407A5400(nSize + nCount)))
        {
            Entry_140F13740* pSlot = &pData[nSize];
            Entry_140F13740* pEnd = pSlot + tOther.nSize;
            for (Entry_140F13740* pSource = tOther.pData; pSlot < pEnd; ++pSlot, ++pSource)
            {
                new (pSlot) Entry_140F13740(*pSource);
            }
            nSize += tOther.nSize;
        }
    }
};

template <class T> inline void Swap_140F13740(T& a, T& b)
{
    T tTemp = a;
    a = b;
    b = tTemp;
}

struct Settings_140F13740 : Settings_14077DC50
{
    char pad60[0x8];
    long long t68;   // 0x68  set when flag 1
    long long t70;   // 0x70  set when flag 2
    long long t78;   // 0x78  set when flag 4
    EntryArray_140F13740 tEntries;  // 0x80
};

// 0x0000000140F13740
void sub_0000000140F13740(Settings_140F13740* pThis, Settings_140F13740* pOther)
{
    [&]() { pThis->tEntries.Absorb(pOther->tEntries); }();
    // non-original: a lambda around the rest; its copies give the values the original's registers
    [&, pOther]() mutable
    {
        if (pOther->nFlags & 4)
            pThis->t78 = pOther->t78;
        if (pOther->nFlags & 1)
            pThis->t68 = pOther->t68;
        if (pOther->nFlags & 2)
            pThis->t70 = pOther->t70;
        sub_000000014077DC50(pThis, pOther);
    }();
}
