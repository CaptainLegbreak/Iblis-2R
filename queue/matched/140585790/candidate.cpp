struct Instance_140585870
{
    char aData[0x20];
};

struct Delegate_140585870
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

// Paged sparse set: the entity's bits 8-19 pick a page and its low byte the slot; a slot holds an index into the
// instances, with 0xFFFFF in its low 20 bits when empty.
struct Pool_140585870
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    unsigned int** ppPagesEnd;          // 0x10
    char _unk0x18[0x20];
    Instance_140585870* pInstances;     // 0x38
    char _unk0x40[0x10];
    Delegate_140585870* pBegin;         // 0x50
    Delegate_140585870* pEnd;           // 0x58
};

Pool_140585870* Assure(void* pOwner);   // 0x00000001405219A0
void sub_0000000140587C90(Pool_140585870* pStorage, unsigned int nKey);   // 0x0000000140587C90

static __forceinline bool Contains_140585790(Pool_140585870* pStorage, unsigned int nKey)
{
    unsigned long long nPage = (nKey >> 8) & 0xFFF;
    unsigned int** pPages = pStorage->ppPages;
    return nPage < (unsigned long long)(pStorage->ppPagesEnd - pPages) && pPages[nPage]
        && (pPages[nPage][nKey & 0xFF] & 0xFFFFF) != 0xFFFFF;
}

static __forceinline Instance_140585870* Get_140585790(Pool_140585870* pStorage, unsigned int nKey)
{
    return &pStorage->pInstances[pStorage->ppPages[(nKey >> 8) & 0xFFF][nKey & 0xFF]];
}

// Returns the item stored for nKey, making it and telling the listeners when it is not there yet.
// 0x0000000140585790
Instance_140585870* sub_0000000140585790(void* pOwner, unsigned int nKey)
{
    Pool_140585870* pStorage = Assure(pOwner);
    if (Contains_140585790(pStorage, nKey))
        return Get_140585790(pStorage, nKey);
    sub_0000000140587C90(pStorage, nKey);
    for (Delegate_140585870* pListener = pStorage->pBegin, *pEnd = pStorage->pEnd; pListener != pEnd; ++pListener)
        pListener->pFn(pListener->pInstance, pOwner, nKey);
    return Get_140585790(pStorage, nKey);
}
