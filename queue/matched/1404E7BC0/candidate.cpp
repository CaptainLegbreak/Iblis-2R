struct Delegate_1404E7BC0
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct FloatVector_1404E7BC0
{
    float* pBegin;
    float* pEnd;
    float* pCapacity;
};

// Paged sparse set of entities with one float per entity, and the delegates told when one is added.
struct Pool_1404E7BC0
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    FloatVector_1404E7BC0 tValues;        // 0x38
    Delegate_1404E7BC0* pBegin;         // 0x50
    Delegate_1404E7BC0* pEnd;           // 0x58
};

void sub_000000014052E510(FloatVector_1404E7BC0* pVector, const float* pValue);   // 0x000000014052E510
void sub_00000001404CAC50(Pool_1404E7BC0* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert the other unit declared on its notifier view; this unit sees the whole pool

// Adds nEntity with a zero value, tells the delegates and returns the new value.
// 0x00000001404E7BC0
float* sub_00000001404E7BC0(Pool_1404E7BC0* pPool, void* pRegistry, unsigned int nEntity)
{
    float fValue = 0.0f;
    sub_000000014052E510(&pPool->tValues, &fValue);
    sub_00000001404CAC50(pPool, nEntity);
    Delegate_1404E7BC0* pEnd = pPool->pEnd;
    for (Delegate_1404E7BC0* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
