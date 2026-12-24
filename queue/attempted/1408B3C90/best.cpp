// 0x00000001408B3C90  set or clear flag bits on every entity of a group that has the flag component
#include <intrin.h>
enum class Entity : unsigned int {};

struct RefCount_1408B3C90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();       // 0x10
    virtual void DeleteThis();    // 0x18
    long volatile nUses;          // 0x08
    long volatile nWeaks;         // 0x0C
};

struct EntityList_1408B3C90
{
    char aPad00[0x10];
    Entity* pData;              // 0x10
    unsigned long long nCount;  // 0x18
};

struct Weak_1408B3C90
{
    EntityList_1408B3C90* pObject;
    RefCount_1408B3C90* pRep;
};

struct Component_1404DD8A0
{
    char aPad00[0x48];
    Weak_1408B3C90 tEntities;           // 0x48
    char aPad58[0x8];
};
struct Registry_140511810;
Component_1404DD8A0* sub_00000001404DD8A0(Registry_140511810* pRegistry, Entity nEntity);   // 0x00000001404DD8A0

struct Component_1404EDD10;
struct Registry_1404CC7E0;
Component_1404EDD10* sub_00000001404EDD10(Registry_1404CC7E0* pRegistry, Entity nEntity);   // 0x00000001404EDD10
void* sub_000000014066B4D0();   // 0x000000014066B4D0
void sub_00000001408A8A20(unsigned int* pFlags);   // 0x00000001408A8A20

inline void SetFlag_1408B3C90(unsigned int* pFlags, unsigned int nValue)
{
    if (*pFlags != nValue)
    {
        *pFlags = nValue;
        sub_00000001408A8A20(pFlags);
    }
}

struct Shared_1408B3C90
{
    EntityList_1408B3C90* pObject;
    RefCount_1408B3C90* pRep;

    explicit Shared_1408B3C90(const Weak_1408B3C90& tWeak) : pObject(nullptr), pRep(nullptr)
    {
        RefCount_1408B3C90* pWeakRep = tWeak.pRep;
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
    ~Shared_1408B3C90()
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

// 0x00000001408B3C90
void sub_00000001408B3C90(unsigned int nMask, bool bSet, Entity nGroup)
{
    void* pRegistry = sub_000000014066B4D0();
    Component_1404DD8A0* pGroup = sub_00000001404DD8A0(static_cast<Registry_140511810*>(pRegistry), nGroup);
    if (!pGroup)
        return;
    Shared_1408B3C90 tList(pGroup->tEntities);
    if (EntityList_1408B3C90* pList = tList.pObject)
    {
        for (Entity* p = pList->pData, *pEnd = pList->pData + pList->nCount; p != pEnd; ++p)
        {
            Component_1404EDD10* pComponent = sub_00000001404EDD10(static_cast<Registry_1404CC7E0*>(pRegistry), *p);
            if (pComponent)
            {
                unsigned int* pFlags = *reinterpret_cast<unsigned int**>(pComponent);
                SetFlag_1408B3C90(pFlags, bSet ? *pFlags | nMask : ~nMask & *pFlags);
            }
        }
    }
}
