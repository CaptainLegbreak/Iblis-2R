struct FloatVector_1404E7BC0
{
    float* pBegin;
    float* pEnd;
    float* pCapacity;
};
void sub_000000014052E510(FloatVector_1404E7BC0* pVector, const float* pValue);   // 0x000000014052E510

struct Delegate_140585680
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

// Paged sparse set: the entity's bits 8-19 pick a page and its low byte the slot; a slot holds an index into the
// instances, with 0xFFFFF in its low 20 bits when empty.
struct Pool_140585680
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    unsigned int** ppPagesEnd;          // 0x10
    char _unk0x18[0x20];
    FloatVector_1404E7BC0 tValues;      // 0x38
    Delegate_140585680* pBegin;         // 0x50
    Delegate_140585680* pEnd;           // 0x58
};

struct Pool_14051E550;
struct Registry_14051E550
{
    Pool_14051E550& Assure();   // 0x000000014051E550
};
struct Notifier_1404E61C0;
void sub_00000001404CAC50(Notifier_1404E61C0* pStorage, int nKey);   // 0x00000001404CAC50

static __forceinline bool Contains_140585680(Pool_140585680* pStorage, unsigned int nKey)
{
    unsigned long long nPage = (nKey >> 8) & 0xFFF;
    unsigned int** pPages = pStorage->ppPages;
    return nPage < (unsigned long long)(pStorage->ppPagesEnd - pPages) && pPages[nPage]
        && (pPages[nPage][nKey & 0xFF] & 0xFFFFF) != 0xFFFFF;
}

static __forceinline float* Get_140585680(Pool_140585680* pStorage, unsigned int nKey)
{
    return &pStorage->tValues.pBegin[pStorage->ppPages[(nKey >> 8) & 0xFFF][nKey & 0xFF]];
}

// Returns the item stored for nKey, making it and telling the listeners when it is not there yet.
// 0x0000000140585680
float* sub_0000000140585680(void* pOwner, unsigned int nKey)
{
    Pool_140585680* pStorage = reinterpret_cast<Pool_140585680*>(&reinterpret_cast<Registry_14051E550*>(pOwner)->Assure());
    if (Contains_140585680(pStorage, nKey))
        return Get_140585680(pStorage, nKey);
    const float fValue = 0.0f;
    sub_000000014052E510(&pStorage->tValues, &fValue);
    sub_00000001404CAC50((Notifier_1404E61C0*)pStorage, (int)nKey);
    for (Delegate_140585680* pListener = pStorage->pBegin, *pEnd = pStorage->pEnd; pListener != pEnd; ++pListener)
        pListener->pFn(pListener->pInstance, pOwner, nKey);
    return Get_140585680(pStorage, nKey);
}
