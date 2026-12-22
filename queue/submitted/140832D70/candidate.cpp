struct IntVector_140556460
{
    int* pBegin;
    int* pEnd;
    int* pCapacity;
};
void sub_000000014059CBC0(IntVector_140556460* pVector, const int* pValue);   // 0x000000014059CBC0
// iblis: differs this unit declares it on its own view of the same types

struct Delegate_140832D70
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

// Paged sparse set: the entity's bits 8-19 pick a page and its low byte the slot; a slot holds an index into the
// instances, with 0xFFFFF in its low 20 bits when empty.
struct Pool_140832D70
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    unsigned int** ppPagesEnd;          // 0x10
    char _unk0x18[0x20];
    IntVector_140556460 tValues;      // 0x38
    Delegate_140832D70* pBegin;         // 0x50
    Delegate_140832D70* pEnd;           // 0x58
};

struct Pool_140832EB0;
struct Registry_140832EB0
{
    Pool_140832EB0& Assure();   // 0x0000000140832EB0
};
struct Notifier_140554A70;
void sub_00000001405394F0(Notifier_140554A70* pStorage, int nKey);   // 0x00000001405394F0

static __forceinline bool Contains_140832D70(Pool_140832D70* pStorage, unsigned int nKey)
{
    unsigned long long nPage = (nKey >> 8) & 0xFFF;
    unsigned int** pPages = pStorage->ppPages;
    return nPage < (unsigned long long)(pStorage->ppPagesEnd - pPages) && pPages[nPage]
        && (pPages[nPage][nKey & 0xFF] & 0xFFFFF) != 0xFFFFF;
}

static __forceinline int* Get_140832D70(Pool_140832D70* pStorage, unsigned int nKey)
{
    return &pStorage->tValues.pBegin[pStorage->ppPages[(nKey >> 8) & 0xFFF][nKey & 0xFF]];
}

// Returns the item stored for nKey, making it and telling the listeners when it is not there yet.
// 0x0000000140832D70
int* sub_0000000140832D70(void* pOwner, unsigned int nKey)
{
    Pool_140832D70* pStorage = reinterpret_cast<Pool_140832D70*>(&reinterpret_cast<Registry_140832EB0*>(pOwner)->Assure());
    if (Contains_140832D70(pStorage, nKey))
        return Get_140832D70(pStorage, nKey);
    const int nValue = 0;
    sub_000000014059CBC0(&pStorage->tValues, &nValue);
    sub_00000001405394F0((Notifier_140554A70*)pStorage, (int)nKey);
    for (Delegate_140832D70* pListener = pStorage->pBegin, *pEnd = pStorage->pEnd; pListener != pEnd; ++pListener)
        pListener->pFn(pListener->pInstance, pOwner, nKey);
    return Get_140832D70(pStorage, nKey);
}
