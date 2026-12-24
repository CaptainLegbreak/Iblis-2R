struct Delegate_14082E020
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

// The 0x24-byte component, value-initialised when added.
struct Component_14082E020
{
    int aValues[9];
};

struct Vector_14082E020
{
    Component_14082E020* pBegin;
    Component_14082E020* pEnd;
    Component_14082E020* pCapacity;

    void PushBack(Component_14082E020&& tValue);   // 0x000000014084FE50
};

// Paged sparse set of entities with one component per entity, and the delegates told when one is added.
struct Pool_14082E020
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_14082E020 tValues;           // 0x38
    Delegate_14082E020* pBegin;         // 0x50
    Delegate_14082E020* pEnd;           // 0x58
};

struct Registry_14082E020
{
    Pool_14082E020& Assure();   // 0x0000000140849E60
};

void sub_00000001404CAC50(Pool_14082E020* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert other units declared on their own pool views

// EnTT emplace: adds a value-initialised component for nEntity, tells the delegates and returns the component.
// 0x000000014082E020
Component_14082E020* sub_000000014082E020(Registry_14082E020* pRegistry, unsigned int nEntity)
{
    Pool_14082E020* pPool = &pRegistry->Assure();
    pPool->tValues.PushBack(Component_14082E020());
    sub_00000001404CAC50(pPool, nEntity);
    Delegate_14082E020* pEnd = pPool->pEnd;
    for (Delegate_14082E020* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
