// EnTT 3.6 (MIT): adds an entity to a sparse set.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#include <memory>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// The game's allocator object: Allocate is its second function, Free its fifth.
struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

// A page of entities is freed through the game's allocator.
template <>
struct std::default_delete<entt::entity[]>
{
    void operator()(entt::entity* p) const { sub_00000001406DC3E0()->Free(p); }
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<entt::entity>
{
public:
    typedef entt::entity value_type;
    allocator() {}
    entt::entity* allocate(size_t n) { return static_cast<entt::entity*>(sub_00000001406DC3E0()->Allocate(n * sizeof(entt::entity), alignof(entt::entity))); }
    void deallocate(entt::entity* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<std::unique_ptr<entt::entity[]>>
{
public:
    typedef std::unique_ptr<entt::entity[]> value_type;
    allocator() {}
    std::unique_ptr<entt::entity[]>* allocate(size_t n) { return static_cast<std::unique_ptr<entt::entity[]>*>(sub_00000001406DC3E0()->Allocate(n * sizeof(std::unique_ptr<entt::entity[]>), alignof(std::unique_ptr<entt::entity[]>))); }
    void deallocate(std::unique_ptr<entt::entity[]>* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<std::unique_ptr<entt::entity[]>>::_Xlength();   // 0x00000001401B4B70

// iblis: differs the standard library's own name for it
template<> void std::vector<std::unique_ptr<entt::entity[]>>::resize(const size_t nSize);   // 0x000000014053CC70
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<entt::entity>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it
template<> void std::vector<entt::entity>::_Change_array(entt::entity* const pNew, const size_t nSize, const size_t nCapacity);   // 0x000000014053E030

// EnTT's own function, with the page taken from the game's allocator.
template<>
inline std::unique_ptr<entt::entity[]>& entt::basic_sparse_set<entt::entity>::assure(const size_t nPage)
{
    if (!(nPage < sparse.size()))
        sparse.resize(nPage + 1);

    if (!sparse[nPage])
    {
        sparse[nPage].reset(static_cast<entt::entity*>(sub_00000001406DC3E0()->Allocate(entt_per_page * sizeof(entt::entity), alignof(entt::entity))));
        for (auto *first = sparse[nPage].get(), *last = first + entt_per_page; first != last; ++first)
            *first = null;
    }

    return sparse[nPage];
}

// 0x00000001405394F0
template void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);
