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

struct Entry_140E837C0
{
    void* aValues[2];               // 0x00
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

template <class T> inline void Swap_140E837C0(T& a, T& b);

struct EntryArray_140E837C0
{
    Entry_140E837C0* pData;         // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C

    bool sub_00000001407A5400(unsigned int nCapacity);   // 0x00000001407A5400

    void Absorb(EntryArray_140E837C0& tOther)
    {
        if (nSize < tOther.nSize)
        {
            Swap_140E837C0(pData, tOther.pData);
            Swap_140E837C0(nSize, tOther.nSize);
            Swap_140E837C0(nCapacity, tOther.nCapacity);
        }
        unsigned int nCount = tOther.nSize;
        if (nCount && (nSize + nCount <= nCapacity || sub_00000001407A5400(nSize + nCount)))
        {
            Entry_140E837C0* pSlot = &pData[nSize];
            Entry_140E837C0* pEnd = pSlot + tOther.nSize;
            for (Entry_140E837C0* pSource = tOther.pData; pSlot < pEnd; ++pSlot, ++pSource)
            {
                new (pSlot) Entry_140E837C0(*pSource);
            }
            nSize += tOther.nSize;
        }
    }
};

template <class T> inline void Swap_140E837C0(T& a, T& b)
{
    T tTemp = a;
    a = b;
    b = tTemp;
}

struct Settings_140E837C0 : Settings_14077DC50
{
    char pad60[0x8];
    int t68;   // 0x68  set when flag 1
    int t6C;   // 0x6C  set when flag 2
    int t70;   // 0x70  set when flag 4
    EntryArray_140E837C0 tEntries;  // 0x78
};

// 0x0000000140E837C0
void sub_0000000140E837C0(Settings_140E837C0* pThis, Settings_140E837C0* pOther)
{
    pThis->tEntries.Absorb(pOther->tEntries);
    // non-original: a lambda around the rest; its copies give the values the original's registers
    [&, pOther]() mutable
    {
        if (pOther->nFlags & 4)
            pThis->t70 = pOther->t70;
        if (pOther->nFlags & 1)
            pThis->t68 = pOther->t68;
        if (pOther->nFlags & 2)
            pThis->t6C = pOther->t6C;
        sub_000000014077DC50(pThis, pOther);
    }();
}
