// Reserve for the global table of 16-byte entries (data 0x141D60600, size 0x141D60608, capacity and an
// inline-storage flag in 0x141D60610): grows it through 0x14090F1F0, copies the entries over, frees a heap
// buffer and marks the table heap-backed.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Entry_14090F130
{
    unsigned long long nFirst;
    unsigned long long nSecond;

    Entry_14090F130(const Entry_14090F130& t) : nFirst(t.nFirst), nSecond(t.nSecond) {}
};

inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Capacity_14090F130
{
    unsigned long long nCapacity : 63;
    unsigned long long bInline : 1;         // set while the entries live in inline storage
};

extern void** g_0000000141C1DCD0;          // 0x0000000141C1DCD0
extern void* g_0000000141D60600;           // 0x0000000141D60600
extern unsigned long long g_0000000141D60608;   // 0x0000000141D60608
extern long long g_0000000141D60610;       // 0x0000000141D60610

void* sub_000000014090F1F0(void* pTable, unsigned long long nMinimum);   // 0x000000014090F1F0

// 0x000000014090F130
void sub_000000014090F130(void* pTable, unsigned long long nMinimum)
{
    Capacity_14090F130* pCapacity = (Capacity_14090F130*)&g_0000000141D60610;
    if (nMinimum > pCapacity->nCapacity)
    {
        Entry_14090F130* pNew = (Entry_14090F130*)sub_000000014090F1F0(pTable, nMinimum);
        Entry_14090F130* pSource = (Entry_14090F130*)g_0000000141D60600;
        Entry_14090F130* pEnd = pSource + g_0000000141D60608;
        Entry_14090F130* pDest = pNew;
        for (; pSource != pEnd; ++pSource, ++pDest)
            new (pDest) Entry_14090F130(*pSource);
        if (!pCapacity->bInline && g_0000000141D60600)
            reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141C1DCD0)->Free(g_0000000141D60600);
        g_0000000141D60600 = pNew;
        pCapacity->bInline = 0;
    }
}
