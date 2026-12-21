struct Record_140605B00
{
    char aData[0x6B0];
};

struct Callback_140605B00
{
    void (*pfnCallback)(void* pContext, void* pArg, unsigned int nId);   // 0x00
    void* pContext;                                                      // 0x08
};

// Paged sparse set: the entity's bits 8-19 pick a page and its low byte the slot; a slot holds an index into the
// instances, with 0xFFFFF in its low 20 bits when empty.
struct Table_140605B00
{
    void* pVtbl;
    unsigned int** ppPages;             // 0x08
    unsigned int** ppPagesEnd;          // 0x10
    char _unk0x18[0x20];
    Record_140605B00* pRecords;     // 0x38
    char _unk0x40[0x10];
    Callback_140605B00* pCallbacksBegin;         // 0x50
    Callback_140605B00* pCallbacksEnd;           // 0x58
};

Table_140605B00* sub_00000001405A58B0(void* pOwner);   // 0x00000001405A58B0
void sub_0000000140609F60(Table_140605B00* pStorage, unsigned int nKey);   // 0x0000000140609F60

static __forceinline bool Contains_1406074C0(Table_140605B00* pStorage, unsigned int nKey)
{
    unsigned long long nPage = (nKey >> 8) & 0xFFF;
    unsigned int** pPages = pStorage->ppPages;
    return nPage < (unsigned long long)(pStorage->ppPagesEnd - pPages) && pPages[nPage]
        && (pPages[nPage][nKey & 0xFF] & 0xFFFFF) != 0xFFFFF;
}

static __forceinline Record_140605B00* Get_1406074C0(Table_140605B00* pStorage, unsigned int nKey)
{
    return &pStorage->pRecords[pStorage->ppPages[(nKey >> 8) & 0xFFF][nKey & 0xFF]];
}

// Returns the item stored for nKey, making it and telling the listeners when it is not there yet.
// 0x00000001406074C0
Record_140605B00* sub_00000001406074C0(void* pOwner, unsigned int nKey)
{
    Table_140605B00* pStorage = sub_00000001405A58B0(pOwner);
    if (Contains_1406074C0(pStorage, nKey))
        return Get_1406074C0(pStorage, nKey);
    sub_0000000140609F60(pStorage, nKey);
    for (Callback_140605B00* pListener = pStorage->pCallbacksBegin, *pCallbacksEnd = pStorage->pCallbacksEnd; pListener != pCallbacksEnd; ++pListener)
        pListener->pfnCallback(pListener->pContext, pOwner, nKey);
    return Get_1406074C0(pStorage, nKey);
}
