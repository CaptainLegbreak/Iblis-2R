// Resolves the three names of every 0x138-byte entry in a list to ids (-1 when a name is empty or unknown), then
// removes the entity from its component pool: tells the pool's remove listeners, swaps the entity's dense slot
// with the last one, frees its sparse slot and notifies the pool.

struct Registry_14053BCF0;

typedef void (*Callback_14088E960)(void* pContext, Registry_14053BCF0* pRegistry, unsigned int nEntity);
struct Delegate_14088E960
{
    Callback_14088E960 pfnCall;             // 0x00
    void* pContext;                         // 0x08
};

struct Pool_14053BCF0
{
    virtual void Slot0();
    virtual void Notify();
    unsigned int** ppPages;                 // 0x08
    char unk0x10[0x10];
    unsigned int* pDenseBegin;              // 0x20
    unsigned int* pDenseEnd;                // 0x28
    char unk0x30[0x20];
    Delegate_14088E960* pListenersBegin;    // 0x50
    Delegate_14088E960* pListenersEnd;      // 0x58
};

struct Registry_14053BCF0
{
    Pool_14053BCF0& Assure();   // 0x000000014053BCF0
};

struct NameTable_14088E960;
bool sub_0000000140DA5890(NameTable_14088E960* pTable, const char* pName, int* pId);   // 0x0000000140DA5890

struct Entry_14088E960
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

struct EntryList_14088E960
{
    Entry_14088E960* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
};

struct NameSource_14088E960
{
    void* pUnk00;                           // 0x00
    NameTable_14088E960* pTable;            // 0x08
};

struct NameContext_14088E960
{
    void* pUnk00;                           // 0x00
    NameSource_14088E960* pSource;          // 0x08
};

struct World_14088E960
{
    Registry_14053BCF0* pRegistry;          // 0x00
};

struct System_14088E960
{
    World_14088E960* pWorld;                // 0x00
};

inline NameTable_14088E960* TableOf_14088E960(NameContext_14088E960* const& pContext) { return pContext->pSource->pTable; }
inline void PopBack_14088E960(unsigned int*& pEnd) { --pEnd; }

inline void Resolve_14088E960(int& nOut, const char* const& pName, NameContext_14088E960* pContext)
{
    int nId = -1;
    if (pName && *pName)
    {
        if (!sub_0000000140DA5890(TableOf_14088E960(pContext), pName, &nId))
            nId = -1;
    }
    nOut = nId;
}

static inline unsigned int* SparseSlot_14088E960(unsigned int** ppPages, unsigned int nEntity)
{
    return &ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
}

// 0x000000014088E960
void sub_000000014088E960(System_14088E960* pSystem, unsigned int nEntity, EntryList_14088E960* pList, NameContext_14088E960** ppContext)
{
    NameContext_14088E960* pContext = *ppContext;
    for (Entry_14088E960* pEntry = pList->pEntries, *pEnd = pList->pEntries + pList->nCount; pEntry != pEnd; ++pEntry)
    {
        Resolve_14088E960(pEntry->nId0, pEntry->pName0, pContext);
        Resolve_14088E960(pEntry->nId1, pEntry->pName1, pContext);
        Resolve_14088E960(pEntry->nId2, pEntry->pName2, pContext);
    }

    Registry_14053BCF0* pRegistry = pSystem->pWorld->pRegistry;
    Pool_14053BCF0* pStorage = &pRegistry->Assure();
    for (Delegate_14088E960* pIt = pStorage->pListenersBegin, *pItEnd = pStorage->pListenersEnd; pIt != pItEnd; ++pIt)
        pIt->pfnCall(pIt->pContext, pRegistry, nEntity);

    unsigned int* pSlot = SparseSlot_14088E960(pStorage->ppPages, nEntity);
    unsigned int nLast = pStorage->pDenseEnd[-1];
    unsigned int nIndex = *pSlot;
    *SparseSlot_14088E960(pStorage->ppPages, nLast) = nIndex;
    pStorage->pDenseBegin[nIndex] = nLast;
    *pSlot = 0xFFFFF;
    PopBack_14088E960(pStorage->pDenseEnd);
    pStorage->Notify();
}
