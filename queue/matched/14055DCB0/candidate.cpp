struct Delegate_14055DCB0
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct Words_14055DCB0
{
    void* pFirst;
    void* pSecond;
};

// The 16-byte component, value-initialised.
struct Component_14054BED0
{
    Component_14054BED0() : tWords() {}
    Words_14055DCB0 tWords;
};

struct Vector_14055DCB0
{
    Component_14054BED0* pBegin;
    Component_14054BED0* pEnd;
    Component_14054BED0* pCapacity;
};

// Paged sparse set of entities with one 16-byte component per entity, and the delegates told when one is added.
struct Pool_14054BED0
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_14055DCB0 tValues;           // 0x38
    Delegate_14055DCB0* pBegin;         // 0x50
    Delegate_14055DCB0* pEnd;           // 0x58
};

struct Registry_140580010
{
    Pool_14054BED0& Assure();   // 0x0000000140580010
};

void sub_000000014059DFF0(Vector_14055DCB0* pVector, const Component_14054BED0* pValue);   // 0x000000014059DFF0
void sub_00000001405394F0(Pool_14054BED0* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views

// EnTT emplace: adds a zeroed component for nEntity, tells the delegates and returns the new component.
// 0x000000014055DCB0
Component_14054BED0* sub_000000014055DCB0(Registry_140580010* pRegistry, unsigned int nEntity)
{
    Pool_14054BED0* pPool = &pRegistry->Assure();
    Component_14054BED0 tValue;
    sub_000000014059DFF0(&pPool->tValues, &tValue);
    sub_00000001405394F0(pPool, nEntity);
    Delegate_14055DCB0* pEnd = pPool->pEnd;
    for (Delegate_14055DCB0* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
