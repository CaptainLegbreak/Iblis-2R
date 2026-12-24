// iblis: std:c++17
#include <array>
#include <intrin.h>
#include <tuple>
#include <vector>

// The game's entity registry follows EnTT: a set of entities with a paged index, and beside it the components.
struct Set_1408B1520
{
    virtual ~Set_1408B1520();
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
template <class T> struct Pool_1408B1520 : Set_1408B1520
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
struct ComponentA_1408B1520
{
    char a00[0x70];
    __m128 vPosition;                          // 0x70
    char a80[0x50];
};
struct ComponentB_1408B1520 { char a00[0x80]; };

// Keeps the position of the last entity it is called for.
struct Func_1408B1520
{
    __m128& vOut;

    void operator()(ComponentA_1408B1520& tA) const { vOut = tA.vPosition; }
};

struct View_1408B1520
{
    using PoolA = Pool_1408B1520<ComponentA_1408B1520>;
    using PoolB = Pool_1408B1520<ComponentB_1408B1520>;

    std::tuple<PoolA*, PoolB*> tPools;               // 0x00, the last one first
    std::array<const Set_1408B1520*, 0> aExclude;    // 0x10
    const Set_1408B1520* pSmallest;                  // 0x18

    template <int K> bool Contains(unsigned int nEntity) const
    {
        return (K == 0 || std::get<0>(tPools)->Contains(nEntity)) && (K == 1 || std::get<1>(tPools)->Contains(nEntity));
    }
    // Walks pool K, the smallest one, from its end.
    template <int K> void Traverse(Func_1408B1520 tFunc) const
    {
        if (!pSmallest)
            return;
        auto& tPool = *std::get<K>(tPools);
        auto it = tPool.Components();
        for (const auto nEntity : static_cast<const Set_1408B1520&>(tPool))
        {
            if (Contains<K>(nEntity))
            {
                if constexpr (K == 0)
                {
                    auto tComponents = std::tuple_cat(std::forward_as_tuple(*it), std::forward_as_tuple(std::get<1>(tPools)->Get(nEntity)));
                    tFunc(std::get<0>(tComponents));
                }
                else
                {
                    auto tComponents = std::tuple_cat(std::forward_as_tuple(std::get<0>(tPools)->Get(nEntity)), std::forward_as_tuple(*it));
                    tFunc(std::get<0>(tComponents));
                }
            }
            ++it;
        }
    }
    void Each(Func_1408B1520 tFunc) const;
};

// Calls tFunc for every entity that has both components.
// 0x00000001408B1520
void View_1408B1520::Each(Func_1408B1520 tFunc) const
{
    if (std::get<0>(tPools) == pSmallest)
        Traverse<0>(std::move(tFunc));
    if (std::get<1>(tPools) == pSmallest)
        Traverse<1>(std::move(tFunc));
}
