#include <atomic>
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

struct Here_140F69BA0 {};
// Checks the place before it writes, as the engine's own operator does.
inline void* operator new(unsigned long long, void* pWhere, Here_140F69BA0) noexcept { return pWhere; }
struct Shared_0000000140614050;
struct SharedRef_0000000140614050;
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0
struct Counted_140F69BA0
{
    void* pVtbl;                    // 0x00
    std::atomic<int> nRefs;         // 0x08
};
struct Ref_140F69BA0
{
    Counted_140F69BA0* p;           // 0x00
    Ref_140F69BA0(const Ref_140F69BA0& tOther) : p(tOther.p)
    {
        if (p)
            ++p->nRefs;
    }
    Ref_140F69BA0& operator=(const Ref_140F69BA0& tOther)
    {
        sub_000000014061D0E0(reinterpret_cast<SharedRef_0000000140614050*>(this), reinterpret_cast<Shared_0000000140614050*>(tOther.p));
        return *this;
    }
};
struct Entry_140F69BA0
{
    void* pValue;                   // 0x00
    Ref_140F69BA0 tRef;             // 0x08
};


template <class T> inline void Swap_140F69BA0(T& a, T& b);

struct EntryArray_140F69BA0
{
    Entry_140F69BA0* pData;         // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C

    bool sub_0000000140816520(unsigned int nCapacity);   // 0x0000000140816520

    void Absorb(EntryArray_140F69BA0& tOther)
    {
        bool bSmaller = nSize < tOther.nSize;
        if (bSmaller)
        {
            Swap_140F69BA0(pData, tOther.pData);
            Swap_140F69BA0(nSize, tOther.nSize);
            Swap_140F69BA0(nCapacity, tOther.nCapacity);
        }
        unsigned int nCount = tOther.nSize;
        bool bFits = nSize + nCount <= nCapacity;
        if (nCount && (bFits || sub_0000000140816520(nSize + nCount)))
        {
            Entry_140F69BA0* pSlot = pData + nSize;
            Entry_140F69BA0* pEnd = pSlot + tOther.nSize;
            const long long nDelta = (char*)tOther.pData - (char*)pSlot;
            for (; pSlot < pEnd; ++pSlot)
                new (pSlot, Here_140F69BA0()) Entry_140F69BA0(*(Entry_140F69BA0*)((char*)pSlot + nDelta));
            nSize += tOther.nSize;
        }
    }
};

template <class T> inline void Swap_140F69BA0(T& a, T& b)
{
    T tTemp = a;
    a = b;
    b = tTemp;
}

struct Settings_140F69BA0 : Settings_1407EED70
{
    char pad60[0x8];
    Ref_140F69BA0 t68;   // 0x68  set when flag 1
    Ref_140F69BA0 t70;   // 0x70  set when flag 2
    Ref_140F69BA0 t78;   // 0x78  set when flag 4
    EntryArray_140F69BA0 tEntries;  // 0x80
};

// 0x0000000140F69BA0
void sub_0000000140F69BA0(Settings_140F69BA0* pThis, Settings_140F69BA0* pOther)
{
    pThis->tEntries.Absorb(pOther->tEntries);
        if (pOther->nFlags & 4)
            pThis->t78 = pOther->t78;
        if (pOther->nFlags & 1)
            pThis->t68 = pOther->t68;
        if (pOther->nFlags & 2)
            pThis->t70 = pOther->t70;
        sub_00000001407EED70(pThis, pOther);
}
