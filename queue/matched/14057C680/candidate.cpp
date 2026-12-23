// EnTT 3.6 (MIT): makes an entity, taking a freed number before a new one.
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
// iblis: differs the standard library's own name for it
template<> void std::vector<entt::entity>::_Change_array(entt::entity* const pNew, const size_t nSize, const size_t nCapacity);   // 0x000000014053E030
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<entt::entity>::_Xlength();   // 0x00000001401B4B70

// 0x000000014057C680
template entt::entity entt::basic_registry<entt::entity>::create();
