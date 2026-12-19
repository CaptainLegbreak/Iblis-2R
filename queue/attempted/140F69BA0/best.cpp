// Merges another settings block into this one: the larger list of shared entries keeps its storage and the other's
// entries are appended with a reference each, the three shared objects the source sets are assigned, then the base
// fields are merged.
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

extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};

void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

struct Array_140816520
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};

bool sub_0000000140816520(Array_140816520* pArray, unsigned int nCount);   // 0x0000000140816520

struct Entry_140F69BA0
{
    void* pValue;                           // 0x00
    Shared_0000000140614050* pShared;       // 0x08

    Entry_140F69BA0(const Entry_140F69BA0& tOther) : pValue(tOther.pValue), pShared(tOther.pShared)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
    }
};

inline void* operator new(unsigned long long, void* p) { return p; }

template <class T> inline void Swap_140F69BA0(T& a, T& b)
{
    T tTemp = a;
    a = b;
    b = tTemp;
}

struct Settings_140F69BA0 : Settings_1407EED70
{
    char pad60[0x8];
    SharedRef_0000000140614050 tRef68;      // 0x68  set when flag 1
    SharedRef_0000000140614050 tRef70;      // 0x70  set when flag 2
    SharedRef_0000000140614050 tRef78;      // 0x78  set when flag 4
    Array_140816520 tEntries;               // 0x80
};

// 0x0000000140F69BA0
void sub_0000000140F69BA0(Settings_140F69BA0* pThis, Settings_140F69BA0* pOther)
{
    Array_140816520* pEntries = &pThis->tEntries;
    if (pEntries->nSize < pOther->tEntries.nSize)
    {
        Swap_140F69BA0(pEntries->pData, pOther->tEntries.pData);
        Swap_140F69BA0(pEntries->nSize, pOther->tEntries.nSize);
        Swap_140F69BA0(pEntries->nCapacity, pOther->tEntries.nCapacity);
    }
    unsigned int nCount = pOther->tEntries.nSize;
    if (nCount && (pEntries->nSize + nCount <= pEntries->nCapacity || sub_0000000140816520(pEntries, pEntries->nSize + nCount)))
    {
        Entry_140F69BA0* pSlot = (Entry_140F69BA0*)pEntries->pData + pEntries->nSize;
        Entry_140F69BA0* pEnd = pSlot + pOther->tEntries.nSize;
        for (Entry_140F69BA0* pSource = (Entry_140F69BA0*)pOther->tEntries.pData; pSlot < pEnd; ++pSlot, ++pSource)
            new (pSlot) Entry_140F69BA0(*pSource);
        pEntries->nSize += pOther->tEntries.nSize;
    }
    if (pOther->nFlags & 4)
        sub_000000014061D0E0(&pThis->tRef78, pOther->tRef78.pShared);
    if (pOther->nFlags & 1)
        sub_000000014061D0E0(&pThis->tRef68, pOther->tRef68.pShared);
    if (pOther->nFlags & 2)
        sub_000000014061D0E0(&pThis->tRef70, pOther->tRef70.pShared);
    sub_00000001407EED70(pThis, pOther);
}
