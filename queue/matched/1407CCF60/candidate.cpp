// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};

struct Group_140E78350;
struct Instance_1407CCF60
{
    char a00[0x38];
    int nIndex;                             // 0x38
    char a3C[0x54];
    Group_140E78350* pGroup;                // 0x90
};
struct Node_1408BC4F0
{
    char a00[0x10];
    Instance_1407CCF60* pInstance;          // 0x10
    bool bPlaying;                          // 0x18

    bool IsPlaying() const 
    {
        if (pInstance)
            return pInstance->nIndex >= 0;
        return bPlaying;
    }
};
struct Component_1407CCF60
{
    Node_1408BC4F0* pNode;                  // 0x00
    char a08[0x28];
};
using Pool_1407CCF60 = entt::basic_storage<Entity, Component_1407CCF60>;

struct Registry_1404DA110
{
    Pool_1407CCF60& Assure();   // 0x00000001404DA110
};
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
struct Object_140953100;
void sub_0000000140E80C40(Object_140953100* pObject, int nFlags);   // 0x0000000140E80C40

struct Indices_1407CCF60
{
    const int* pData;                       // 0x00
    int nCount;                             // 0x08
};
void sub_0000000140E78350(Group_140E78350* pGroup, const Indices_1407CCF60& tIndices);   // 0x0000000140E78350

struct Entities_1407CCF60
{
    const Entity* pData;                    // 0x00
    unsigned long long nCount;              // 0x08

    const Entity* begin() const { return pData; }
    const Entity* end() const { return pData + nCount; }
};
struct Context_1407CCF60
{
    Registry_1404DA110* pRegistry;          // 0x00
};

static __forceinline void Remove_1407CCF60(Group_140E78350* pGroup, int nIndex)
{
    const Indices_1407CCF60 tIndices = { &nIndex, 1 };
    sub_0000000140E78350(pGroup, tIndices);
}

struct Key_1407CCF60
{
    void* p;                                // 0x00
};

// Stops what the entities in the list play and takes it out of its group.
// 0x00000001407CCF60
void sub_00000001407CCF60(void* pUnused0, Key_1407CCF60 tKeyArg, const Entities_1407CCF60& tEntities, const Context_1407CCF60& tContext)
{
    Registry_1404DA110* const pRegistry = tContext.pRegistry;
    sub_00000001407EA880();
    const Key_1407CCF60 tKey = tKeyArg;   // not used here
    (void)tKey;
    for (const Entity nEntity : tEntities)
    {
        Pool_1407CCF60* const pPool = &pRegistry->Assure();
        Component_1407CCF60* const pComponent = pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
        if (pComponent && pComponent->pNode)
        {
            Node_1408BC4F0* const pNode = pComponent->pNode;
            Instance_1407CCF60* const pInstance = pNode->pInstance;
            if (pNode->IsPlaying() && pInstance)
            {
                sub_0000000140E80C40(reinterpret_cast<Object_140953100*>(pInstance), 0);
                if (pInstance->pGroup && pInstance->nIndex >= 0)
                    Remove_1407CCF60(pInstance->pGroup, pInstance->nIndex);
            }
        }
    }
}
