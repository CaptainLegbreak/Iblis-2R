struct Delegate_1405563B0
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct Value_14059CBC0;
struct Vector_14059CBC0
{
    Value_14059CBC0& sub_000000014059CBC0(const Value_14059CBC0& tValue);   // 0x000000014059CBC0
    int* pBegin;
    int* pEnd;
    int* pCapacity;
};

// Paged sparse set of entities with one int per entity, and the delegates told when one is added.
struct Pool_1405563B0
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_14059CBC0 tValues;        // 0x38
    Delegate_1405563B0* pBegin;         // 0x50
    Delegate_1405563B0* pEnd;           // 0x58
};

void sub_00000001405394F0(Pool_1405563B0* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert the other unit declared on its notifier view; this unit sees the whole pool

// Adds nEntity with a zero value, tells the delegates and returns the new value.
// 0x00000001405563B0
int* sub_00000001405563B0(Pool_1405563B0* pPool, void* pRegistry, unsigned int nEntity)
{
    int nValue = 0;
    (&pPool->tValues)->sub_000000014059CBC0(*(const Value_14059CBC0*)(&nValue));
    sub_00000001405394F0(pPool, nEntity);
    Delegate_1405563B0* pEnd = pPool->pEnd;
    for (Delegate_1405563B0* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
