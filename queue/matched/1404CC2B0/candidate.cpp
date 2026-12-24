// Handler that copies the watched level requirement of an entity into its requirement component: when the event is for
// the wanted flags, it assigns or replaces the entity's component in the EnTT 3.2 registry.
// iblis: std:c++17
#include <vector>
struct Pool_1404CC5D0;
struct Registry_1404CC5D0
{
    void* pPools[3];                        // 0x00

    Pool_1404CC5D0& Assure();   // 0x00000001404CC5D0
};
struct Table_1408943E0;
void** sub_00000001404CF870(Table_1408943E0* pPool, unsigned int nEntity);   // 0x00000001404CF870

struct Requirement_1404CC2B0
{
    unsigned int nLevel;                    // 0x00
    bool bSet;                              // 0x04
};
struct Delegate_1404CC2B0
{
    void (*pFn)(const void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    const void* pInstance;                  // 0x08
};
struct Storage_1404CC2B0
{
    virtual void Slot0();
    std::vector<unsigned int*> aSparse;     // 0x08
    std::vector<unsigned int> aPacked;      // 0x20
    std::vector<Requirement_1404CC2B0> aPayload;   // 0x38
    std::vector<Delegate_1404CC2B0> aOnConstruct;  // 0x50
    std::vector<Delegate_1404CC2B0> aOnDestroy;    // 0x68
    std::vector<Delegate_1404CC2B0> aOnReplace;    // 0x80

    static unsigned long long Page(unsigned int nEntity) { return (nEntity & 0xFFFFF) >> 8; }
    static unsigned long long Offset(unsigned int nEntity) { return nEntity & 0xFF; }
    bool Has(unsigned int nEntity) const
    {
        const unsigned long long nPage = Page(nEntity);
        return nPage < aSparse.size() && aSparse[nPage] && (aSparse[nPage][Offset(nEntity)] & 0xFFFFF) != 0xFFFFF;
    }
    Requirement_1404CC2B0& Get(unsigned int nEntity) { return aPayload[aSparse[Page(nEntity)][Offset(nEntity)]]; }
    Requirement_1404CC2B0& Assign(void* pRegistry, unsigned int nEntity)
    {
        sub_00000001404CF870(reinterpret_cast<Table_1408943E0*>(this), nEntity);
        for (auto&& tDelegate : aOnConstruct)
            tDelegate.pFn(tDelegate.pInstance, pRegistry, nEntity);
        return Get(nEntity);
    }
    Requirement_1404CC2B0& Replace(void* pRegistry, unsigned int nEntity)
    {
        Get(nEntity) = Requirement_1404CC2B0{};
        for (auto&& tDelegate : aOnReplace)
            tDelegate.pFn(tDelegate.pInstance, pRegistry, nEntity);
        return Get(nEntity);
    }
};
struct Watched_1404CC2B0
{
    char p00[4];
    unsigned char nKind;                    // 0x04
    int nId;                                // 0x08
};
struct Wanted_1404CC2B0
{
    int nId;                                // 0x00
    void* pFlags;                           // 0x08
    unsigned char nKind;                    // 0x10
    int nCount;                             // 0x14
    unsigned int nLevel;                    // 0x18
};
struct Event_1404CC2B0
{
    void** ppFlags;                         // 0x00
    Watched_1404CC2B0* pWatched;            // 0x08
    unsigned int nEntity;                   // 0x10
};
struct Handler_1404CC2B0
{
    Wanted_1404CC2B0* pWanted;              // 0x00
    Registry_1404CC5D0** ppRegistry;        // 0x08
    void operator()(const Event_1404CC2B0& tEvent) const;
};

// 0x00000001404CC2B0
void Handler_1404CC2B0::operator()(const Event_1404CC2B0& tEvent) const
{
    const unsigned int nEntity = tEvent.nEntity;
    if (*tEvent.ppFlags != pWanted->pFlags)
        return;
    Watched_1404CC2B0* pWatched = tEvent.pWatched;
    if (pWatched->nId != pWanted->nId)
        return;
    Registry_1404CC5D0* pRegistry = *ppRegistry;
    Storage_1404CC2B0& tPool = reinterpret_cast<Storage_1404CC2B0&>(pRegistry->Assure());
    Requirement_1404CC2B0& tRequirement = tPool.Has(nEntity) ? tPool.Replace(pRegistry, nEntity) : tPool.Assign(pRegistry, nEntity);
    tRequirement.nLevel = pWanted->nLevel;
    tRequirement.bSet = pWanted->nKind == pWatched->nKind;
}
