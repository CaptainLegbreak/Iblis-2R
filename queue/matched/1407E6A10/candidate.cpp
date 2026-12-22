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

struct Entry_1407E6A10
{
    void* pText;                            // 0x00
    unsigned int nHash;                     // 0x08
    unsigned int unk0x0C;
};
struct Pool_1407E6A10
{
    char unk0x00[0x18];
    Entry_1407E6A10** ppPages;              // 0x18
};
extern void* g_0000000141DE8030;   // 0x0000000141DE8030
extern int g_0000000141D38140;   // 0x0000000141D38140
extern int g_0000000141D38270;   // 0x0000000141D38270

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

struct Table_1407E6A10
{
    int* pSlots;                            // 0x00
    unsigned int nCapacity;                 // 0x08
    unsigned int nUsed;                     // 0x0C

    Table_1407E6A10() : pSlots(nullptr), nCapacity(0), nUsed(0) {}
    ~Table_1407E6A10() { Free(pSlots); }
    __forceinline bool Allocate(unsigned int nCount)
    {
        struct { unsigned long long v; } nLeft = { nCount };   // non-original: a one-member struct decides the register
        pSlots = static_cast<int*>(::Allocate(nLeft.v * 4, 16));
        if (!pSlots)
            return false;
        nCapacity = nCount;
        int* p = pSlots;
        for (; nLeft.v; --nLeft.v, ++p)
            new (p) int(g_0000000141D38270);
        return true;
    }
    __forceinline unsigned int Insert(Pool_1407E6A10* pPool, int nValue)
    {
        const unsigned int nMask = nCapacity - 1;
        const unsigned int nIndex = (unsigned int)nValue;
        unsigned int nSlot = pPool->ppPages[nIndex >> 7][nIndex & 0x7F].nHash & nMask;
        unsigned int nProbe = 0;
        for (int nOther = pSlots[nSlot]; nOther >= 0; nOther = pSlots[nSlot])
        {
            if (nOther == nValue)
                return nSlot;
            ++nProbe;
            nSlot = (nSlot + nProbe) & nMask;
        }
        pSlots[nSlot] = nValue;
        ++nUsed;
        return nSlot;
    }
    bool sub_00000001407E6A10(unsigned int nCount);
};

// Moves the table's live entries into a new table of at least nCount slots.
// 0x00000001407E6A10
bool Table_1407E6A10::sub_00000001407E6A10(unsigned int nCount)
{
    Table_1407E6A10 tNew;
    struct { unsigned int v; } nWanted = { nCount };   // non-original: a one-member struct decides the register
    if (nCount)
    {
        nCount = RoundUpPow2(nCount);
        if (!tNew.Allocate(nCount) || nCount < nWanted.v)
            return false;
    }
    unsigned int i = 0;
    if (i < nCapacity)
    {
        Pool_1407E6A10* pPool = static_cast<Pool_1407E6A10*>(g_0000000141DE8030);
        do
        {
            const int& nEntry = pSlots[i];
            if (nEntry >= 0 && tNew.Insert(pPool, nEntry) == (unsigned int)g_0000000141D38140)
                return false;
            ++i;
        } while (i < nCapacity);
    }
    int* pOld = pSlots;
    pSlots = tNew.pSlots;
    tNew.pSlots = pOld;
    nCapacity = tNew.nCapacity;
    nUsed = tNew.nUsed;
    return true;
}
