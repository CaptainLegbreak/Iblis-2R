struct Delegate_1404EF360
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct Words_1404EF360
{
    void* pFirst;
    void* pSecond;
};

// The 16-byte component, value-initialised.
struct Component_1404DD630
{
    Component_1404DD630() : tWords() {}
    Words_1404EF360 tWords;
};

struct Vector_1404EF360
{
    Component_1404DD630* pBegin;
    Component_1404DD630* pEnd;
    Component_1404DD630* pCapacity;
};

// Paged sparse set of entities with one 16-byte component per entity, and the delegates told when one is added.
struct Pool_1404DD630
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_1404EF360 tValues;           // 0x38
    Delegate_1404EF360* pBegin;         // 0x50
    Delegate_1404EF360* pEnd;           // 0x58
};

struct Registry_140511600
{
    Pool_1404DD630& Assure();   // 0x0000000140511600
};

void sub_000000014052F6C0(Vector_1404EF360* pVector, const Component_1404DD630* pValue);   // 0x000000014052F6C0
void sub_00000001404CAC50(Pool_1404DD630* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert other units declared on their own pool views

// EnTT emplace: adds a zeroed component for nEntity, tells the delegates and returns the new component.
// 0x00000001404EF360
Component_1404DD630* sub_00000001404EF360(Registry_140511600* pRegistry, unsigned int nEntity)
{
    Pool_1404DD630* pPool = &pRegistry->Assure();
    Component_1404DD630 tValue;
    sub_000000014052F6C0(&pPool->tValues, &tValue);
    sub_00000001404CAC50(pPool, nEntity);
    Delegate_1404EF360* pEnd = pPool->pEnd;
    for (Delegate_1404EF360* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
