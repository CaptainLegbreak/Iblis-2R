#include <intrin.h>
#include <stdint.h>

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called, with the size, the alignment and the flags, since it stands in for the hook
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern int g_0000000141D38140;   // 0x0000000141D38140

// A key, 0 in an empty slot, and its values.
struct Entry_1407F7C10
{
    int a[4];
};
extern Entry_1407F7C10 g_0000000142068568;   // 0x0000000142068568

inline void* Allocate(unsigned long long nSize, unsigned long long nAlign)
{
    if (!nSize)
        return nullptr;
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}
inline void Free(void* pMemory)
{
    if (pMemory)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pMemory, 0);
        else
            sub_00000001407E3030(pMemory, 0);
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

uint32_t sub_00000001407E73C0(const void* key, uint32_t len, uint32_t seed);   // 0x00000001407E73C0
struct Table_1407F7C10
{
    Entry_1407F7C10* pSlots;                // 0x00
    unsigned int nCapacity;                 // 0x08
    unsigned int nUsed;                     // 0x0C

    Table_1407F7C10() : pSlots(nullptr), nCapacity(0), nUsed(0) {}
    ~Table_1407F7C10() { Free(pSlots); }

    __forceinline bool Allocate(unsigned int nCount)
    {
        unsigned long long nLeft = nCount;
        pSlots = static_cast<Entry_1407F7C10*>(::Allocate(nLeft * sizeof(Entry_1407F7C10), 16));
        if (!pSlots)
            return false;
        nCapacity = nCount;
        Entry_1407F7C10* p = pSlots;
        for (; nLeft; --nLeft, ++p)
            new (p) Entry_1407F7C10(g_0000000142068568);
        return true;
    }

    __forceinline unsigned int Insert(const Entry_1407F7C10& tValue, int nKey)
    {
        const unsigned int nMask = nCapacity - 1;
        unsigned int nSlot = sub_00000001407E73C0(&tValue.a[0], 4, 4) & nMask;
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

    bool sub_00000001407F7C10(unsigned int nCount);
};

// Moves the table's entries into a new table of at least nCount slots.
// 0x00000001407F7C10
bool Table_1407F7C10::sub_00000001407F7C10(unsigned int nWanted)
{
    unsigned int nCount = nWanted;
    Table_1407F7C10 tNew;
    if (nCount)
    {
        nCount = RoundUpPow2(nCount);
        if (!tNew.Allocate(nCount) || nCount < nWanted)
            return false;
    }
    for (unsigned int i = 0; i < nCapacity; ++i)
    {
        const Entry_1407F7C10& tValue = pSlots[i];
        const int nKey = tValue.a[0];
        if (nKey != 0 && tNew.Insert(tValue, nKey) == (unsigned int)g_0000000141D38140)
            return false;
    }
    Entry_1407F7C10* pOld = pSlots;
    pSlots = tNew.pSlots;
    tNew.pSlots = pOld;
    nCapacity = tNew.nCapacity;
    nUsed = tNew.nUsed;
    return true;
}
