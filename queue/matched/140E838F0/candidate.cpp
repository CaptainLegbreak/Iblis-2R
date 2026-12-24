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

struct Entry_140E838F0
{
    void* aValues[3];               // 0x00
};

template <class T> inline void Swap_140E838F0(T& a, T& b);

struct EntryArray_140E838F0
{
    Entry_140E838F0* pData;         // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C

    bool sub_000000014077ED80(unsigned int nCapacity);   // 0x000000014077ED80

    void Absorb(EntryArray_140E838F0& tOther)
    {
        if (nSize < tOther.nSize)
        {
            Swap_140E838F0(pData, tOther.pData);
            Swap_140E838F0(nSize, tOther.nSize);
            Swap_140E838F0(nCapacity, tOther.nCapacity);
        }
        unsigned int nCount = tOther.nSize;
        if (nCount && (nSize + nCount <= nCapacity || sub_000000014077ED80(nSize + nCount)))
        {
            Entry_140E838F0* pSlot = &pData[nSize];
            Entry_140E838F0* pEnd = pSlot + tOther.nSize;
            for (Entry_140E838F0* pSource = tOther.pData; pSlot < pEnd; ++pSlot, ++pSource)
            {
                if (pSlot)
                    *pSlot = *pSource;
            }
            nSize += tOther.nSize;
        }
    }
};

template <class T> inline void Swap_140E838F0(T& a, T& b)
{
    T tTemp = a;
    a = b;
    b = tTemp;
}

struct Range_140E838F0
{
    int a[3];                       // 0x00
};

struct Settings_140E838F0 : Settings_14077DC50
{
    char pad60[0x8];
    Range_140E838F0 t68;   // 0x68  set when flag 1
    Range_140E838F0 t74;   // 0x74  set when flag 2
    Range_140E838F0 t80;   // 0x80  set when flag 4
    EntryArray_140E838F0 tEntries;  // 0x90
};

// 0x0000000140E838F0
void sub_0000000140E838F0(Settings_140E838F0* pThis, Settings_140E838F0* pOther)
{
    [&]() { pThis->tEntries.Absorb(pOther->tEntries); }();
    // non-original: a lambda around the rest; its copies give the values the original's registers
    [&, pOther]() mutable
    {
        if (pOther->nFlags & 4)
            pThis->t80 = pOther->t80;
        if (pOther->nFlags & 1)
            pThis->t68 = pOther->t68;
        if (pOther->nFlags & 2)
            pThis->t74 = pOther->t74;
        sub_000000014077DC50(pThis, pOther);
    }();
}
