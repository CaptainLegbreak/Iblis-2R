// iblis: std:c++17
// When the level is high enough: sets or clears the flag's low bit (notifying the change), then removes the entity
// from the component's pool, telling its destroy delegates first.
#include <vector>
struct Filter_1408A8A20;
void sub_00000001408A8A20(Filter_1408A8A20* pFilter);   // 0x00000001408A8A20

class Pool_1404CC5D0;
struct Registry_1404CC5D0
{
    Pool_1404CC5D0& Assure();   // 0x00000001404CC5D0
};

struct Delegate_1404CC9F0
{
    void (*pFn)(const void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    const void* pInstance;                  // 0x08
};

class Storage_1404CC9F0
{
public:
    virtual void Slot0();
    virtual void SwapAndPop(unsigned int nPosition);
    std::vector<unsigned int*> aSparse;     // 0x08
    std::vector<unsigned int> aPacked;      // 0x20
    std::vector<char> aPayload;             // 0x38
    std::vector<Delegate_1404CC9F0> aOnConstruct;   // 0x50
    std::vector<Delegate_1404CC9F0> aOnDestroy;     // 0x68
    static unsigned long long Page(unsigned int nEntity) { return (nEntity & 0xFFFFF) >> 8; }
    static unsigned long long Offset(unsigned int nEntity) { return nEntity & 0xFF; }
    void Erase(unsigned int nEntity)
    {
        unsigned int& nSlot = aSparse[Page(nEntity)][Offset(nEntity)];
        const unsigned int nPosition = nSlot;
        const unsigned int nLast = aPacked.back();
        unsigned int& nOther = aSparse[Page(nLast)][Offset(nLast)];
        nOther = (unsigned int)nPosition;
        aPacked[nPosition] = nLast;
        nSlot = 0xFFFFF;
        aPacked.pop_back();
        SwapAndPop(nPosition);
    }
    void Remove(void* pRegistry, unsigned int nEntity)
    {
        for (auto&& tDelegate : aOnDestroy)
            tDelegate.pFn(tDelegate.pInstance, pRegistry, nEntity);
        Erase(nEntity);
    }
};

inline void SetFlag_1404CC9F0(unsigned int* pFlags, unsigned int nValue)
{
    if (*pFlags != nValue)
    {
        *pFlags = nValue;
        sub_00000001408A8A20((Filter_1408A8A20*)pFlags);
    }
}

struct Requirement_1404CC9F0
{
    unsigned int nLevel;                    // 0x00
    bool bSet;                              // 0x04
};

struct Event_1404CC9F0
{
    unsigned int** ppFlags;                 // 0x00
    Requirement_1404CC9F0* pRequirement;    // 0x08
    unsigned int nEntity;                   // 0x10
};

struct Handler_1404CC9F0
{
    unsigned int* pLevel;                   // 0x00
    Registry_1404CC5D0** ppRegistry;        // 0x08
    void operator()(const Event_1404CC9F0& tEvent) const;
};

// 0x00000001404CC9F0
void Handler_1404CC9F0::operator()(const Event_1404CC9F0& tEvent) const
{
    const unsigned int nEntity = tEvent.nEntity;
    if (*pLevel < tEvent.pRequirement->nLevel)
        return;
    const bool bSet = tEvent.pRequirement->bSet;
    unsigned int* pFlags = *tEvent.ppFlags;
    if (bSet)
        SetFlag_1404CC9F0(pFlags, *pFlags | 1);
    else
        SetFlag_1404CC9F0(pFlags, *pFlags & ~1u);
    Registry_1404CC5D0* pRegistry = *ppRegistry;
    reinterpret_cast<Storage_1404CC9F0&>(pRegistry->Assure()).Remove(pRegistry, nEntity);
}
