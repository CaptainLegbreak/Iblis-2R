typedef void (*Callback_14059C370)(void* pContext, void* pArg, unsigned int nEntity);

struct Delegate_14059C370
{
    Callback_14059C370 pfnCall;     // 0x00
    void* pContext;                 // 0x08
};

struct Dense_14059C370
{
    unsigned int* pBegin;
    unsigned int* pEnd;
    void PopBack() { --pEnd; }
};

struct Storage_14059C370
{
    virtual void Slot0();
    virtual void Notify();
    unsigned int** ppSparse;            // 0x08
    char unk0x10[0x10];
    Dense_14059C370 tDense;             // 0x20
    char unk0x30[0x38];
    Delegate_14059C370* pBegin;         // 0x68
    Delegate_14059C370* pEnd;           // 0x70
};

static inline unsigned int* SparseSlot_14059C370(unsigned int** ppSparse, unsigned int nEntity)
{
    return &ppSparse[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
}

// 0x000000014059C370
void sub_000000014059C370(Storage_14059C370* pThis, void* pArg, unsigned int nEntity)
{
    for (Delegate_14059C370* pIt = pThis->pBegin, *pItEnd = pThis->pEnd; pIt != pItEnd; ++pIt)
        pIt->pfnCall(pIt->pContext, pArg, nEntity);

    unsigned int* pSlot = SparseSlot_14059C370(pThis->ppSparse, nEntity);
    unsigned int nLast = pThis->tDense.pEnd[-1];
    unsigned int nIndex = *pSlot;
    *SparseSlot_14059C370(pThis->ppSparse, nLast) = nIndex;
    pThis->tDense.pBegin[nIndex] = nLast;
    *pSlot = 0xFFFFF;
    pThis->tDense.PopBack();
    pThis->Notify();
}
