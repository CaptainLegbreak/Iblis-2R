struct Owner_140536B20;
typedef void (*Callback_140538C80)(void* pContext, void* pArg, unsigned int nEntity);

struct Delegate_140538C80
{
    Callback_140538C80 pfnCall;     // 0x00
    void* pContext;                 // 0x08
};

struct Dense_140538C80
{
    unsigned int* pBegin;
    unsigned int* pEnd;
    void PopBack() { --pEnd; }
};

struct Index_140536B20
{
    virtual void Slot0();
    virtual void Notify();
    unsigned int** pPagesBegin;            // 0x08
    char unk0x10[0x10];
    Dense_140538C80 tDense;             // 0x20
    char unk0x30[0x20];
    Delegate_140538C80* pBegin;         // 0x50
    Delegate_140538C80* pEnd;           // 0x58
};

static inline unsigned int* SparseSlot_140538C80(unsigned int** pPagesBegin, unsigned int nEntity)
{
    return &pPagesBegin[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
}

// 0x0000000140538C80
void sub_0000000140538C80(Index_140536B20* pThis, Owner_140536B20* pArg, unsigned int nEntity)
{
    for (Delegate_140538C80* pIt = pThis->pBegin, *pItEnd = pThis->pEnd; pIt != pItEnd; ++pIt)
        pIt->pfnCall(pIt->pContext, pArg, nEntity);

    unsigned int* pSlot = SparseSlot_140538C80(pThis->pPagesBegin, nEntity);
    unsigned int nLast = pThis->tDense.pEnd[-1];
    unsigned int nIndex = *pSlot;
    *SparseSlot_140538C80(pThis->pPagesBegin, nLast) = nIndex;
    pThis->tDense.pBegin[nIndex] = nLast;
    *pSlot = 0xFFFFF;
    pThis->tDense.PopBack();
    pThis->Notify();
}
