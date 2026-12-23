// EnTT 3.6 (MIT): gives an entity a component made from two values and an empty box, or sets them when it has one.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct alignas(16) Vector4_14055C7A0
{
    float x;
    float y;
    float z;
    float w;
};
struct Pair_14055C7A0
{
    Vector4_14055C7A0 a;
    Vector4_14055C7A0 b;
};
// A box that holds nothing yet.
struct Box_14055C7A0
{
    Vector4_14055C7A0 tMin = { 3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f, 1.0f };
    Vector4_14055C7A0 tMax = { -3.402823466e+38f, -3.402823466e+38f, -3.402823466e+38f, 1.0f };
};
struct Element_1405BB780
{
    Pair_14055C7A0 tFirst;                        // 0x00
    Pair_14055C7A0 tSecond;                       // 0x20
    Box_14055C7A0 tBox;                           // 0x40
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1405BB780>
{
public:
    typedef Element_1405BB780 value_type;
    allocator() {}
    Element_1405BB780* allocate(size_t n) { return static_cast<Element_1405BB780*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Element_1405BB780), alignof(Element_1405BB780))); }
    void deallocate(Element_1405BB780* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> Element_1405BB780* std::vector<Element_1405BB780>::_Emplace_reallocate<Element_1405BB780>(Element_1405BB780* const pWhere, Element_1405BB780&& tValue);   // 0x00000001405B6BE0
// iblis: differs the linker folded the version for a value into the one for a const reference

template<> template<> entt::storage_traits<entt::entity, Element_1405BB780>::storage_type* entt::basic_registry<entt::entity>::assure<Element_1405BB780>();   // 0x000000014058DDA0
// iblis: differs EnTT's own name for it
template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it

template decltype(auto)
// 0x000000014055C7A0
entt::basic_registry<entt::entity>::emplace_or_replace<Element_1405BB780, const Pair_14055C7A0&, const Pair_14055C7A0&>(const entt::entity nEntity, const Pair_14055C7A0& tFirst, const Pair_14055C7A0& tSecond);
