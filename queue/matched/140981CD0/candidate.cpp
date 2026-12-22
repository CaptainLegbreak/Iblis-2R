// Reserve for the global table of 16-byte entries (data 0x141E4F8B0, size 0x141E4F8B8, capacity and an
// inline-storage flag in 0x141E4F8C0): grows it through 0x140981D90, copies the entries over, frees a heap
// buffer and marks the table heap-backed.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Entry_140981CD0
{
    unsigned long long nFirst;
    unsigned long long nSecond;

    Entry_140981CD0(const Entry_140981CD0& t) : nFirst(t.nFirst), nSecond(t.nSecond) {}
};

inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Capacity_140981CD0
{
    unsigned long long nCapacity : 63;
    unsigned long long bInline : 1;         // set while the entries live in inline storage
};

extern void** g_0000000141D0CEA0;          // 0x0000000141D0CEA0
extern void* g_0000000141E4F8B0;           // 0x0000000141E4F8B0
extern unsigned long long g_0000000141E4F8B8;   // 0x0000000141E4F8B8
extern long long g_0000000141E4F8C0;       // 0x0000000141E4F8C0

void* sub_0000000140981D90(void* pTable, unsigned long long nMinimum);   // 0x0000000140981D90

// 0x0000000140981CD0
void sub_0000000140981CD0(void* pTable, unsigned long long nMinimum)
{
    Capacity_140981CD0* pCapacity = (Capacity_140981CD0*)&g_0000000141E4F8C0;
    if (nMinimum > pCapacity->nCapacity)
    {
        Entry_140981CD0* pNew = (Entry_140981CD0*)sub_0000000140981D90(pTable, nMinimum);
        Entry_140981CD0* pSource = (Entry_140981CD0*)g_0000000141E4F8B0;
        Entry_140981CD0* pEnd = pSource + g_0000000141E4F8B8;
        Entry_140981CD0* pDest = pNew;
        for (; pSource != pEnd; ++pSource, ++pDest)
            new (pDest) Entry_140981CD0(*pSource);
        if (!pCapacity->bInline && g_0000000141E4F8B0)
            reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141D0CEA0)->Free(g_0000000141E4F8B0);
        g_0000000141E4F8B0 = pNew;
        pCapacity->bInline = 0;
    }
}
