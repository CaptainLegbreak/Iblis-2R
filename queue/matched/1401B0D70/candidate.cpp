// iblis: std:c++17
#include <array>
#include <intrin.h>
#include <new>
#include <tuple>
#include <vector>

// The game's entity registry follows EnTT: a set of entities with a paged index, and beside it the components.
struct Set_1401B0D70
{
    virtual ~Set_1401B0D70();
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
template <class T> struct Pool_1401B0D70 : Set_1401B0D70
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
struct ComponentA_1401B0D70
{
    char a00[0x70];
    __m128 vPosition;                          // 0x70
    char a80[0x50];
};
struct ComponentB_1401B0D70 { char a00[0x80]; };

struct Point_1401B0D70
{
    int nX;                                    // 0x00
    int nY;                                    // 0x04
};
struct Optional_1401B0D70
{
    alignas(8) char aValue[8];                 // 0x00, a Point_1401B0D70 when bSet
    bool bSet;                                 // 0x08

    Point_1401B0D70& Value() { return *(Point_1401B0D70*)aValue; }
};
// Keeps the place of the last entity it is called for, in the client's own coordinates.
struct Func_1401B0D70
{
    Optional_1401B0D70& tOut;

    void operator()(std::tuple<ComponentA_1401B0D70&> tComponents) const
    {
        new (tOut.aValue) Point_1401B0D70{};
        tOut.bSet = true;
        const __m128 v = std::get<0>(tComponents).vPosition;
        const int nX = (int)(v.m128_f32[0] * 0.5f);
        const int nY = (int)(v.m128_f32[2] * 0.5f);
        Point_1401B0D70 t;
        t.nX = (nX - nY) << 4;
        t.nY = (nX + nY) << 3;
        tOut.Value().nY = t.nY;
        tOut.Value().nX = t.nX;
    }
};

struct View_1401B0D70
{
    using PoolA = Pool_1401B0D70<ComponentA_1401B0D70>;
    using PoolB = Pool_1401B0D70<ComponentB_1401B0D70>;

    std::tuple<PoolA*, PoolB*> tPools;               // 0x00, the last one first
    std::array<const Set_1401B0D70*, 0> aExclude;    // 0x10
    const Set_1401B0D70* pSmallest;                  // 0x18

    template <int K> bool Contains(unsigned int nEntity) const
    {
        return (K == 0 || std::get<0>(tPools)->Contains(nEntity)) && (K == 1 || std::get<1>(tPools)->Contains(nEntity));
    }
    // Walks pool K, the smallest one, from its end.
    template <int K> void Traverse(Func_1401B0D70 tFunc) const
    {
        if (!pSmallest)
            return;
        auto& tPool = *std::get<K>(tPools);
        auto it = tPool.Components();
        for (const auto nEntity : static_cast<const Set_1401B0D70&>(tPool))
        {
            if (Contains<K>(nEntity))
            {
                if constexpr (K == 0)
                    tFunc(std::tie(*it));
                else
                    tFunc(std::tie(std::get<0>(tPools)->Get(nEntity)));
            }
            ++it;
        }
    }
    void Each(Func_1401B0D70 tFunc) const;
};

// Calls tFunc for every entity that has both components, with the first of them.
// 0x00000001401B0D70
void View_1401B0D70::Each(Func_1401B0D70 tFunc) const
{
    if (std::get<0>(tPools) == pSmallest)
        Traverse<0>(std::move(tFunc));
    if (std::get<1>(tPools) == pSmallest)
        Traverse<1>(std::move(tFunc));
}
