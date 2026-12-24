// iblis: std:c++17
// EnTT: basic_registry::remove_if_exists for a component without data: tells the destroy delegates, then takes the entity
// out of the sparse set by moving the last one into its place.
#include <vector>

struct Delegate_1405D87E0
{
    void (*pFn)(const void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    const void* pInstance;                  // 0x08
};

class Pool_140521DF0
{
public:
    virtual void Slot0();
    virtual void SwapAndPop(unsigned int nPosition);

    std::vector<unsigned int*> aSparse;     // 0x08
    std::vector<unsigned int> aPacked;      // 0x20
    std::vector<Delegate_1405D87E0> aOnConstruct;   // 0x38
    std::vector<Delegate_1405D87E0> aOnDestroy;     // 0x50

    static unsigned long long Page(unsigned int nEntity) { return (nEntity & 0xFFFFF) >> 8; }
    static unsigned long long Offset(unsigned int nEntity) { return nEntity & 0xFF; }

    bool Contains(unsigned int nEntity) const
    {
        const unsigned long long nPage = Page(nEntity);
        return nPage < aSparse.size() && aSparse[nPage] && (aSparse[nPage][Offset(nEntity)] & 0xFFFFF) != 0xFFFFF;
    }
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
    unsigned long long RemoveIf(void* pRegistry, unsigned int nEntity)
    {
        if (Contains(nEntity))
        {
            for (auto&& tDelegate : aOnDestroy)
                tDelegate.pFn(tDelegate.pInstance, pRegistry, nEntity);
            Erase(nEntity);
            return 1;
        }
        return 0;
    }
};

struct Registry_140521DF0
{
    Pool_140521DF0& Assure();   // 0x0000000140521DF0
};

// 0x00000001405D87E0
unsigned long long sub_00000001405D87E0(Registry_140521DF0* pRegistry, unsigned int nEntity)
{
    return pRegistry->Assure().RemoveIf(pRegistry, nEntity);
}
