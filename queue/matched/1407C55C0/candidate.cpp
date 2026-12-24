// iblis: std:c++17
// EnTT: basic_registry::remove_if_exists for another component: tells the destroy delegates, then takes the entity
// out of the sparse set by moving the last one into its place.
#include <vector>

struct Delegate_1407C55C0
{
    void (*pFn)(const void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    const void* pInstance;                  // 0x08
};

class Pool_1407C55C0
{
public:
    virtual void Slot0();
    virtual void SwapAndPop(unsigned int nPosition);

    std::vector<unsigned int*> aSparse;     // 0x08
    std::vector<unsigned int> aPacked;      // 0x20
    std::vector<char> aDense;                       // 0x38
    std::vector<Delegate_1407C55C0> aOnConstruct;   // 0x50
    std::vector<Delegate_1407C55C0> aOnDestroy;     // 0x68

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

struct Registry_1407C1D70
{
    Pool_1407C55C0& Assure();   // 0x00000001407C1D70
};

// 0x00000001407C55C0
unsigned long long sub_00000001407C55C0(Registry_1407C1D70* pRegistry, unsigned int nEntity)
{
    return pRegistry->Assure().RemoveIf(pRegistry, nEntity);
}
