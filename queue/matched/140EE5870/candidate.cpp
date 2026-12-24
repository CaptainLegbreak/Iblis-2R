#include <atomic>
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

struct Here_140EE5870 {};
// Checks the place before it writes, as the engine's own operator does.
inline void* operator new(unsigned long long, void* pWhere, Here_140EE5870) noexcept { return pWhere; }
struct Shared_00000001405A5060;
struct SharedRef_00000001405A5060;
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
struct Counted_140EE5870
{
    void* pVtbl;                    // 0x00
    std::atomic<int> nRefs;         // 0x08
};
struct Ref_140EE5870
{
    Counted_140EE5870* p;           // 0x00
    Ref_140EE5870(const Ref_140EE5870& tOther) : p(tOther.p)
    {
        if (p)
            ++p->nRefs;
    }
    Ref_140EE5870& operator=(const Ref_140EE5870& tOther)
    {
        sub_00000001405AD780(reinterpret_cast<SharedRef_00000001405A5060*>(this), reinterpret_cast<Shared_00000001405A5060*>(tOther.p));
        return *this;
    }
};
struct Entry_140EE5870
{
    void* pValue;                   // 0x00
    Ref_140EE5870 tRef;             // 0x08
};


template <class T> inline void Swap_140EE5870(T& a, T& b);

struct EntryArray_140EE5870
{
    Entry_140EE5870* pData;         // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C

    bool sub_00000001407A5400(unsigned int nCapacity);   // 0x00000001407A5400

    void Absorb(EntryArray_140EE5870& tOther)
    {
        bool bSmaller = nSize < tOther.nSize;
        if (bSmaller)
        {
            Swap_140EE5870(pData, tOther.pData);
            Swap_140EE5870(nSize, tOther.nSize);
            Swap_140EE5870(nCapacity, tOther.nCapacity);
        }
        unsigned int nCount = tOther.nSize;
        bool bFits = nSize + nCount <= nCapacity;
        if (nCount && (bFits || sub_00000001407A5400(nSize + nCount)))
        {
            Entry_140EE5870* pSlot = pData + nSize;
            Entry_140EE5870* pEnd = pSlot + tOther.nSize;
            const long long nDelta = (char*)tOther.pData - (char*)pSlot;
            for (; pSlot < pEnd; ++pSlot)
                new (pSlot, Here_140EE5870()) Entry_140EE5870(*(Entry_140EE5870*)((char*)pSlot + nDelta));
            nSize += tOther.nSize;
        }
    }
};

template <class T> inline void Swap_140EE5870(T& a, T& b)
{
    T tTemp = a;
    a = b;
    b = tTemp;
}

struct Settings_140EE5870 : Settings_14077DC50
{
    char pad60[0x8];
    Ref_140EE5870 t68;   // 0x68  set when flag 1
    Ref_140EE5870 t70;   // 0x70  set when flag 2
    Ref_140EE5870 t78;   // 0x78  set when flag 4
    EntryArray_140EE5870 tEntries;  // 0x80
};

// 0x0000000140EE5870
void sub_0000000140EE5870(Settings_140EE5870* pThis, Settings_140EE5870* pOther)
{
    pThis->tEntries.Absorb(pOther->tEntries);
        if (pOther->nFlags & 4)
            pThis->t78 = pOther->t78;
        if (pOther->nFlags & 1)
            pThis->t68 = pOther->t68;
        if (pOther->nFlags & 2)
            pThis->t70 = pOther->t70;
        sub_000000014077DC50(pThis, pOther);
}
