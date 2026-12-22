struct Delegate_140909A50
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

// The 0x4C-byte component.
struct Component_140909A50
{
    char aData[0x4C];
};

struct Vector_140909A50
{
    Component_140909A50* pBegin;
    Component_140909A50* pEnd;
    Component_140909A50* pCapacity;
};

// Paged sparse set of entities with one component per entity, and the delegates told when one is added.
struct PoolView_140909A50
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_140909A50 tValues;           // 0x38
    Delegate_140909A50* pBegin;         // 0x50
    Delegate_140909A50* pEnd;           // 0x58
};

struct Pool_1405A7C50;
struct Registry_1405A7C50
{
    Pool_1405A7C50& Assure();   // 0x00000001405A7C50
};

void sub_00000001409024B0(Component_140909A50* pWhere);   // 0x00000001409024B0
Component_140909A50* sub_000000014090AD20(Vector_140909A50* pVector, Component_140909A50* pWhere);   // 0x000000014090AD20
void sub_00000001405394F0(PoolView_140909A50* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views

// std::vector::emplace_back with no arguments.
inline Component_140909A50& EmplaceBack_140909A50(Vector_140909A50* pVector)
{
    Component_140909A50* pWhere = pVector->pEnd;
    if (pWhere != pVector->pCapacity)
    {
        sub_00000001409024B0(pWhere);
        ++pVector->pEnd;
        return *pWhere;
    }
    return *sub_000000014090AD20(pVector, pWhere);
}

// EnTT emplace: adds a default component for nEntity, tells the delegates and returns the new component.
// 0x0000000140909A50
Component_140909A50* sub_0000000140909A50(Registry_1405A7C50* pRegistry, unsigned int nEntity)
{
    PoolView_140909A50* pPool = reinterpret_cast<PoolView_140909A50*>(&pRegistry->Assure());
    EmplaceBack_140909A50(&pPool->tValues);
    sub_00000001405394F0(pPool, nEntity);
    Delegate_140909A50* pEnd = pPool->pEnd;
    for (Delegate_140909A50* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
