struct Delegate_1405563B0
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct IntVector_1405563B0
{
    int* pBegin;
    int* pEnd;
    int* pCapacity;
};

// Paged sparse set of entities with one int per entity, and the delegates told when one is added.
struct Pool_140836780
{
    char _unk0x00[0x8];
    unsigned int** ppPagesBegin;        // 0x08
    unsigned int** ppPagesEnd;          // 0x10
    char _unk0x18[0x20];
    IntVector_1405563B0 tValues;        // 0x38
    Delegate_1405563B0* pBegin;         // 0x50
    Delegate_1405563B0* pEnd;           // 0x58

    __forceinline bool Contains(unsigned int nEntity) const
    {
        unsigned long long nPage = (nEntity >> 8) & 0xFFF;
        if (nPage < (unsigned long long)(ppPagesEnd - ppPagesBegin))
        {
            unsigned int* pPage = ppPagesBegin[nPage];
            if (pPage && (*(volatile unsigned int*)&pPage[nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF)
                return true;
        }
        return false;
    }
    __forceinline int& Get(unsigned int nEntity)
    {
        return tValues.pBegin[ppPagesBegin[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
    }
};

struct Registry_140832EB0
{
    Pool_140836780& Assure();   // 0x0000000140832EB0
};

void sub_000000014059CBC0(IntVector_1405563B0* pVector, const int* pValue);   // 0x000000014059CBC0
void sub_00000001405394F0(Pool_140836780* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert the other unit declared on its notifier view; this unit sees the whole pool

// EnTT get_or_emplace for a one-int component: returns the entity's value, adding a zero one (and telling the
// pool's delegates) when it has none.
// 0x0000000140832D70
int* sub_0000000140832D70(Registry_140832EB0* pRegistry, unsigned int nEntity)
{
    Pool_140836780& tPool = pRegistry->Assure();
    if (tPool.Contains(nEntity))
        return &tPool.Get(nEntity);
    int nValue = 0;
    sub_000000014059CBC0(&tPool.tValues, &nValue);
    sub_00000001405394F0(&tPool, nEntity);
    Delegate_1405563B0* pEnd = tPool.pEnd;
    for (Delegate_1405563B0* pDelegate = tPool.pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tPool.Get(nEntity);
}
