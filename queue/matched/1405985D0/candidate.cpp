struct Record_140596C30
{
    char aData[0x6B0];
};

struct Callback_140596C30
{
    void (*pfnCallback)(void* pContext, void* pArg, unsigned int nId);   // 0x00
    void* pContext;                                                      // 0x08
};

// Paged sparse set: the entity's bits 8-19 pick a page and its low byte the slot; a slot holds an index into the
// instances, with 0xFFFFF in its low 20 bits when empty.
struct Table_140596C30
{
    void* pVtbl;
    unsigned int** ppPages;             // 0x08
    unsigned int** ppPagesEnd;          // 0x10
    char _unk0x18[0x20];
    Record_140596C30* pRecords;     // 0x38
    char _unk0x40[0x10];
    Callback_140596C30* pCallbacksBegin;         // 0x50
    Callback_140596C30* pCallbacksEnd;           // 0x58
};

Table_140596C30* Assure(void* pOwner);   // 0x0000000140536F80
void sub_000000014059B0B0(Table_140596C30* pStorage, unsigned int nKey);   // 0x000000014059B0B0

static __forceinline bool Contains_1405985D0(Table_140596C30* pStorage, unsigned int nKey)
{
    unsigned long long nPage = (nKey >> 8) & 0xFFF;
    unsigned int** pPages = pStorage->ppPages;
    return nPage < (unsigned long long)(pStorage->ppPagesEnd - pPages) && pPages[nPage]
        && (pPages[nPage][nKey & 0xFF] & 0xFFFFF) != 0xFFFFF;
}

static __forceinline Record_140596C30* Get_1405985D0(Table_140596C30* pStorage, unsigned int nKey)
{
    return &pStorage->pRecords[pStorage->ppPages[(nKey >> 8) & 0xFFF][nKey & 0xFF]];
}

// Returns the item stored for nKey, making it and telling the listeners when it is not there yet.
// 0x00000001405985D0
Record_140596C30* sub_00000001405985D0(void* pOwner, unsigned int nKey)
{
    Table_140596C30* pStorage = Assure(pOwner);
    if (Contains_1405985D0(pStorage, nKey))
        return Get_1405985D0(pStorage, nKey);
    sub_000000014059B0B0(pStorage, nKey);
    for (Callback_140596C30* pListener = pStorage->pCallbacksBegin, *pCallbacksEnd = pStorage->pCallbacksEnd; pListener != pCallbacksEnd; ++pListener)
        pListener->pfnCallback(pListener->pContext, pOwner, nKey);
    return Get_1405985D0(pStorage, nKey);
}
