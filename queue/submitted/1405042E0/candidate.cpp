#include <intrin.h>
// The counts of a shared pointer.
struct Counts_1405042E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void FreeValue();               // 0x10
    virtual void FreeCounts();              // 0x18
    volatile long nRefs;                    // 0x08
    volatile long nWeakRefs;                // 0x0C

    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
        {
            FreeValue();
            const long nLeft = _InterlockedExchangeAdd(&nWeakRefs, -1);
            if (nLeft - 1 == 0)
                FreeCounts();
        }
    }
};
struct Node_1405042E0
{
    char pad00[0x10];
    unsigned int* pFirst;                   // 0x10
    unsigned long long nCount;              // 0x18
    unsigned int* begin() const { return pFirst; }
    unsigned int* end() const { return pFirst + nCount; }
};
struct NodePtr_1405042E0
{
    Node_1405042E0* p;                      // 0x00
    Counts_1405042E0* pCounts;              // 0x08

    NodePtr_1405042E0() : p(nullptr), pCounts(nullptr) {}
    NodePtr_1405042E0(const NodePtr_1405042E0& t);
    __forceinline ~NodePtr_1405042E0()
    {
        Counts_1405042E0* const pOld = pCounts; if (pOld) pOld->Release();
    }
};
struct Instance_1407CCF60;
void sub_0000000140E80E20(Instance_1407CCF60* pInstance, bool b);   // 0x0000000140E80E20
// A thing in the scene that can be shown or hidden.
struct Visual_1405042E0
{
    char pad00[0x10];
    Instance_1407CCF60* pInstance;          // 0x10
    char pad18[0x04];
    bool bShown;                            // 0x1C

    __forceinline void Show(bool b)
    {
        bShown = b;
        Instance_1407CCF60*& r = pInstance;
        if (r)
            sub_0000000140E80E20(r, b);
    }
};
struct Component_1404DD2E0
{
    Visual_1405042E0* pNode;              // 0x00
    char pad08[0x28];
};
struct Registry_1404DA110
{
    char pad00[0x30];
    unsigned int* pEntities;                // 0x30
    unsigned int* pEntitiesEnd;             // 0x38

    bool Valid(unsigned int nEntity) const
    {
        const unsigned long long nPlace = nEntity & 0xFFFFF;
        return nPlace < (unsigned long long)(pEntitiesEnd - pEntities) && pEntities[nPlace] == nEntity;
    }
};
enum class Entity : unsigned int {};
Component_1404DD2E0* sub_00000001404DD2E0(Registry_1404DA110* pRegistry, Entity nEntity);   // 0x00000001404DD2E0
struct Scene_1405042E0
{
    Registry_1404DA110* pRegistry;          // 0x00
};
struct World_1405042E0
{
    Scene_1405042E0* pScene;                // 0x00
};
struct Owner_1405042E0
{
    void* p00;                              // 0x00
    World_1405042E0* pWorld;                // 0x08

    void sub_00000001405042E0(NodePtr_1405042E0 pList, struct Unit_1405042E0* pUnit, bool bShow);
    void Show(const NodePtr_1405042E0& pList, struct Unit_1405042E0* pUnit, bool bShow);
    Registry_1404DA110* Registry() const { return pWorld->pScene->pRegistry; }
};
struct Unit_1405042E0
{
    char pad00[0x98];
    unsigned int nVisual;                   // 0x98
};

__forceinline void Owner_1405042E0::Show(const NodePtr_1405042E0& pList, Unit_1405042E0* pUnit, bool bShow)
{
    if (Registry()->Valid(pUnit->nVisual))
    {
        if (Component_1404DD2E0* const pComponent = sub_00000001404DD2E0(Registry(), (Entity)pUnit->nVisual))
            pComponent->pNode->Show(bShow);
        return;
    }
    for (const unsigned int nEntity : *pList.p)
    {
        if (Component_1404DD2E0* const pComponent = sub_00000001404DD2E0(Registry(), (Entity)nEntity))
        {
            pUnit->nVisual = nEntity;
            pComponent->pNode->Show(bShow);
            break;
        }
    }
}

// Shows or hides a unit's visual; when the unit has none any more it takes the first one of the node's.
// 0x00000001405042E0
void Owner_1405042E0::sub_00000001405042E0(NodePtr_1405042E0 pList, Unit_1405042E0* pUnit, bool bShow)
{
    Show(pList, pUnit, bShow);
}
