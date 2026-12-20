struct Instance_1405F4690
{
    char aData[0x20];
};

struct Delegate_1405F4690
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

// Paged sparse set: the entity's bits 8-19 pick a page and its low byte the slot; a slot holds an index into the
// instances, with 0xFFFFF in its low 20 bits when empty.
struct Pool_1405F4690
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    unsigned int** ppPagesEnd;          // 0x10
    char _unk0x18[0x20];
    Instance_1405F4690* pInstances;     // 0x38
    char _unk0x40[0x10];
    Delegate_1405F4690* pBegin;         // 0x50
    Delegate_1405F4690* pEnd;           // 0x58
};

Pool_1405F4690* sub_0000000140590370(void* pOwner);   // 0x0000000140590370
void sub_00000001405F6B30(Pool_1405F4690* pStorage, unsigned int nKey);   // 0x00000001405F6B30

static __forceinline bool Contains_1405F45B0(Pool_1405F4690* pStorage, unsigned int nKey)
{
    unsigned long long nPage = (nKey >> 8) & 0xFFF;
    unsigned int** pPages = pStorage->ppPages;
    return nPage < (unsigned long long)(pStorage->ppPagesEnd - pPages) && pPages[nPage]
        && (pPages[nPage][nKey & 0xFF] & 0xFFFFF) != 0xFFFFF;
}

static __forceinline Instance_1405F4690* Get_1405F45B0(Pool_1405F4690* pStorage, unsigned int nKey)
{
    return &pStorage->pInstances[pStorage->ppPages[(nKey >> 8) & 0xFFF][nKey & 0xFF]];
}

// Returns the item stored for nKey, making it and telling the listeners when it is not there yet.
// 0x00000001405F45B0
Instance_1405F4690* sub_00000001405F45B0(void* pOwner, unsigned int nKey)
{
    Pool_1405F4690* pStorage = sub_0000000140590370(pOwner);
    if (Contains_1405F45B0(pStorage, nKey))
        return Get_1405F45B0(pStorage, nKey);
    sub_00000001405F6B30(pStorage, nKey);
    for (Delegate_1405F4690* pListener = pStorage->pBegin, *pEnd = pStorage->pEnd; pListener != pEnd; ++pListener)
        pListener->pFn(pListener->pInstance, pOwner, nKey);
    return Get_1405F45B0(pStorage, nKey);
}
