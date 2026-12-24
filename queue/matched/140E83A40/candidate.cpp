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

struct Entry_140E83A40
{
    void* aValues[2];               // 0x00
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

template <class T> inline void Swap_140E83A40(T& a, T& b);

struct EntryArray_140E83A40
{
    Entry_140E83A40* pData;         // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C

    bool sub_00000001407A5400(unsigned int nCapacity);   // 0x00000001407A5400

    void Absorb(EntryArray_140E83A40& tOther)
    {
        if (nSize < tOther.nSize)
        {
            Swap_140E83A40(pData, tOther.pData);
            Swap_140E83A40(nSize, tOther.nSize);
            Swap_140E83A40(nCapacity, tOther.nCapacity);
        }
        unsigned int nCount = tOther.nSize;
        if (nCount && (nSize + nCount <= nCapacity || sub_00000001407A5400(nSize + nCount)))
        {
            Entry_140E83A40* pSlot = &pData[nSize];
            Entry_140E83A40* pEnd = pSlot + tOther.nSize;
            for (Entry_140E83A40* pSource = tOther.pData; pSlot < pEnd; ++pSlot, ++pSource)
            {
                new (pSlot) Entry_140E83A40(*pSource);
            }
            nSize += tOther.nSize;
        }
    }
};

template <class T> inline void Swap_140E83A40(T& a, T& b)
{
    T tTemp = a;
    a = b;
    b = tTemp;
}

struct Settings_140E83A40 : Settings_14077DC50
{
    char pad60[0x8];
    bool t68;   // 0x68  set when flag 1
    bool t69;   // 0x69  set when flag 2
    bool t6A;   // 0x6A  set when flag 4
    EntryArray_140E83A40 tEntries;  // 0x70
};

// 0x0000000140E83A40
void sub_0000000140E83A40(Settings_140E83A40* pThis, Settings_140E83A40* pOther)
{
    pThis->tEntries.Absorb(pOther->tEntries);
    // non-original: a lambda around the rest; its copies give the values the original's registers
    [&, pOther]() mutable
    {
        if (pOther->nFlags & 4)
            pThis->t6A = pOther->t6A;
        if (pOther->nFlags & 1)
            pThis->t68 = pOther->t68;
        if (pOther->nFlags & 2)
            pThis->t69 = pOther->t69;
        sub_000000014077DC50(pThis, pOther);
    }();
}
