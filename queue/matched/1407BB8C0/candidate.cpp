struct Pool_140539B60;
struct Registry_140539B60
{
    Pool_140539B60& Assure();   // 0x0000000140539B60
};

extern int g_0000000141C1C374;   // 0x0000000141C1C374

typedef void (*Callback_1407BB8C0)(void* pContext, Registry_140539B60* pRegistry, unsigned int nEntity);

struct Delegate_1407BB8C0
{
    Callback_1407BB8C0 pfnCall;     // 0x00
    void* pContext;                 // 0x08
};

struct Dense_1407BB8C0
{
    unsigned int* pBegin;
    unsigned int* pEnd;
    void PopBack() { --pEnd; }
};

// The component's storage as this function reads it: sparse pages, the dense entity list and the destroy signal.
struct Pool_1407BB8C0
{
    virtual void Slot0();
    virtual void Notify();
    unsigned int** pPagesBegin;             // 0x08
    char unk0x10[0x20 - 0x10];
    Dense_1407BB8C0 tDense;                 // 0x20
    char unk0x30[0x68 - 0x30];
    Delegate_1407BB8C0* pBegin;             // 0x68
    Delegate_1407BB8C0* pEnd;               // 0x70
};

static inline unsigned int* SparseSlot_1407BB8C0(unsigned int** pPagesBegin, unsigned int nEntity)
{
    return &pPagesBegin[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
}

enum class ItemState_1407BB8C0 : unsigned char
{
    Ready = 4,
};

struct Item_1407BB8C0
{
    char unk0x00[0xC8];
    volatile ItemState_1407BB8C0 eState;    // 0xC8 (volatile stands in for a likely atomic: the image loads it with movzx)
};

struct ItemSpan_1407BB8C0
{
    Item_1407BB8C0** ppItems;               // 0x00
    unsigned long long nCount;              // 0x08
};

// Removes the entity's component once every listed item is in state 4, when forced or while the counter is positive:
// returns 0 when it may not run, 1 when an item is not ready, 2 after the removal (which also lowers the counter).
// 0x00000001407BB8C0
int sub_00000001407BB8C0(Registry_140539B60* pRegistry, unsigned int nEntity, const ItemSpan_1407BB8C0* pItems, int bForce)
{
    if (!bForce && g_0000000141C1C374 <= 0)
        return 0;
    for (Item_1407BB8C0** ppIt = pItems->ppItems, **ppEnd = pItems->ppItems + pItems->nCount; ppIt != ppEnd; ++ppIt)
    {
        if ((*ppIt)->eState != ItemState_1407BB8C0::Ready)
            return 1;
    }
    Pool_1407BB8C0* pPool = (Pool_1407BB8C0*)&pRegistry->Assure();
    for (Delegate_1407BB8C0* pIt = pPool->pBegin, *pItEnd = pPool->pEnd; pIt != pItEnd; ++pIt)
        pIt->pfnCall(pIt->pContext, pRegistry, nEntity);

    unsigned int* pSlot = SparseSlot_1407BB8C0(pPool->pPagesBegin, nEntity);
    unsigned int nLast = pPool->tDense.pEnd[-1];
    unsigned int nIndex = *pSlot;
    *SparseSlot_1407BB8C0(pPool->pPagesBegin, nLast) = nIndex;
    pPool->tDense.pBegin[nIndex] = nLast;
    *pSlot = 0xFFFFF;
    pPool->tDense.PopBack();
    pPool->Notify();
    --g_0000000141C1C374;
    return 2;
}
