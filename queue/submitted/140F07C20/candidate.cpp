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

struct Entry_140F07C20
{
    void* aValues[3];               // 0x00
};

template <class T> inline void Swap_140F07C20(T& a, T& b);

struct EntryArray_140F07C20
{
    Entry_140F07C20* pData;         // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C

    bool sub_00000001407EFEA0(unsigned int nCapacity);   // 0x00000001407EFEA0

    void Absorb(EntryArray_140F07C20& tOther)
    {
        if (nSize < tOther.nSize)
        {
            Swap_140F07C20(pData, tOther.pData);
            Swap_140F07C20(nSize, tOther.nSize);
            Swap_140F07C20(nCapacity, tOther.nCapacity);
        }
        unsigned int nCount = tOther.nSize;
        if (nCount && (nSize + nCount <= nCapacity || sub_00000001407EFEA0(nSize + nCount)))
        {
            Entry_140F07C20* pSlot = &pData[nSize];
            Entry_140F07C20* pEnd = pSlot + tOther.nSize;
            for (Entry_140F07C20* pSource = tOther.pData; pSlot < pEnd; ++pSlot, ++pSource)
            {
                if (pSlot)
                    *pSlot = *pSource;
            }
            nSize += tOther.nSize;
        }
    }
};

template <class T> inline void Swap_140F07C20(T& a, T& b)
{
    T tTemp = a;
    a = b;
    b = tTemp;
}

struct Range_140F07C20
{
    int a[3];                       // 0x00
};

struct Settings_140F07C20 : Settings_1407EED70
{
    char pad60[0x8];
    Range_140F07C20 t68;   // 0x68  set when flag 1
    Range_140F07C20 t74;   // 0x74  set when flag 2
    Range_140F07C20 t80;   // 0x80  set when flag 4
    EntryArray_140F07C20 tEntries;  // 0x90
};

// 0x0000000140F07C20
void sub_0000000140F07C20(Settings_140F07C20* pThis, Settings_140F07C20* pOther)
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
        sub_00000001407EED70(pThis, pOther);
    }();
}
