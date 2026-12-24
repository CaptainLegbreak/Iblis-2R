extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

enum class Entity : unsigned int {};

struct Registry_1404CC7E0;
struct Registry_14051E1E0;
struct Instance_14152C930;

struct Shared_1408BC4F0
{
    char pad00[0xC4];
    volatile long nRefs;            // 0xC4
};

struct Source_1408BC4F0
{
    char pad00[0x20];
    Shared_1408BC4F0* pShared;      // 0x20
};

struct Component_1404EDD10
{
    Source_1408BC4F0* pSource;      // 0x00
    char aData[0x80];
};

// A counted reference: taking a copy adds one to the target's count.
struct Ref_1408BC4F0
{
    Shared_1408BC4F0* p;
    explicit Ref_1408BC4F0(Shared_1408BC4F0* pShared) : p(pShared)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    Ref_1408BC4F0(const Ref_1408BC4F0& tOther);
    ~Ref_1408BC4F0();
};

struct Node_1408BC4F0
{
    char pad00[0x20];
    Source_1408BC4F0* pSource;      // 0x38
};

struct Component_14058D6E0
{
    Node_1408BC4F0* pNode;          // 0x00
    char pad08[0x18];
    int n20;                        // 0x20
    char pad24[0x4];
    bool b28;                       // 0x28
};

void* sub_000000014066B4D0();   // 0x000000014066B4D0
bool sub_000000014051E1E0(Registry_14051E1E0* pThis, unsigned int nEntity);   // 0x000000014051E1E0
Component_1404EDD10* sub_00000001404EDD10(Registry_1404CC7E0* pRegistry, Entity nEntity);   // 0x00000001404EDD10
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
Node_1408BC4F0* sub_000000014080AE50(Instance_14152C930* pInstance, void* pKey, Ref_1408BC4F0 tShared);   // 0x000000014080AE50
struct Registry_1404DA110;
Component_14058D6E0* sub_000000014058D6E0(Registry_1404DA110* pRegistry, unsigned int nEntity);   // 0x000000014058D6E0

// 0x00000001408BC4F0
Node_1408BC4F0* sub_00000001408BC4F0(void* pUnused, void* pKey, unsigned int nEntity)
{
    return [pUnused, &pKey, nEntity]() mutable -> Node_1408BC4F0*
    {
    void* pRegistry = sub_000000014066B4D0();
    if (sub_000000014051E1E0(static_cast<Registry_14051E1E0*>(pRegistry), nEntity))
        return nullptr;
    Node_1408BC4F0* pNode = nullptr;
    Component_1404EDD10* pComponent = sub_00000001404EDD10(static_cast<Registry_1404CC7E0*>(pRegistry), static_cast<Entity>(nEntity));
    if (pComponent)
    {
        Instance_14152C930* pInstance = sub_00000001407EA880();
        pNode = sub_000000014080AE50(pInstance, pKey, Ref_1408BC4F0(pComponent->pSource->pShared));
        if (pNode)
        {
            pNode->pSource = pComponent->pSource;
            Component_14058D6E0* pSlot = sub_000000014058D6E0((Registry_1404DA110*)pRegistry, nEntity);
            pSlot->pNode = pNode;
            pSlot->n20 = 0;
            pSlot->b28 = true;
        }
    }
    return pNode;
}();
}
