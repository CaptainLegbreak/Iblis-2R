#include <intrin.h>
#include <stdint.h>

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called, with the size, the alignment and the flags, since it stands in for the hook
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern int g_0000000141C48F60;   // 0x0000000141C48F60

// A key, 0 in an empty slot, and its values.
struct Entry_140786AF0
{
    int a[4];
};
extern Entry_140786AF0 g_0000000141F78F78;   // 0x0000000141F78F78

inline void* Allocate(unsigned long long nSize, unsigned long long nAlign)
{
    if (!nSize)
        return nullptr;
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}
inline void Free(void* pMemory)
{
    if (pMemory)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pMemory, 0);
        else
            sub_0000000140771F10(pMemory, 0);
    }
}
inline unsigned int RoundUpPow2(unsigned int n)
{
    if (!(n & (n - 1)))
        return n;
    const unsigned int nNext = n + 1;
    unsigned long nBit;
    if (!_BitScanReverse(&nBit, n))
        nBit = (unsigned long)-1;
    return (unsigned int)(nNext != 0) << (nBit + 1);
}

uint32_t sub_00000001407762A0(const void* key, uint32_t len, uint32_t seed);   // 0x00000001407762A0
struct Table_140786AF0
{
    Entry_140786AF0* pSlots;                // 0x00
    unsigned int nCapacity;                 // 0x08
    unsigned int nUsed;                     // 0x0C

    Table_140786AF0() : pSlots(nullptr), nCapacity(0), nUsed(0) {}
    ~Table_140786AF0() { Free(pSlots); }

    __forceinline bool Allocate(unsigned int nCount)
    {
        unsigned long long nLeft = nCount;
        pSlots = static_cast<Entry_140786AF0*>(::Allocate(nLeft * sizeof(Entry_140786AF0), 16));
        if (!pSlots)
            return false;
        nCapacity = nCount;
        Entry_140786AF0* p = pSlots;
        for (; nLeft; --nLeft, ++p)
            new (p) Entry_140786AF0(g_0000000141F78F78);
        return true;
    }

    __forceinline unsigned int Insert(const Entry_140786AF0& tValue, int nKey)
    {
        const unsigned int nMask = nCapacity - 1;
        unsigned int nSlot = sub_00000001407762A0(&tValue.a[0], 4, 4) & nMask;
        unsigned int nProbe = 0;
        while (pSlots[nSlot].a[0] != 0)
        {
            if (pSlots[nSlot].a[0] == nKey)
                return nSlot;
            ++nProbe;
            nSlot = (nSlot + nProbe) & nMask;
        }
        pSlots[nSlot] = tValue;
        ++nUsed;
        return nSlot;
    }

    bool sub_0000000140786AF0(unsigned int nCount);
};

// Moves the table's entries into a new table of at least nCount slots.
// 0x0000000140786AF0
bool Table_140786AF0::sub_0000000140786AF0(unsigned int nWanted)
{
    unsigned int nCount = nWanted;
    Table_140786AF0 tNew;
    if (nCount)
    {
        nCount = RoundUpPow2(nCount);
        if (!tNew.Allocate(nCount) || nCount < nWanted)
            return false;
    }
    for (unsigned int i = 0; i < nCapacity; ++i)
    {
        const Entry_140786AF0& tValue = pSlots[i];
        const int nKey = tValue.a[0];
        if (nKey != 0 && tNew.Insert(tValue, nKey) == (unsigned int)g_0000000141C48F60)
            return false;
    }
    Entry_140786AF0* pOld = pSlots;
    pSlots = tNew.pSlots;
    tNew.pSlots = pOld;
    nCapacity = tNew.nCapacity;
    nUsed = tNew.nUsed;
    return true;
}
