// iblis: std:c++17
// Merges another settings block into this one: the larger list of entries keeps its storage and the other's entries
// are appended to it, the three optional values the source sets are copied, then the base fields are merged.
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

struct Entry_140F07D70
{
    void* aValues[2];               // 0x00
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

template <class T> inline void Swap_140F07D70(T& a, T& b);

struct EntryArray_140F07D70
{
    Entry_140F07D70* pData;         // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C

    bool sub_0000000140816520(unsigned int nCapacity);   // 0x0000000140816520

    void Absorb(EntryArray_140F07D70& tOther)
    {
        if (nSize < tOther.nSize)
        {
            Swap_140F07D70(pData, tOther.pData);
            Swap_140F07D70(nSize, tOther.nSize);
            Swap_140F07D70(nCapacity, tOther.nCapacity);
        }
        unsigned int nCount = tOther.nSize;
        if (nCount && (nSize + nCount <= nCapacity || sub_0000000140816520(nSize + nCount)))
        {
            Entry_140F07D70* pSlot = &pData[nSize];
            Entry_140F07D70* pEnd = pSlot + tOther.nSize;
            for (Entry_140F07D70* pSource = tOther.pData; pSlot < pEnd; ++pSlot, ++pSource)
            {
                new (pSlot) Entry_140F07D70(*pSource);
            }
            nSize += tOther.nSize;
        }
    }
};

template <class T> inline void Swap_140F07D70(T& a, T& b)
{
    T tTemp = a;
    a = b;
    b = tTemp;
}

struct Settings_140F07D70 : Settings_1407EED70
{
    char pad60[0x8];
    bool t68;   // 0x68  set when flag 1
    bool t69;   // 0x69  set when flag 2
    bool t6A;   // 0x6A  set when flag 4
    EntryArray_140F07D70 tEntries;  // 0x70
};

// 0x0000000140F07D70
void sub_0000000140F07D70(Settings_140F07D70* pThis, Settings_140F07D70* pOther)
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
        sub_00000001407EED70(pThis, pOther);
    }();
}
