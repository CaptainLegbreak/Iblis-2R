// EnTT 3.6 (MIT): gives an entity a component made from two values and an empty box, or sets them when it has one.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct IAllocator_1404CEF10
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1404CEF10* sub_000000014066C7B0();   // 0x000000014066C7B0

struct alignas(16) Vector4_1404EDE50
{
    float x;
    float y;
    float z;
    float w;
};
struct Pair_1404EDE50
{
    Vector4_1404EDE50 a;
    Vector4_1404EDE50 b;
};
// A box that holds nothing yet.
struct Box_1404EDE50
{
    Vector4_1404EDE50 tMin = { 3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f, 1.0f };
    Vector4_1404EDE50 tMax = { -3.402823466e+38f, -3.402823466e+38f, -3.402823466e+38f, 1.0f };
};
struct Element_14054CCB0
{
    Pair_1404EDE50 tFirst;                        // 0x00
    Pair_1404EDE50 tSecond;                       // 0x20
    Box_1404EDE50 tBox;                           // 0x40
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_14054CCB0>
{
public:
    typedef Element_14054CCB0 value_type;
    allocator() {}
    Element_14054CCB0* allocate(size_t n) { return static_cast<Element_14054CCB0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_14054CCB0), alignof(Element_14054CCB0))); }
    void deallocate(Element_14054CCB0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> Element_14054CCB0* std::vector<Element_14054CCB0>::_Emplace_reallocate<Element_14054CCB0>(Element_14054CCB0* const pWhere, Element_14054CCB0&& tValue);   // 0x0000000140548110
// iblis: differs the linker folded the version for a value into the one for a const reference

template<> template<> entt::storage_traits<entt::entity, Element_14054CCB0>::storage_type* entt::basic_registry<entt::entity>::assure<Element_14054CCB0>();   // 0x000000014051F3D0
// iblis: differs EnTT's own name for it
template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

template decltype(auto)
// 0x00000001404EDE50
entt::basic_registry<entt::entity>::emplace_or_replace<Element_14054CCB0, const Pair_1404EDE50&, const Pair_1404EDE50&>(const entt::entity nEntity, const Pair_1404EDE50& tFirst, const Pair_1404EDE50& tSecond);
