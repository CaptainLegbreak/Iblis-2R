// iblis: std:c++17
// EnTT view iterator's valid(): the entity at the cursor is in every unchecked storage and not in the
// excluded one.
#include <algorithm>
#include <array>
#include <tuple>
#include <vector>

struct Sparse_140534A50
{
    void* pVtbl;                                // 0x00
    std::vector<unsigned int*> sparse;          // 0x08

    static unsigned long long page(unsigned int nEntity) { return (unsigned long long)((nEntity & 0xFFFFF) / 256); }
    static unsigned long long offset(unsigned int nEntity) { return (unsigned long long)(nEntity & 0xFF); }

    bool contains(unsigned int nEntity) const
    {
        const auto curr = page(nEntity);
        return (curr < sparse.size() && sparse[curr] && (sparse[curr][offset(nEntity)] & 0xFFFFF) != 0xFFFFF);
    }
};

struct Packed_140534A50
{
    unsigned int* pEntities;        // 0x00
};

struct ViewIter_14088B3A0
{
    char pad00[0x20];
    const Packed_140534A50* pView;                                  // 0x20
    unsigned long long nIndex;                                      // 0x28
    std::array<const Sparse_140534A50*, 1> aUnchecked;              // 0x30
    std::tuple<const Sparse_140534A50*> tFilter;   // 0x38

    bool valid() const;
};

// 0x000000014088B3A0
bool ViewIter_14088B3A0::valid() const
{
    const unsigned int nEntity = pView->pEntities[nIndex - 1];
    return std::all_of(aUnchecked.cbegin(), aUnchecked.cend(), [nEntity](const Sparse_140534A50* pCurr) { return pCurr->contains(nEntity); })
        && !(std::get<0>(tFilter)->contains(nEntity));
}
