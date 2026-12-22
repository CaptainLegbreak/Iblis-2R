#include <atomic>

// The shared pointer's control block.
struct RefCount_140600270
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


struct Item_140600270
{
    char aUnk00[0x10];                      // 0x00
    float fCurrent;                         // 0x10
    float fTarget;                          // 0x14
    float fRate;                            // 0x18
    int nId;                                // 0x1C
    char aUnk20[0x28];                      // 0x20
};

struct Target_140600270
{
    char aUnk00[0x30];                      // 0x00
    Item_140600270* pItems;                 // 0x30
    long long nItems;                       // 0x38

    __forceinline Item_140600270* Find(int nId)
    {
        Item_140600270* pFound = nullptr;
        for (Item_140600270 *p = pItems, *pEnd = pItems + nItems; p != pEnd; ++p)
            if (p->nId == nId)
            {
                pFound = p;
                break;
            }
        return pFound;
    }
    Item_140600270* begin() { return pItems; }
    Item_140600270* end() { return pItems + nItems; }
    __forceinline bool IsOn(int nId)
    {
        Item_140600270* p = Find(nId);
        return p && p->fCurrent > 0.0f;
    }
};

struct WeakPtr_140600270
{
    Target_140600270* pObject;              // 0x00
    RefCount_140600270* pRep;               // 0x08
};
struct StrongPtr_140600270
{
    Target_140600270* pObject = nullptr;
    RefCount_140600270* pRep = nullptr;

    StrongPtr_140600270(const WeakPtr_140600270& tWeak)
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

    ~StrongPtr_140600270()
    {
        if (pRep)
            pRep->Release();
    }
};

struct Switch_140601BA0
{
    char aUnk00[4];                         // 0x00
    int nId;                                // 0x04
    char aUnk08[0x48];                      // 0x08
};
bool sub_00000001405FD4E0(Switch_140601BA0* pSwitch);   // 0x00000001405FD4E0

struct Rule_140600270
{
    char aUnk00[8];                         // 0x00
    Switch_140601BA0 tFirst;                // 0x08
    Switch_140601BA0 tSecond;               // 0x58
    char aUnkA8[0x10];                      // 0xA8
    int nKind;                              // 0xB8
    int nUnkBC;                             // 0xBC
};

struct Owner_140600270
{
    Rule_140600270* pRules;                 // 0x000
    unsigned long long nRules;              // 0x008
    char aUnk010[0x308];                    // 0x010
    WeakPtr_140600270 tTarget;              // 0x318

    bool HasActiveRule();
};

// Whether a rule of kind 2 has all its switches on: those of its two that are alive, and at least one.
// 0x0000000140600270
bool Owner_140600270::HasActiveRule()
{
    StrongPtr_140600270 tTargetNow(tTarget);
    Target_140600270* pTarget = tTargetNow.pObject;
    for (Rule_140600270 *p = pRules, *pEnd = pRules + nRules; p != pEnd; ++p)
    {
        if (p->nKind != 2)
            continue;
        const bool bFirst = sub_00000001405FD4E0(&p->tFirst);
        const bool bSecond = sub_00000001405FD4E0(&p->tSecond);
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
