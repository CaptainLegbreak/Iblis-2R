// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd)

enum class Entity : unsigned int {};

struct Instance_1407CCF60;
void sub_0000000140E80CF0(Instance_1407CCF60* pInstance, float fVolume);   // 0x0000000140E80CF0
void* sub_000000014066B4D0();   // 0x000000014066B4D0
struct Node_1408BC4F0
{
    char a00[0x10];
    Instance_1407CCF60* pInstance;          // 0x10
    char a18[3];
    bool bMuted;                            // 0x1B

    void SetMuted(bool b)
    {
        if (bMuted != b)
        {
            bMuted = b;
            if (pInstance)
                sub_0000000140E80CF0(pInstance, b ? 0.0f : 1.0f);
        }
    }
};
struct Component_1404DD350
{
    Node_1408BC4F0* pNode;                  // 0x00
    char a08[0x28];
};
using Pool_1404DD350 = entt::basic_storage<Entity, Component_1404DD350>;

struct Registry_1404DA110
{
    Pool_1404DD350& Assure();   // 0x00000001404DA110
};

struct RefCount
{
    virtual ~RefCount();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};
static inline int Decrement(long* p)
{
    const int n = _InterlockedExchangeAdd(p, -1);
    return n - 1;
}
struct EntityList_1404DD350
{
    char a00[0x10];
    const Entity* pEntities;                // 0x10
    unsigned long long nCount;              // 0x18
};
struct SharedList_1404DD350
{
    EntityList_1404DD350* pObject;          // 0x00
    RefCount* pCounts;                      // 0x08

    SharedList_1404DD350(const SharedList_1404DD350& t);
    ~SharedList_1404DD350()
    {
        RefCount* const p = pCounts;
        if (p && Decrement(&p->nUses) == 0)
        {
            p->Destroy();
            if (Decrement(&p->nWeaks) == 0)
                p->DeleteThis();
        }
    }
};

// Mutes or unmutes what every entity of the list plays.
// 0x00000001404DD350
void sub_00000001404DD350(SharedList_1404DD350 tList, bool bMuted)
{
    Registry_1404DA110* const pRegistry = static_cast<Registry_1404DA110*>(sub_000000014066B4D0());
    const EntityList_1404DD350& t = *tList.pObject;
    const Entity* const pEnd = t.pEntities + t.nCount;
    for (const Entity* p = t.pEntities; p != pEnd; ++p)
    {
        const Entity nEntity = *p;
        Pool_1404DD350* const pPool = &pRegistry->Assure();
        Component_1404DD350* const pComponent = pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
        if (pComponent && pComponent->pNode)
            pComponent->pNode->SetMuted(bMuted);
    }
}
