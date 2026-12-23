extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

enum class Entity : unsigned int {};

struct Registry_14053B080;
struct Registry_14058CBB0;
struct Instance_1415BB0D0;

struct Shared_14092DC40
{
    char pad00[0xC4];
    volatile long nRefs;            // 0xC4
};

struct Source_14092DC40
{
    char pad00[0x20];
    Shared_14092DC40* pShared;      // 0x20
};

struct Component_14055C660
{
    Source_14092DC40* pSource;      // 0x00
    char aData[0x80];
};

// A counted reference: taking a copy adds one to the target's count.
struct Ref_14092DC40
{
    Shared_14092DC40* p;
    explicit Ref_14092DC40(Shared_14092DC40* pShared) : p(pShared)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    Ref_14092DC40(const Ref_14092DC40& tOther);
    ~Ref_14092DC40();
};

struct Node_14092DC40
{
    char pad00[0x38];
    Source_14092DC40* pSource;      // 0x38
};

struct Component_1405FC4D0
{
    Node_14092DC40* pNode;          // 0x00
    char pad08[0x18];
    int n20;                        // 0x20
    char pad24[0x4];
    bool b28;                       // 0x28
};

void* sub_00000001406DB100();   // 0x00000001406DB100
bool sub_000000014058CBB0(Registry_14058CBB0* pThis, unsigned int nEntity);   // 0x000000014058CBB0
Component_14055C660* sub_000000014055C660(Registry_14053B080* pRegistry, Entity nEntity);   // 0x000000014055C660
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30
Node_14092DC40* sub_000000014087C060(Instance_1415BB0D0* pInstance, void* pKey, Ref_14092DC40 tShared);   // 0x000000014087C060
struct Registry_140548960;
Component_1405FC4D0* sub_00000001405FC4D0(Registry_140548960* pRegistry, unsigned int nEntity);   // 0x00000001405FC4D0

// 0x000000014092DC40
Node_14092DC40* sub_000000014092DC40(void* pUnused, void* pKey, unsigned int nEntity)
{
    return [pUnused, &pKey, nEntity]() mutable -> Node_14092DC40*
    {
    void* pRegistry = sub_00000001406DB100();
    if (sub_000000014058CBB0(static_cast<Registry_14058CBB0*>(pRegistry), nEntity))
        return nullptr;
    Node_14092DC40* pNode = nullptr;
    Component_14055C660* pComponent = sub_000000014055C660(static_cast<Registry_14053B080*>(pRegistry), static_cast<Entity>(nEntity));
    if (pComponent)
    {
        Instance_1415BB0D0* pInstance = sub_000000014085BA30();
        pNode = sub_000000014087C060(pInstance, pKey, Ref_14092DC40(pComponent->pSource->pShared));
        if (pNode)
        {
            pNode->pSource = pComponent->pSource;
            Component_1405FC4D0* pSlot = sub_00000001405FC4D0((Registry_140548960*)pRegistry, nEntity);
            pSlot->pNode = pNode;
            pSlot->n20 = 0;
            pSlot->b28 = true;
        }
    }
    return pNode;
}();
}
