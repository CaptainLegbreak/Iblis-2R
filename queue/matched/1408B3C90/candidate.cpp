// Sets or clears flag bits on every entity of a group that has the flag component.
#include <intrin.h>
#include <atomic>

// A shared object's reference counts.
struct RefCount_1408B3C90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    bool AddRefIfUsed()
    {
        int nCount;
        do
        {
            nCount = nUses;
            if (nCount == 0)
                return false;
        } while (_InterlockedCompareExchange((long*)&nUses, nCount + 1, nCount) != nCount);
        return true;
    }
    void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                DeleteThis();
        }
    }
};

enum class Entity : unsigned int {};
struct EntityList_1408B3C90
{
    char aPad00[0x10];
    Entity* pData;              // 0x10
    unsigned long long nCount;  // 0x18
};

struct WeakRef_1408B3C90
{
    EntityList_1408B3C90* pObject;          // 0x00
    RefCount_1408B3C90* pRep;               // 0x08
};

struct Shared_1408B3C90
{
    EntityList_1408B3C90* pObject;          // 0x00
    RefCount_1408B3C90* pRep;               // 0x08

    Shared_1408B3C90() : pObject(nullptr), pRep(nullptr) {}
    ~Shared_1408B3C90()
    {
        if (pRep)
            pRep->Release();
    }
};

inline Shared_1408B3C90 Lock(const WeakRef_1408B3C90& tWeak)
{
    Shared_1408B3C90 t;
    t.pRep = tWeak.pRep;
    if (t.pRep)
    {
        if (t.pRep->AddRefIfUsed())
            t.pObject = tWeak.pObject;
        else
            t.pRep = nullptr;
    }
    return t;
}

struct Component_1404DD8A0
{
    char aPad00[0x48];
    WeakRef_1408B3C90 tEntities;           // 0x48
    char aPad58[0x8];
};
struct Registry_140511810;
Component_1404DD8A0* sub_00000001404DD8A0(Registry_140511810* pRegistry, Entity nEntity);   // 0x00000001404DD8A0

struct Component_1404EDD10;
struct Registry_1404CC7E0;
Component_1404EDD10* sub_00000001404EDD10(Registry_1404CC7E0* pRegistry, Entity nEntity);   // 0x00000001404EDD10
void* sub_000000014066B4D0();   // 0x000000014066B4D0
struct Filter_1408A8A20;
void sub_00000001408A8A20(Filter_1408A8A20* pFilter);   // 0x00000001408A8A20

// The flags at the start of a filter; a change rebuilds its lists.
struct Filter_1408A8A20
{
    unsigned int nFlags;                    // 0x00

    void Set(unsigned int nNew)
    {
        if (nFlags != nNew)
        {
            nFlags = nNew;
            sub_00000001408A8A20(this);
        }
    }
    void Add(unsigned int nMask) { Set(nFlags | nMask); }
    void Remove(unsigned int nMask) { Set(nFlags & ~nMask); }
};

// 0x00000001408B3C90
void sub_00000001408B3C90(unsigned int nMask, bool bSet, Entity nGroup)
{
    void* pRegistry = sub_000000014066B4D0();
    Component_1404DD8A0* pGroup = sub_00000001404DD8A0(static_cast<Registry_140511810*>(pRegistry), nGroup);
    if (!pGroup)
        return;
    const Shared_1408B3C90 tList = Lock(pGroup->tEntities);
    if (EntityList_1408B3C90* pList = tList.pObject)
    {
        for (Entity* p = pList->pData, *pEnd = pList->pData + pList->nCount; p != pEnd; ++p)
        {
            Component_1404EDD10* pComponent = sub_00000001404EDD10(static_cast<Registry_1404CC7E0*>(pRegistry), *p);
            if (pComponent)
            {
                Filter_1408A8A20& tFilter = **reinterpret_cast<Filter_1408A8A20**>(pComponent);
                if (bSet)
                    tFilter.Add(nMask);
                else
                    tFilter.Remove(nMask);
            }
        }
    }
}
