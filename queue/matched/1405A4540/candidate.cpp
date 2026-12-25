struct Instance_1407CCF60;
struct Object_140953100;
struct Shown_1405A4540
{
    char pad00[0x10];
    void* pInstance;                        // 0x10
    char pad18[4];
    bool bShown;                            // 0x1C
};
struct Component_1405A4540
{
    Shown_1405A4540* pShown;                 // 0x00
    char pad08[0x20 - 0x08];
    int nShowing;                           // 0x20
    int nHiding;                            // 0x24
    bool bKeep;                             // 0x28
};
struct Registry_1405A4540
{
    char pad00[0x30];
    unsigned int* pEntities;                // 0x30
    unsigned int* pEntitiesEnd;             // 0x38
    char pad40[0x20];
    unsigned int nNextFree;                 // 0x60
};
struct Registry_1404DA110;
struct Component_1404DD2E0;
enum class Entity : unsigned int {};
void* sub_000000014066B4D0();   // 0x000000014066B4D0
Component_1404DD2E0* sub_00000001404DD2E0(Registry_1404DA110* pRegistry, Entity nEntity);   // 0x00000001404DD2E0
void sub_0000000140E80E20(Instance_1407CCF60* pInstance, bool b);   // 0x0000000140E80E20
namespace entt { class registry; enum class entity : unsigned int; }
void sub_00000001404C5100(entt::registry* pRegistry, entt::entity nEntity);   // 0x00000001404C5100
void sub_0000000140E80C40(Object_140953100* pObject, int nFlags);   // 0x0000000140E80C40
struct Handle_1405A4540
{
    char pad00[0x18];
    unsigned int nEntity;                   // 0x18
    bool bOnce;                             // 0x1C
};
inline bool IsValid_1405A4540(Registry_1405A4540* p, unsigned int nEntity)
{
    const unsigned long long nIndex = nEntity & 0xFFFFF;
    return nIndex < static_cast<unsigned long long>(p->pEntitiesEnd - p->pEntities) && p->pEntities[nIndex] == nEntity;
}
inline void Destroy_1405A4540(Registry_1405A4540* p, unsigned int nEntity)
{
    sub_00000001404C5100(reinterpret_cast<entt::registry*>(p), static_cast<entt::entity>(nEntity));
    const unsigned int nIndex = nEntity & 0xFFFFF;
    p->pEntities[nIndex] = ((nEntity & 0xFFF00000) + 0x100000) | p->nNextFree;
    p->nNextFree = nIndex;
}

// Lets go of the effect: one shown once is hidden or its entity destroyed, another is stopped.
// 0x00000001405A4540
void sub_00000001405A4540(Handle_1405A4540* pHandle)
{
    Registry_1405A4540* pRegistry = static_cast<Registry_1405A4540*>(sub_000000014066B4D0());
    if (!IsValid_1405A4540(pRegistry, pHandle->nEntity))
        return;
    Component_1405A4540* pComponent = reinterpret_cast<Component_1405A4540*>(sub_00000001404DD2E0(reinterpret_cast<Registry_1404DA110*>(pRegistry), static_cast<Entity>(pHandle->nEntity)));
    if (!pComponent)
        return;
    if (pHandle->bOnce)
    {
        pComponent->nShowing = 0;
        if (pComponent->bKeep)
        {
            Shown_1405A4540* pShown = pComponent->pShown;
            pShown->bShown = false;
            Instance_1407CCF60*& pInstance = reinterpret_cast<Instance_1407CCF60*&>(pShown->pInstance);
            if (pInstance)
                sub_0000000140E80E20(pInstance, false);

        }
        else
            Destroy_1405A4540(pRegistry, pHandle->nEntity);
    }
    else if (pComponent->pShown)
    {
        if (pComponent->pShown->pInstance)
            sub_0000000140E80C40(static_cast<Object_140953100*>(pComponent->pShown->pInstance), 0);
        pComponent->nHiding = 0;
    }
}
