struct Pool_1405A8490;
struct Registry_1405A8490
{
    Pool_1405A8490& Assure();   // 0x00000001405A8490
};

extern int g_00000001419F956C;   // 0x00000001419F956C

typedef void (*Callback_14082CA00)(void* pContext, Registry_1405A8490* pRegistry, unsigned int nEntity);

struct Delegate_14082CA00
{
    Callback_14082CA00 pfnCall;     // 0x00
    void* pContext;                 // 0x08
};

struct Dense_14082CA00
{
    unsigned int* pBegin;
    unsigned int* pEnd;
    void PopBack() { --pEnd; }
};

// The component's storage as this function reads it: sparse pages, the dense entity list and the destroy signal.
struct Pool_14082CA00
{
    virtual void Slot0();
    virtual void Notify();
    unsigned int** pPagesBegin;             // 0x08
    char unk0x10[0x20 - 0x10];
    Dense_14082CA00 tDense;                 // 0x20
    char unk0x30[0x68 - 0x30];
    Delegate_14082CA00* pBegin;             // 0x68
    Delegate_14082CA00* pEnd;               // 0x70
};

static inline unsigned int* SparseSlot_14082CA00(unsigned int** pPagesBegin, unsigned int nEntity)
{
    return &pPagesBegin[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
}

enum class ItemState_14082CA00 : unsigned char
{
    Ready = 4,
};

struct Item_14082CA00
{
    char unk0x00[0xC8];
    volatile ItemState_14082CA00 eState;    // 0xC8 (volatile stands in for a likely atomic: the image loads it with movzx)
};

struct ItemSpan_14082CA00
{
    Item_14082CA00** ppItems;               // 0x00
    unsigned long long nCount;              // 0x08
};

// Removes the entity's component once every listed item is in state 4, when forced or while the counter is positive:
// returns 0 when it may not run, 1 when an item is not ready, 2 after the removal (which also lowers the counter).
// 0x000000014082CA00
int sub_000000014082CA00(Registry_1405A8490* pRegistry, unsigned int nEntity, const ItemSpan_14082CA00* pItems, int bForce)
{
    if (!bForce && g_00000001419F956C <= 0)
        return 0;
    for (Item_14082CA00** ppIt = pItems->ppItems, **ppEnd = pItems->ppItems + pItems->nCount; ppIt != ppEnd; ++ppIt)
    {
        if ((*ppIt)->eState != ItemState_14082CA00::Ready)
            return 1;
    }
    Pool_14082CA00* pPool = (Pool_14082CA00*)&pRegistry->Assure();
    for (Delegate_14082CA00* pIt = pPool->pBegin, *pItEnd = pPool->pEnd; pIt != pItEnd; ++pIt)
        pIt->pfnCall(pIt->pContext, pRegistry, nEntity);

    unsigned int* pSlot = SparseSlot_14082CA00(pPool->pPagesBegin, nEntity);
    unsigned int nLast = pPool->tDense.pEnd[-1];
    unsigned int nIndex = *pSlot;
    *SparseSlot_14082CA00(pPool->pPagesBegin, nLast) = nIndex;
    pPool->tDense.pBegin[nIndex] = nLast;
    *pSlot = 0xFFFFF;
    pPool->tDense.PopBack();
    pPool->Notify();
    --g_00000001419F956C;
    return 2;
}
