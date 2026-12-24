struct Delegate_140898430
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

// The 0x4C-byte component.
struct Component_140898430
{
    char aData[0x4C];
};

struct Vector_140898430
{
    Component_140898430* pBegin;
    Component_140898430* pEnd;
    Component_140898430* pCapacity;
};

// Paged sparse set of entities with one component per entity, and the delegates told when one is added.
struct PoolView_140898430
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_140898430 tValues;           // 0x38
    Delegate_140898430* pBegin;         // 0x50
    Delegate_140898430* pEnd;           // 0x58
};

struct Pool_140539320;
struct Registry_140539320
{
    Pool_140539320& Assure();   // 0x0000000140539320
};

void sub_0000000140890F10(Component_140898430* pWhere);   // 0x0000000140890F10
Component_140898430* sub_0000000140899700(Vector_140898430* pVector, Component_140898430* pWhere);   // 0x0000000140899700
void sub_00000001404CAC50(PoolView_140898430* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert other units declared on their own pool views

// std::vector::emplace_back with no arguments.
inline Component_140898430& EmplaceBack_140898430(Vector_140898430* pVector)
{
    Component_140898430* pWhere = pVector->pEnd;
    if (pWhere != pVector->pCapacity)
    {
        sub_0000000140890F10(pWhere);
        ++pVector->pEnd;
        return *pWhere;
    }
    return *sub_0000000140899700(pVector, pWhere);
}

// EnTT emplace: adds a default component for nEntity, tells the delegates and returns the new component.
// 0x0000000140898430
Component_140898430* sub_0000000140898430(Registry_140539320* pRegistry, unsigned int nEntity)
{
    PoolView_140898430* pPool = reinterpret_cast<PoolView_140898430*>(&pRegistry->Assure());
    EmplaceBack_140898430(&pPool->tValues);
    sub_00000001404CAC50(pPool, nEntity);
    Delegate_140898430* pEnd = pPool->pEnd;
    for (Delegate_140898430* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
