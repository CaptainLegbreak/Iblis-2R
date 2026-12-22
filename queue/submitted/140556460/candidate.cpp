struct Delegate_140556460
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct FloatVector_140556460
{
    float* pBegin;
    float* pEnd;
    float* pCapacity;
};

// Paged sparse set of entities with one float per entity, and the delegates told when one is added.
struct Pool_140556460
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    FloatVector_140556460 tValues;        // 0x38
    Delegate_140556460* pBegin;         // 0x50
    Delegate_140556460* pEnd;           // 0x58
};

void sub_000000014059CE40(FloatVector_140556460* pVector, const float* pValue);   // 0x000000014059CE40
void sub_00000001405394F0(Pool_140556460* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert the other unit declared on its notifier view; this unit sees the whole pool

// Adds nEntity with a zero value, tells the delegates and returns the new value.
// 0x0000000140556460
float* sub_0000000140556460(Pool_140556460* pPool, void* pRegistry, unsigned int nEntity)
{
    float fValue = 0.0f;
    sub_000000014059CE40(&pPool->tValues, &fValue);
    sub_00000001405394F0(pPool, nEntity);
    Delegate_140556460* pEnd = pPool->pEnd;
    for (Delegate_140556460* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
