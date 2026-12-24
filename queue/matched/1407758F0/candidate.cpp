#include <intrin.h>

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called, with the size, the alignment and the flags, since it stands in for the hook
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Entry_1407758F0
{
    void* pText;                            // 0x00
    unsigned int nHash;                     // 0x08
    unsigned int unk0x0C;
};
struct Pool_1407758F0
{
    char unk0x00[0x18];
    Entry_1407758F0** ppPages;              // 0x18
};
extern void* g_0000000141CF8E20;   // 0x0000000141CF8E20
extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern int g_0000000141C49090;   // 0x0000000141C49090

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

struct Table_1407758F0
{
    int* pSlots;                            // 0x00
    unsigned int nCapacity;                 // 0x08
    unsigned int nUsed;                     // 0x0C

    Table_1407758F0() : pSlots(nullptr), nCapacity(0), nUsed(0) {}
    ~Table_1407758F0() { Free(pSlots); }
    __forceinline bool Allocate(unsigned int nCount)
    {
        struct { unsigned long long v; } nLeft = { nCount };   // non-original: a one-member struct decides the register
        pSlots = static_cast<int*>(::Allocate(nLeft.v * 4, 16));
        if (!pSlots)
            return false;
        nCapacity = nCount;
        int* p = pSlots;
        for (; nLeft.v; --nLeft.v, ++p)
            new (p) int(g_0000000141C49090);
        return true;
    }
    __forceinline unsigned int Insert(Pool_1407758F0* pPool, int nValue)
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
    bool sub_00000001407758F0(unsigned int nCount);
};

// Moves the table's live entries into a new table of at least nCount slots.
// 0x00000001407758F0
bool Table_1407758F0::sub_00000001407758F0(unsigned int nCount)
{
    Table_1407758F0 tNew;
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
        Pool_1407758F0* pPool = static_cast<Pool_1407758F0*>(g_0000000141CF8E20);
        do
        {
            const int& nEntry = pSlots[i];
            if (nEntry >= 0 && tNew.Insert(pPool, nEntry) == (unsigned int)g_0000000141C48F60)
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
