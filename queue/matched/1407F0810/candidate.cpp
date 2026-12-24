#include <new>
struct Delegate_1407F0810
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct Vector3_1407F0810
{
    float x, y, z;
};
static const Vector3_1407F0810 g_0000000141579DD0 = { 1.0f, 1.0f, 1.0f };   // 0x0000000141579DD0

// The 0x60-byte component.
struct Component_1407F0810
{
    char unk0x00[0x30];
    unsigned int nTarget = 0xFFFFF;         // 0x30, no entity
    int n34 = 1;                            // 0x34
    char unk0x38[0x08];
    float f40 = 1.5f;                       // 0x40
    int n44 = 1;                            // 0x44
    int n48 = 0;                            // 0x48
    Vector3_1407F0810 tScale = g_0000000141579DD0;   // 0x4C
    char unk0x58[0x08];

    Component_1407F0810() {}
};

struct Vector_1407F0810
{
    Component_1407F0810* pBegin;
    Component_1407F0810* pEnd;
    Component_1407F0810* pCapacity;
};

// Paged sparse set of entities with one component per entity, and the delegates told when one is added.
struct PoolView_1407F0810
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_1407F0810 tValues;           // 0x38
    Delegate_1407F0810* pBegin;         // 0x50
    Delegate_1407F0810* pEnd;           // 0x58
};

struct Pool_1405375E0;
struct Registry_1405375E0
{
    Pool_1405375E0& Assure();   // 0x00000001405375E0
};

Component_1407F0810* sub_0000000140847660(Vector_1407F0810* pVector, Component_1407F0810* pWhere);   // 0x0000000140847660
void sub_00000001404CAC50(PoolView_1407F0810* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert other units declared on their own pool views

// std::vector::emplace_back with no arguments.
inline Component_1407F0810& EmplaceBack_1407F0810(Vector_1407F0810* pVector)
{
    Component_1407F0810* pWhere = pVector->pEnd;
    if (pWhere != pVector->pCapacity)
    {
        new (pWhere) Component_1407F0810;
        ++pVector->pEnd;
        return *pWhere;
    }
    return *sub_0000000140847660(pVector, pWhere);
}

// EnTT emplace: adds a default component for nEntity, tells the delegates and returns the new component.
// 0x00000001407F0810
Component_1407F0810* sub_00000001407F0810(Registry_1405375E0* pRegistry, unsigned int nEntity)
{
    PoolView_1407F0810* pPool = reinterpret_cast<PoolView_1407F0810*>(&pRegistry->Assure());
    EmplaceBack_1407F0810(&pPool->tValues);
    sub_00000001404CAC50(pPool, nEntity);
    Delegate_1407F0810* pEnd = pPool->pEnd;
    for (Delegate_1407F0810* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
