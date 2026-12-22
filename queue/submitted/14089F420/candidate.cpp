struct Delegate_14089F420
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

// The 0x24-byte component, value-initialised when added.
struct Component_14089F420
{
    int aValues[9];
};

struct Vector_14089F420
{
    Component_14089F420* pBegin;
    Component_14089F420* pEnd;
    Component_14089F420* pCapacity;

    void PushBack(Component_14089F420&& tValue);   // 0x00000001408C1350
};

// Paged sparse set of entities with one component per entity, and the delegates told when one is added.
struct Pool_14089F420
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_14089F420 tValues;           // 0x38
    Delegate_14089F420* pBegin;         // 0x50
    Delegate_14089F420* pEnd;           // 0x58
};

struct Registry_14089F420
{
    Pool_14089F420& Assure();   // 0x00000001408BB360
};

void sub_00000001405394F0(Pool_14089F420* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views

// EnTT emplace: adds a value-initialised component for nEntity, tells the delegates and returns the component.
// 0x000000014089F420
Component_14089F420* sub_000000014089F420(Registry_14089F420* pRegistry, unsigned int nEntity)
{
    Pool_14089F420* pPool = &pRegistry->Assure();
    pPool->tValues.PushBack(Component_14089F420());
    sub_00000001405394F0(pPool, nEntity);
    Delegate_14089F420* pEnd = pPool->pEnd;
    for (Delegate_14089F420* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
