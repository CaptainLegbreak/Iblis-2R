#include <intrin.h>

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

// A cell of three coordinates and its number, negative in an empty slot.
struct Range_141078DE0
{
    int a[4];
};
extern Range_141078DE0 g_0000000141D38348;   // 0x0000000141D38348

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

inline bool SameCell(const int* pA, const int* pB)
{
    for (unsigned int i = 0; i < 3; ++i)
    {
        if (pA[i] != pB[i])
            return false;
    }
    return true;
}

struct Table_141079510
{
    Range_141078DE0* pSlots;                // 0x00
    unsigned int nCapacity;                 // 0x08
    unsigned int nUsed;                     // 0x0C

    Table_141079510() : pSlots(nullptr), nCapacity(0), nUsed(0) {}
    ~Table_141079510() { Free(pSlots); }

    __forceinline bool Allocate(unsigned int nCount)
    {
        struct { unsigned long long v; } nLeft = { nCount };   // non-original: a one-member struct decides the register
        pSlots = static_cast<Range_141078DE0*>(::Allocate(nLeft.v * sizeof(Range_141078DE0), 16));
        if (!pSlots)
            return false;
        nCapacity = nCount;
        Range_141078DE0* p = pSlots;
        for (; nLeft.v; --nLeft.v, ++p)
            new (p) Range_141078DE0(g_0000000141D38348);
        return true;
    }

    __forceinline unsigned int Insert(const Range_141078DE0& tValue)
    {
        const unsigned int nMask = nCapacity - 1;
        unsigned int nSlot = ((tValue.a[1] * 0x12740A5) ^ (tValue.a[2] * 0x4F9FFB7) ^ (tValue.a[0] * 0x466F45D)) & nMask;
        unsigned int nProbe = 0;
        for (const Range_141078DE0* p = &pSlots[nSlot]; p->a[3] >= 0; p = &pSlots[nSlot])
        {
            if (SameCell(p->a, tValue.a))
                return nSlot;
            ++nProbe;
            nSlot = (nSlot + nProbe) & nMask;
        }
        pSlots[nSlot] = tValue;
        ++nUsed;
        return nSlot;
    }

    bool sub_0000000141079510(unsigned int nCount);
};

// Moves the table's live cells into a new table of at least nCount slots.
// 0x0000000141079510
bool Table_141079510::sub_0000000141079510(unsigned int nCount)
{
    Table_141079510 tNew;
    struct { unsigned int v; } nWanted = { nCount };   // non-original: a one-member struct decides the register
    if (nCount)
    {
        nCount = RoundUpPow2(nCount);
        if (!tNew.Allocate(nCount) || nCount < nWanted.v)
            return false;
    }
    for (unsigned int i = 0; i < nCapacity; ++i)
    {
        const Range_141078DE0& tValue = pSlots[i];
        if (tValue.a[3] >= 0 && tNew.Insert(tValue) == (unsigned int)g_0000000141D38140)
            return false;
    }
    Range_141078DE0* pOld = pSlots;
    pSlots = tNew.pSlots;
    tNew.pSlots = pOld;
    nCapacity = tNew.nCapacity;
    nUsed = tNew.nUsed;
    return true;
}
