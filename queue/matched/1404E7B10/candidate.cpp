struct Delegate_1404E7B10
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct Value_14052E290;
struct Vector_14052E290
{
    Value_14052E290& sub_000000014052E290(const Value_14052E290& tValue);   // 0x000000014052E290
    int* pBegin;
    int* pEnd;
    int* pCapacity;
};

// Paged sparse set of entities with one int per entity, and the delegates told when one is added.
struct Pool_1404E7B10
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_14052E290 tValues;        // 0x38
    Delegate_1404E7B10* pBegin;         // 0x50
    Delegate_1404E7B10* pEnd;           // 0x58
};

void sub_00000001404CAC50(Pool_1404E7B10* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert the other unit declared on its notifier view; this unit sees the whole pool

// Adds nEntity with a zero value, tells the delegates and returns the new value.
// 0x00000001404E7B10
int* sub_00000001404E7B10(Pool_1404E7B10* pPool, void* pRegistry, unsigned int nEntity)
{
    int nValue = 0;
    (&pPool->tValues)->sub_000000014052E290(*(const Value_14052E290*)(&nValue));
    sub_00000001404CAC50(pPool, nEntity);
    Delegate_1404E7B10* pEnd = pPool->pEnd;
    for (Delegate_1404E7B10* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
