struct IntVector_1404E7BC0
{
    int* pBegin;
    int* pEnd;
    int* pCapacity;
};
void sub_000000014052E290(IntVector_1404E7BC0* pVector, const int* pValue);   // 0x000000014052E290
// iblis: differs this unit declares it on its own view of the same types

struct Delegate_1407C1C30
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

// Paged sparse set: the entity's bits 8-19 pick a page and its low byte the slot; a slot holds an index into the
// instances, with 0xFFFFF in its low 20 bits when empty.
struct Pool_1407C1C30
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    unsigned int** ppPagesEnd;          // 0x10
    char _unk0x18[0x20];
    IntVector_1404E7BC0 tValues;      // 0x38
    Delegate_1407C1C30* pBegin;         // 0x50
    Delegate_1407C1C30* pEnd;           // 0x58
};

struct Pool_1407C1D70;
struct Registry_1407C1D70
{
    Pool_1407C1D70& Assure();   // 0x00000001407C1D70
};
struct Notifier_1404E61C0;
void sub_00000001404CAC50(Notifier_1404E61C0* pStorage, int nKey);   // 0x00000001404CAC50

static __forceinline bool Contains_1407C1C30(Pool_1407C1C30* pStorage, unsigned int nKey)
{
    unsigned long long nPage = (nKey >> 8) & 0xFFF;
    unsigned int** pPages = pStorage->ppPages;
    return nPage < (unsigned long long)(pStorage->ppPagesEnd - pPages) && pPages[nPage]
        && (pPages[nPage][nKey & 0xFF] & 0xFFFFF) != 0xFFFFF;
}

static __forceinline int* Get_1407C1C30(Pool_1407C1C30* pStorage, unsigned int nKey)
{
    return &pStorage->tValues.pBegin[pStorage->ppPages[(nKey >> 8) & 0xFFF][nKey & 0xFF]];
}

// Returns the item stored for nKey, making it and telling the listeners when it is not there yet.
// 0x00000001407C1C30
int* sub_00000001407C1C30(void* pOwner, unsigned int nKey)
{
    Pool_1407C1C30* pStorage = reinterpret_cast<Pool_1407C1C30*>(&reinterpret_cast<Registry_1407C1D70*>(pOwner)->Assure());
    if (Contains_1407C1C30(pStorage, nKey))
        return Get_1407C1C30(pStorage, nKey);
    const int nValue = 0;
    sub_000000014052E290(&pStorage->tValues, &nValue);
    sub_00000001404CAC50((Notifier_1404E61C0*)pStorage, (int)nKey);
    for (Delegate_1407C1C30* pListener = pStorage->pBegin, *pEnd = pStorage->pEnd; pListener != pEnd; ++pListener)
        pListener->pFn(pListener->pInstance, pOwner, nKey);
    return Get_1407C1C30(pStorage, nKey);
}
