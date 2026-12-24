// EnTT 3.6 (MIT) basic_sparse_set<entity>::index (sparse_set.hpp line 374): asserts contains(entt) and returns
// the entity's position in the packed array. 20-bit entity ids, 256-entry sparse pages. Written as the
// placeholder function on the set; the member is out of line in the image.
#include "D2Assert.h"

namespace entt
{
enum class entity : unsigned int
{
};

struct entt_traits
{
    static constexpr unsigned int entity_mask = 0xFFFFF;
};

static constexpr unsigned long long page_size = 256;

class sparse_set
{
public:
    virtual ~sparse_set();

    unsigned long long page(const entity entt) const
    {
        return unsigned long long{ (static_cast<unsigned int>(entt) & entt_traits::entity_mask) / page_size };
    }

    unsigned long long offset(const entity entt) const
    {
        return unsigned long long{ static_cast<unsigned int>(entt) & (page_size - 1) };
    }

    // non-original: __forceinline; the image inlines contains() into index(), our compile keeps it out of line otherwise
    __forceinline bool contains(const entity entt) const
    {
        const auto curr = page(entt);
        // testing against null permits to avoid accessing the packed array
        return (curr < (unsigned long long)(pSparseEnd - pSparseBegin) && pSparseBegin[curr]
            && (static_cast<unsigned int>(pSparseBegin[curr][offset(entt)]) & entt_traits::entity_mask) != entt_traits::entity_mask);
    }

    unsigned long long index(const entity entt) const
    {
#line 374 "package_cache\\entt\\3.6.0.2\\src\\entt\\entity\\sparse_set.hpp"
        D2_ASSERT(contains(entt));
        return unsigned long long{ static_cast<unsigned int>(pSparseBegin[page(entt)][offset(entt)]) };
    }

private:
    entity** pSparseBegin;                             // +0x08 (std::vector<entity*> sparse)
    entity** pSparseEnd;                               // +0x10
    entity** pSparseCapacity;                          // +0x18
};
}

// 0x00000001401D5840
unsigned long long sub_00000001401D5840(const entt::sparse_set* pSet, entt::entity entt)
{
    return pSet->index(entt);
}
