// Resolves the three names of every 0x138-byte entry in a list to ids (-1 when a name is empty or unknown), then
// removes the entity from its component pool: tells the pool's remove listeners, swaps the entity's dense slot
// with the last one, frees its sparse slot and notifies the pool.

struct Registry_1408FFF00;

typedef void (*Callback_1408FFF00)(void* pContext, Registry_1408FFF00* pRegistry, unsigned int nEntity);
struct Delegate_1408FFF00
{
    Callback_1408FFF00 pfnCall;             // 0x00
    void* pContext;                         // 0x08
};

struct Storage_1408FFF00
{
    virtual void Slot0();
    virtual void Notify();
    unsigned int** ppPages;                 // 0x08
    char unk0x10[0x10];
    unsigned int* pDenseBegin;              // 0x20
    unsigned int* pDenseEnd;                // 0x28
    char unk0x30[0x20];
    Delegate_1408FFF00* pListenersBegin;    // 0x50
    Delegate_1408FFF00* pListenersEnd;      // 0x58
};

Storage_1408FFF00* sub_00000001405AA620(Registry_1408FFF00* pRegistry);   // 0x00000001405AA620

struct NameTable_1408FFF00;
bool sub_0000000140E29B60(NameTable_1408FFF00* pTable, const char* pName, int* pId);   // 0x0000000140E29B60

struct Entry_1408FFF00
{
    const char* pName0;                     // 0x000
    char unk0x008[0x50];
    const char* pName1;                     // 0x058
    char unk0x060[0x50];
    const char* pName2;                     // 0x0B0
    char unk0x0B8[0x70];
    int nId0;                               // 0x128
    int nId1;                               // 0x12C
    int nId2;                               // 0x130
    char unk0x134[4];
};

struct EntryList_1408FFF00
{
    Entry_1408FFF00* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
};

struct NameSource_1408FFF00
{
    void* pUnk00;                           // 0x00
    NameTable_1408FFF00* pTable;            // 0x08
};

struct NameContext_1408FFF00
{
    void* pUnk00;                           // 0x00
    NameSource_1408FFF00* pSource;          // 0x08
};

struct World_1408FFF00
{
    Registry_1408FFF00* pRegistry;          // 0x00
};

struct System_1408FFF00
{
    World_1408FFF00* pWorld;                // 0x00
};

inline void Resolve_1408FFF00(int& nOut, const char* pName, NameContext_1408FFF00* pContext)
{
    int nId = -1;
    if (pName && *pName)
    {
        if (!sub_0000000140E29B60(pContext->pSource->pTable, pName, &nId))
            nId = -1;
    }
    nOut = nId;
}

static inline unsigned int* SparseSlot_1408FFF00(unsigned int** ppPages, unsigned int nEntity)
{
    return &ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
}

// 0x00000001408FFF00
void sub_00000001408FFF00(System_1408FFF00* pSystem, unsigned int nEntity, EntryList_1408FFF00* pList, NameContext_1408FFF00** ppContext)
{
    NameContext_1408FFF00* pContext = *ppContext;
    for (Entry_1408FFF00* pEntry = pList->pEntries, *pEnd = pList->pEntries + pList->nCount; pEntry != pEnd; ++pEntry)
    {
        Resolve_1408FFF00(pEntry->nId0, pEntry->pName0, pContext);
        Resolve_1408FFF00(pEntry->nId1, pEntry->pName1, pContext);
        Resolve_1408FFF00(pEntry->nId2, pEntry->pName2, pContext);
    }

    Registry_1408FFF00* pRegistry = pSystem->pWorld->pRegistry;
    Storage_1408FFF00* pStorage = sub_00000001405AA620(pRegistry);
    for (Delegate_1408FFF00* pIt = pStorage->pListenersBegin, *pItEnd = pStorage->pListenersEnd; pIt != pItEnd; ++pIt)
        pIt->pfnCall(pIt->pContext, pRegistry, nEntity);

    unsigned int* pSlot = SparseSlot_1408FFF00(pStorage->ppPages, nEntity);
    unsigned int nLast = pStorage->pDenseEnd[-1];
    unsigned int nIndex = *pSlot;
    *SparseSlot_1408FFF00(pStorage->ppPages, nLast) = nIndex;
    pStorage->pDenseBegin[nIndex] = nLast;
    *pSlot = 0xFFFFF;
    --pStorage->pDenseEnd;
    pStorage->Notify();
}
