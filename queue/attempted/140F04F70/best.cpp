struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);

struct Slot_140F04F70
{
    unsigned char nLow : 7;
    unsigned char bFlag : 1;
};

struct Chunk_140F04F70
{
    char pad00[0x48];
    Slot_140F04F70* pSlots;                 // 0x48
};

// A table that only takes its lock when more than one thread uses it.
struct Table_140F04F70
{
    void* p00;
    Chunk_140F04F70** pChunks;              // 0x08
    unsigned int nThreads;                  // 0x10
    char pad14[4];
    unsigned int nCurrent;                  // 0x18
    char pad1C[4];
    _RTL_SRWLOCK tLock;                     // 0x20
};

struct World_140F04F70
{
    char pad00[0x290];
    Table_140F04F70* pTable;                // 0x290
};

struct SharedGuard_140F04F70
{
    Table_140F04F70** ppTable;

    SharedGuard_140F04F70(Table_140F04F70** ppNewTable) : ppTable(ppNewTable)
    {
        if ((*ppTable)->nThreads > 1)
            AcquireSRWLockShared(&(*ppTable)->tLock);
    }
    ~SharedGuard_140F04F70()
    {
        if ((*ppTable)->nThreads > 1)
            ReleaseSRWLockShared(&(*ppTable)->tLock);
    }
};

struct Object_140F04F70
{
    char pad00[0x38];
    int nIndex;                             // 0x38
    char pad3C[0x90 - 0x3C];
    World_140F04F70* pWorld;                // 0x90
    char pad98[0xAC - 0x98];
    unsigned int nFlags;                    // 0xAC
};

// Sets or clears the object's flag bit 0 and the matching top bit of its slot in the world's table.
// 0x140F04F70
void sub_0000000140F04F70(Object_140F04F70* pThis, bool bSet)
{
    pThis->nFlags = !bSet ? (pThis->nFlags & ~1u) : (pThis->nFlags | 1);
    if (pThis->nIndex >= 0)
    {
        SharedGuard_140F04F70 tGuard(&pThis->pWorld->pTable);
        Table_140F04F70* pTable = pThis->pWorld->pTable;
        unsigned char* pSlot = (unsigned char*)pTable->pChunks[pTable->nCurrent]->pSlots + (unsigned int)pThis->nIndex;
        *pSlot &= 0x7F;
        *pSlot |= (unsigned char)(bSet << 7);
    }
}
