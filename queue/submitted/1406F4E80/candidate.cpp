// iblis: std:c++17
// EnTT 3.6: basic_view<entity, exclude_t<>, A, B>::each for two tag components, called with a function object that
// removes a third component from each entity the view yields (registry.remove<T>(entity)): the view walks its
// smallest pool backwards, keeps the entities the other pool also holds, and for each one the component's pool
// tells its destroy delegates, then takes the entity out by moving the last one into its place.
#include <vector>

struct Delegate_1406F4E80
{
    void (*pFn)(const void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    const void* pInstance;                  // 0x08
};

class SparseSet_1406F4E80
{
public:
    virtual void Slot0();
    virtual void SwapAndPop(unsigned long long nPosition);

    std::vector<unsigned int*> aSparse;     // 0x08
    std::vector<unsigned int> aPacked;      // 0x20

    static unsigned long long Page(unsigned int nEntity) { return (nEntity & 0xFFFFF) >> 8; }
    static unsigned long long Offset(unsigned int nEntity) { return nEntity & 0xFF; }

    bool Contains(unsigned int nEntity) const
    {
        const unsigned long long nPage = Page(nEntity);
        return nPage < aSparse.size() && aSparse[nPage] && (aSparse[nPage][Offset(nEntity)] & 0xFFFFF) != 0xFFFFF;
    }
};

class Pool_1406F4E80 : public SparseSet_1406F4E80
{
public:
    std::vector<char> aDense;                       // 0x38
    std::vector<Delegate_1406F4E80> aOnConstruct;   // 0x50
    std::vector<Delegate_1406F4E80> aOnDestroy;     // 0x68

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

struct Registry_1406F6F60
{
    Pool_1406F4E80* Assure();   // 0x00000001406F6F60
};

struct Remove_1406F4E80
{
    Registry_1406F6F60* pRegistry;
    void operator()(unsigned int nEntity) const { pRegistry->Assure()->Remove(pRegistry, nEntity); }
};

struct View_1406F4E80
{
    SparseSet_1406F4E80* pSecond;           // 0x00 (std::tuple keeps its last element first)
    SparseSet_1406F4E80* pFirst;            // 0x08
    char tFilter;                           // 0x10
    const SparseSet_1406F4E80* pView;       // 0x18

    template<int nIndex> SparseSet_1406F4E80* Get() const { return nIndex == 0 ? pFirst : pSecond; }

    template<int nComp, typename Func>
    __forceinline void Traverse(Func func) const
    {
        if (pView)
        {
            const std::vector<unsigned int>* pPacked = &Get<nComp>()->aPacked;
            for (long long nIndex = (long long)pPacked->size(); nIndex; --nIndex)
            {
                const unsigned int nEntity = (*pPacked)[nIndex - 1];
                if (Get<1 - nComp>()->Contains(nEntity))
                    func(nEntity);
            }
        }
    }

    template<typename Func>
    void Each(Func func) const;
};

// 0x00000001406F4E80
template<> void View_1406F4E80::Each<Remove_1406F4E80>(Remove_1406F4E80 func) const
{
    if (pFirst == pView) Traverse<0>(func);
    if (pSecond == pView) Traverse<1>(func);
}
