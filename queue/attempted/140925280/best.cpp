// 0x0000000140925280  set or clear flag bits on every entity of a group that has the flag component
#include <intrin.h>
enum class Entity : unsigned int {};

struct RefCount_140925280
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();       // 0x10
    virtual void DeleteThis();    // 0x18
    long volatile nUses;          // 0x08
    long volatile nWeaks;         // 0x0C
};

struct EntityList_140925280
{
    char aPad00[0x10];
    Entity* pData;              // 0x10
    unsigned long long nCount;  // 0x18
};

struct Weak_140925280
{
    EntityList_140925280* pObject;
    RefCount_140925280* pRep;
};

struct Component_14054C140
{
    char aPad00[0x48];
    Weak_140925280 tEntities;           // 0x48
    char aPad58[0x8];
};
struct Registry_140580220;
Component_14054C140* sub_000000014054C140(Registry_140580220* pRegistry, Entity nEntity);   // 0x000000014054C140

struct Component_14055C660;
struct Registry_14053B080;
Component_14055C660* sub_000000014055C660(Registry_14053B080* pRegistry, Entity nEntity);   // 0x000000014055C660
void* sub_00000001406DB100();   // 0x00000001406DB100
void sub_000000014091A030(unsigned int* pFlags);   // 0x000000014091A030

inline void SetFlag_140925280(unsigned int* pFlags, unsigned int nValue)
{
    if (*pFlags != nValue)
    {
        *pFlags = nValue;
        sub_000000014091A030(pFlags);
    }
}

struct Shared_140925280
{
    EntityList_140925280* pObject;
    RefCount_140925280* pRep;

    explicit Shared_140925280(const Weak_140925280& tWeak) : pObject(nullptr), pRep(nullptr)
    {
        RefCount_140925280* pWeakRep = tWeak.pRep;
        if (pWeakRep)
        {
            long nCount;
            do
            {
                nCount = __iso_volatile_load32(reinterpret_cast<volatile int*>(const_cast<long*>(&pWeakRep->nUses)));
                if (nCount == 0)
                    return;
            } while (_InterlockedCompareExchange(&pWeakRep->nUses, nCount + 1, nCount) != nCount);
            pObject = tWeak.pObject;
            pRep = pWeakRep;
        }
    }
    ~Shared_140925280()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRep->DeleteThis();
        }
    }
};

// 0x0000000140925280
void sub_0000000140925280(unsigned int nMask, bool bSet, Entity nGroup)
{
    void* pRegistry = sub_00000001406DB100();
    Component_14054C140* pGroup = sub_000000014054C140(static_cast<Registry_140580220*>(pRegistry), nGroup);
    if (!pGroup)
        return;
    Shared_140925280 tList(pGroup->tEntities);
    if (EntityList_140925280* pList = tList.pObject)
    {
        for (Entity* p = pList->pData, *pEnd = pList->pData + pList->nCount; p != pEnd; ++p)
        {
            Component_14055C660* pComponent = sub_000000014055C660(static_cast<Registry_14053B080*>(pRegistry), *p);
            if (pComponent)
            {
                unsigned int* pFlags = *reinterpret_cast<unsigned int**>(pComponent);
                SetFlag_140925280(pFlags, bSet ? *pFlags | nMask : ~nMask & *pFlags);
            }
        }
    }
}
