#include <atomic>

// The shared pointer's control block.
struct RefCount_1405913D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;     // 0x08
    std::atomic<int> nWeaks;    // 0x0C

    bool Lock()
    {
        int nCount;
        do
        {
            nCount = nUses.load();
            if (nCount == 0)
                return false;
        } while (!nUses.compare_exchange_strong(nCount, nCount + 1));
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


struct Item_1405913D0
{
    char aUnk00[0x10];                      // 0x00
    float fCurrent;                         // 0x10
    float fTarget;                          // 0x14
    float fRate;                            // 0x18
    int nId;                                // 0x1C
    char aUnk20[0x28];                      // 0x20
};

struct Target_1405913D0
{
    char aUnk00[0x30];                      // 0x00
    Item_1405913D0* pItems;                 // 0x30
    long long nItems;                       // 0x38

    __forceinline Item_1405913D0* Find(int nId)
    {
        Item_1405913D0* pFound = nullptr;
        for (Item_1405913D0 *p = pItems, *pEnd = pItems + nItems; p != pEnd; ++p)
            if (p->nId == nId)
            {
                pFound = p;
                break;
            }
        return pFound;
    }
    Item_1405913D0* begin() { return pItems; }
    Item_1405913D0* end() { return pItems + nItems; }
    __forceinline bool IsOn(int nId)
    {
        Item_1405913D0* p = Find(nId);
        return p && p->fCurrent > 0.0f;
    }
};

struct WeakPtr_1405913D0
{
    Target_1405913D0* pObject;              // 0x00
    RefCount_1405913D0* pRep;               // 0x08
};
struct StrongPtr_1405913D0
{
    Target_1405913D0* pObject = nullptr;
    RefCount_1405913D0* pRep = nullptr;

    StrongPtr_1405913D0(const WeakPtr_1405913D0& tWeak)
    {
        pRep = tWeak.pRep;
        if (pRep)
        {
            if (pRep->Lock())
                pObject = tWeak.pObject;
            else
                pRep = nullptr;
        }
    }

    ~StrongPtr_1405913D0()
    {
        if (pRep)
            pRep->Release();
    }
};

struct Switch_140592CE0
{
    char aUnk00[4];                         // 0x00
    int nId;                                // 0x04
    char aUnk08[0x48];                      // 0x08
};
bool sub_000000014058E6A0(Switch_140592CE0* pSwitch);   // 0x000000014058E6A0

struct Rule_1405913D0
{
    char aUnk00[8];                         // 0x00
    Switch_140592CE0 tFirst;                // 0x08
    Switch_140592CE0 tSecond;               // 0x58
    char aUnkA8[0x10];                      // 0xA8
    int nKind;                              // 0xB8
    int nUnkBC;                             // 0xBC
};

struct Owner_1405913D0
{
    Rule_1405913D0* pRules;                 // 0x000
    unsigned long long nRules;              // 0x008
    char aUnk010[0x308];                    // 0x010
    WeakPtr_1405913D0 tTarget;              // 0x318

    bool HasActiveRule();
};

// Whether a rule of kind 2 has all its switches on: those of its two that are alive, and at least one.
// 0x00000001405913D0
bool Owner_1405913D0::HasActiveRule()
{
    StrongPtr_1405913D0 tTargetNow(tTarget);
    Target_1405913D0* pTarget = tTargetNow.pObject;
    for (Rule_1405913D0 *p = pRules, *pEnd = pRules + nRules; p != pEnd; ++p)
    {
        if (p->nKind != 2)
            continue;
        const bool bFirst = sub_000000014058E6A0(&p->tFirst);
        const bool bSecond = sub_000000014058E6A0(&p->tSecond);
        if (!bFirst && !bSecond)
            continue;
        if (bFirst && !pTarget->IsOn(p->tFirst.nId))
            continue;
        if (bSecond && !pTarget->IsOn(p->tSecond.nId))
            continue;
        return true;
    }
    return false;
}
