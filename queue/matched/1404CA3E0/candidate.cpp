struct Owner_1404C8280;
typedef void (*Callback_1404CA3E0)(void* pContext, void* pArg, unsigned int nEntity);

struct Delegate_1404CA3E0
{
    Callback_1404CA3E0 pfnCall;     // 0x00
    void* pContext;                 // 0x08
};

struct Dense_1404CA3E0
{
    unsigned int* pBegin;
    unsigned int* pEnd;
    void PopBack() { --pEnd; }
};

struct Index_1404C8280
{
    virtual void Slot0();
    virtual void Notify();
    unsigned int** pPagesBegin;            // 0x08
    char unk0x10[0x10];
    Dense_1404CA3E0 tDense;             // 0x20
    char unk0x30[0x20];
    Delegate_1404CA3E0* pBegin;         // 0x50
    Delegate_1404CA3E0* pEnd;           // 0x58
};

static inline unsigned int* SparseSlot_1404CA3E0(unsigned int** pPagesBegin, unsigned int nEntity)
{
    return &pPagesBegin[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
}

// 0x00000001404CA3E0
void sub_00000001404CA3E0(Index_1404C8280* pThis, Owner_1404C8280* pArg, unsigned int nEntity)
{
    for (Delegate_1404CA3E0* pIt = pThis->pBegin, *pItEnd = pThis->pEnd; pIt != pItEnd; ++pIt)
        pIt->pfnCall(pIt->pContext, pArg, nEntity);

    unsigned int* pSlot = SparseSlot_1404CA3E0(pThis->pPagesBegin, nEntity);
    unsigned int nLast = pThis->tDense.pEnd[-1];
    unsigned int nIndex = *pSlot;
    *SparseSlot_1404CA3E0(pThis->pPagesBegin, nLast) = nIndex;
    pThis->tDense.pBegin[nIndex] = nLast;
    *pSlot = 0xFFFFF;
    pThis->tDense.PopBack();
    pThis->Notify();
}
