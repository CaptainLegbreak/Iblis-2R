// iblis: std:c++17
// When the state's kind (3 and 5 are one group, the rest the other) changed or was never applied: sets or clears bit 9
// of the flags on every entity in the matching list, notifying each change, and records the kind as applied.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedDecrement)
enum class Entity : unsigned int {};
struct Component_14055C660;
struct Registry_14053B080;
Component_14055C660* sub_000000014055C660(Registry_14053B080* pRegistry, Entity nEntity);   // 0x000000014055C660
void sub_000000014091A030(unsigned int* pFlags);   // 0x000000014091A030

struct EntityList_1405B5740
{
    char aPad00[0x10];
    Entity* pData;                          // 0x10
    unsigned long long nCount;              // 0x18
};

struct RefCount_1405B5740
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

template <class T>
struct SharedPtr_1405B5740
{
    T* pObject;                             // 0x00
    RefCount_1405B5740* pRep;               // 0x08
    ~SharedPtr_1405B5740()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            RefCount_1405B5740* p = pRep;
            p->Destroy();
            if (_InterlockedExchangeAdd(&p->nWeaks, -1) - 1 == 0)
                pRep->DeleteThis();
        }
    }
    T* operator->() const { return pObject; }
    explicit operator bool() const { return pObject != nullptr; }
};

struct Source_1405B5740
{
    SharedPtr_1405B5740<EntityList_1405B5740> Find(void* pKey, bool bCreate);   // 0x0000000140559CD0
};

struct Kind_1405B5740
{
    char aPad00[0xC];
    int nKind;                              // 0x0C
};

struct Info_1405B5740
{
    void* pKey;                             // 0x00
    Kind_1405B5740* pKind;                  // 0x08
};

struct Applied_1405B5740
{
    bool bApplied;                          // 0x00
    bool bGroup;                            // 0x01
};

struct Event_1405B5740
{
    void* pUnused;                          // 0x00
    Info_1405B5740* pInfo;                  // 0x08
    Applied_1405B5740* pApplied;            // 0x10
};

struct Context_1405B5740
{
    Registry_14053B080* pRegistry;          // 0x00
};

inline void SetFlag_1405B5740(unsigned int* pFlags, unsigned int nValue)
{
    if (*pFlags != nValue)
    {
        *pFlags = nValue;
        sub_000000014091A030(pFlags);
    }
}

struct Handler_1405B5740
{
    Source_1405B5740* pSource;              // 0x00
    Context_1405B5740** ppContext;          // 0x08
    void operator()(const Event_1405B5740& tEvent) const;
};

// 0x00000001405B5740
void Handler_1405B5740::operator()(const Event_1405B5740& tEvent) const
{
    Info_1405B5740* pInfo = tEvent.pInfo;
    Applied_1405B5740* pApplied = tEvent.pApplied;
    if (!pInfo->pKind)
        return;
    const int nKind = pInfo->pKind->nKind;
    const bool bGroup = nKind != 3 && nKind != 5;
    if (pApplied->bGroup == bGroup && pApplied->bApplied)
        return;
    SharedPtr_1405B5740<EntityList_1405B5740> pList = pSource->Find(pInfo->pKey, true);
    if (pList)
    {
        for (Entity* p = pList->pData, *pEnd = pList->pData + pList->nCount; p != pEnd; ++p)
        {
            Component_14055C660* pComponent = sub_000000014055C660((*ppContext)->pRegistry, *p);
            if (pComponent)
            {
                unsigned int* pFlags = *reinterpret_cast<unsigned int**>(pComponent);
                if (bGroup)
                    SetFlag_1405B5740(pFlags, *pFlags | 0x200);
                else
                    SetFlag_1405B5740(pFlags, *pFlags & ~0x200u);
            }
        }
        pApplied->bGroup = bGroup;
        pApplied->bApplied = true;
    }
}
