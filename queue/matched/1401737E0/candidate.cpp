// iblis: std:c++17
#include <array>
#include <new>
#include <tuple>
#include <vector>

// The game's entity registry follows EnTT: a set of entities with a paged index, and beside it the components.
struct Set_1401737E0
{
    virtual ~Set_1401737E0();
    std::vector<unsigned int*> aPages;         // 0x08
    std::vector<unsigned int> aEntities;       // 0x20

    struct Iterator
    {
        const std::vector<unsigned int>* pEntities;
        long long nIndex;

        Iterator& operator++() { --nIndex; return *this; }
        const unsigned int& operator*() const { return (*pEntities)[(unsigned long long)(nIndex - 1)]; }
        bool operator!=(const Iterator& tOther) const { return nIndex != tOther.nIndex; }
    };
    Iterator begin() const { return Iterator{&aEntities, (long long)aEntities.size()}; }
    Iterator end() const { return Iterator{&aEntities, 0}; }

    static unsigned long long Page(unsigned int nEntity) { return (nEntity & 0xFFFFF) / 256; }
    static unsigned long long Offset(unsigned int nEntity) { return nEntity & 255; }
    static bool IsNull(unsigned int nEntity) { return (nEntity & 0xFFFFF) == 0xFFFFF; }
    bool Contains(unsigned int nEntity) const
    {
        const unsigned long long nPage = Page(nEntity);
        return nPage < aPages.size() && aPages[nPage] && !IsNull(aPages[nPage][Offset(nEntity)]);
    }
    unsigned long long Index(unsigned int nEntity) const { return aPages[Page(nEntity)][Offset(nEntity)]; }
};
template <class T> struct Pool_1401737E0 : Set_1401737E0
{
    std::vector<T> aComponents;                // 0x38

    struct Iterator
    {
        std::vector<T>* pComponents;
        long long nIndex;

        Iterator& operator++() { --nIndex; return *this; }
        T& operator*() const { return (*pComponents)[(unsigned long long)(nIndex - 1)]; }
    };
    Iterator Components() { return Iterator{&aComponents, (long long)aEntities.size()}; }
    T& Get(unsigned int nEntity) { return aComponents[Index(nEntity)]; }
};
struct ComponentA_1401737E0 { char a00[0xD0]; };
struct ComponentB_1401737E0 { char a00[0x110]; };

struct Value_1401737E0
{
    long long n;

    Value_1401737E0(const Value_1401737E0& tOther) : n(tOther.n) {}
};
struct Optional_1401737E0
{
    alignas(8) char aValue[8];                 // 0x00, a Value_1401737E0 when bSet
    bool bSet;                                 // 0x08

    Value_1401737E0& Value() { return *(Value_1401737E0*)aValue; }
    Optional_1401737E0(Optional_1401737E0&& tOther) : bSet(tOther.bSet)
    {
        if (bSet)
            new (aValue) Value_1401737E0(std::move(tOther.Value()));
    }
    ~Optional_1401737E0() { bSet = false; }
};
struct Func_1401737E0
{
    Optional_1401737E0 tValue;                 // 0x00
    void* p10;                                 // 0x10

    Func_1401737E0(Func_1401737E0&& tOther) : tValue(std::move(tOther.tValue)), p10(tOther.p10) {}
    void operator()(unsigned int nEntity, ComponentA_1401737E0& tA, ComponentB_1401737E0& tB);   // 0x0000000140175E00
};

struct View_1401737E0
{
    using PoolA = Pool_1401737E0<ComponentA_1401737E0>;
    using PoolB = Pool_1401737E0<ComponentB_1401737E0>;

    std::tuple<PoolA*, PoolB*> tPools;               // 0x00, the last one first
    std::array<const Set_1401737E0*, 0> aExclude;    // 0x10
    const Set_1401737E0* pSmallest;                  // 0x18

    template <int K> bool Contains(unsigned int nEntity) const
    {
        return (K == 0 || std::get<0>(tPools)->Contains(nEntity)) && (K == 1 || std::get<1>(tPools)->Contains(nEntity));
    }
    // One component as a tuple: from the walk itself, or looked up by the entity.
    template <int K, int KComponent, class It> auto GetAsTuple(It it, unsigned int nEntity) const
    {
        if constexpr (K == KComponent)
            return std::forward_as_tuple(*it);
        else
            return std::forward_as_tuple(std::get<KComponent>(tPools)->Get(nEntity));
    }
    // Walks pool K, the smallest one, from its end.
    template <int K> void Traverse(Func_1401737E0 tFunc) const
    {
        if (!pSmallest)
            return;
        auto& tPool = *std::get<K>(tPools);
        auto it = tPool.Components();
        for (const auto nEntity : static_cast<const Set_1401737E0&>(tPool))
        {
            if (Contains<K>(nEntity))
                std::apply(tFunc, std::tuple_cat(std::make_tuple(nEntity), GetAsTuple<K, 0>(it, nEntity), GetAsTuple<K, 1>(it, nEntity)));
            ++it;
        }
    }
    void Each(Func_1401737E0 tFunc) const;
};

// Calls tFunc for every entity that has both components.
// 0x00000001401737E0
void View_1401737E0::Each(Func_1401737E0 tFunc) const
{
    if (std::get<0>(tPools) == pSmallest)
        Traverse<0>(std::move(tFunc));
    if (std::get<1>(tPools) == pSmallest)
        Traverse<1>(std::move(tFunc));
}
