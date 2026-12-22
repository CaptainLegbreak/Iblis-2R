#include <new>
struct Delegate_140861A50
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct Vector3_140861A50
{
    float x, y, z;
};
static const Vector3_140861A50 g_000000014165BB70 = { 1.0f, 1.0f, 1.0f };   // 0x000000014165BB70

// The 0x60-byte component.
struct Component_140861A50
{
    char unk0x00[0x30];
    unsigned int nTarget = 0xFFFFF;         // 0x30, no entity
    int n34 = 1;                            // 0x34
    char unk0x38[0x08];
    float f40 = 1.5f;                       // 0x40
    int n44 = 1;                            // 0x44
    int n48 = 0;                            // 0x48
    Vector3_140861A50 tScale = g_000000014165BB70;   // 0x4C
    char unk0x58[0x08];

    Component_140861A50() {}
};

struct Vector_140861A50
{
    Component_140861A50* pBegin;
    Component_140861A50* pEnd;
    Component_140861A50* pCapacity;
};

// Paged sparse set of entities with one component per entity, and the delegates told when one is added.
struct PoolView_140861A50
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_140861A50 tValues;           // 0x38
    Delegate_140861A50* pBegin;         // 0x50
    Delegate_140861A50* pEnd;           // 0x58
};

struct Pool_1405A5F10;
struct Registry_1405A5F10
{
    Pool_1405A5F10& Assure();   // 0x00000001405A5F10
};

Component_140861A50* sub_00000001408B8B60(Vector_140861A50* pVector, Component_140861A50* pWhere);   // 0x00000001408B8B60
void sub_00000001405394F0(PoolView_140861A50* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views

// std::vector::emplace_back with no arguments.
inline Component_140861A50& EmplaceBack_140861A50(Vector_140861A50* pVector)
{
    Component_140861A50* pWhere = pVector->pEnd;
    if (pWhere != pVector->pCapacity)
    {
        new (pWhere) Component_140861A50;
        ++pVector->pEnd;
        return *pWhere;
    }
    return *sub_00000001408B8B60(pVector, pWhere);
}

// EnTT emplace: adds a default component for nEntity, tells the delegates and returns the new component.
// 0x0000000140861A50
Component_140861A50* sub_0000000140861A50(Registry_1405A5F10* pRegistry, unsigned int nEntity)
{
    PoolView_140861A50* pPool = reinterpret_cast<PoolView_140861A50*>(&pRegistry->Assure());
    EmplaceBack_140861A50(&pPool->tValues);
    sub_00000001405394F0(pPool, nEntity);
    Delegate_140861A50* pEnd = pPool->pEnd;
    for (Delegate_140861A50* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
