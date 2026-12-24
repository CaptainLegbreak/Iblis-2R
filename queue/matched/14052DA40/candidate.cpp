typedef void (*Callback_14052DA40)(void* pContext, void* pArg, unsigned int nEntity);

struct Delegate_14052DA40
{
    Callback_14052DA40 pfnCall;     // 0x00
    void* pContext;                 // 0x08
};

struct Dense_14052DA40
{
    unsigned int* pBegin;
    unsigned int* pEnd;
    void PopBack() { --pEnd; }
};

struct Storage_14052DA40
{
    virtual void Slot0();
    virtual void Notify();
    unsigned int** ppSparse;            // 0x08
    char unk0x10[0x10];
    Dense_14052DA40 tDense;             // 0x20
    char unk0x30[0x38];
    Delegate_14052DA40* pBegin;         // 0x68
    Delegate_14052DA40* pEnd;           // 0x70
};

static inline unsigned int* SparseSlot_14052DA40(unsigned int** ppSparse, unsigned int nEntity)
{
    return &ppSparse[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
}

// 0x000000014052DA40
void sub_000000014052DA40(Storage_14052DA40* pThis, void* pArg, unsigned int nEntity)
{
    for (Delegate_14052DA40* pIt = pThis->pBegin, *pItEnd = pThis->pEnd; pIt != pItEnd; ++pIt)
        pIt->pfnCall(pIt->pContext, pArg, nEntity);

    unsigned int* pSlot = SparseSlot_14052DA40(pThis->ppSparse, nEntity);
    unsigned int nLast = pThis->tDense.pEnd[-1];
    unsigned int nIndex = *pSlot;
    *SparseSlot_14052DA40(pThis->ppSparse, nLast) = nIndex;
    pThis->tDense.pBegin[nIndex] = nLast;
    *pSlot = 0xFFFFF;
    pThis->tDense.PopBack();
    pThis->Notify();
}
