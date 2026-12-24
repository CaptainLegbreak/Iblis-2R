// iblis: std:c++17
#include <array>
#include <intrin.h>
#include <new>
#include <tuple>
#include <vector>

// The game's entity registry follows EnTT: a set of entities with a paged index, and beside it the components.
struct Set_140556700
{
    virtual ~Set_140556700();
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
template <class T> struct Pool_140556700 : Set_140556700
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
inline float LengthSquared(__m128 v)
{
    __m128 vDot = _mm_mul_ps(v, v);
    __m128 vTemp = _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(2, 1, 2, 1));
    vDot = _mm_add_ss(vDot, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_cvtss_f32(_mm_add_ss(vDot, vTemp));
}
struct ComponentA_140556700
{
    char a00[0x70];
    __m128 vPosition;                          // 0x70
    char a80[0x50];
};
struct ComponentB_140556700
{
    int nId;                                   // 0x00
    float fRadius;                             // 0x04
    unsigned int nOwner;                       // 0x08, an entity
};

// Finds the nearest free one of a kind that is in reach.
struct Func_140556700
{
    const int& nId;                            // 0x00
    const ComponentA_140556700& tOther;        // 0x08
    float& fNearest;                           // 0x10
    unsigned int& nFound;                      // 0x18

    void operator()(unsigned int nEntity, ComponentA_140556700& tA, ComponentB_140556700& tB) const
    {
        if (!Set_140556700::IsNull(tB.nOwner) || tB.nId != nId)
            return;
        const __m128 vDelta = _mm_sub_ps(tA.vPosition, tOther.vPosition);
        const float fDistance = LengthSquared(vDelta);
        if (tB.fRadius * tB.fRadius > fDistance && fNearest > fDistance)
        {
            nFound = nEntity;
            fNearest = fDistance;
        }
    }
};

struct View_140556700
{
    using PoolA = Pool_140556700<ComponentA_140556700>;
    using PoolB = Pool_140556700<ComponentB_140556700>;

    std::tuple<PoolA*, PoolB*> tPools;               // 0x00, the last one first
    std::array<const Set_140556700*, 0> aExclude;    // 0x10
    const Set_140556700* pSmallest;                  // 0x18

    template <int K> bool Contains(unsigned int nEntity) const
    {
        return (K == 0 || std::get<0>(tPools)->Contains(nEntity)) && (K == 1 || std::get<1>(tPools)->Contains(nEntity));
    }
    template <int K, int KComponent, class It> auto GetAsTuple(It it, unsigned int nEntity) const
    {
        if constexpr (K == KComponent)
            return std::forward_as_tuple(*it);
        else
            return std::forward_as_tuple(std::get<KComponent>(tPools)->Get(nEntity));
    }
    void Traverse(Func_140556700 tFunc) const;
};

// Calls tFunc for every entity that has both components, in the order of the second pool from its end.
// 0x0000000140556700
void View_140556700::Traverse(Func_140556700 tFunc) const
{
    if (!pSmallest)
        return;
    auto& tPool = *std::get<1>(tPools);
    auto it = tPool.Components();
    for (const auto nEntity : static_cast<const Set_140556700&>(tPool))
    {
        if (Contains<1>(nEntity))
        {
            std::apply(tFunc, std::tuple_cat(std::make_tuple(nEntity), GetAsTuple<1, 0>(it, nEntity), GetAsTuple<1, 1>(it, nEntity)));
        }
        ++it;
    }
}
