// EnTT 3.6 (MIT): sigh_storage_mixin<T>::emplace: adds a component for an entity and tells the construction listeners.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// The game's allocator object: Allocate is its second function, Free its fifth.
struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A text with room for nRoom characters inside it.
template <int nRoom> struct Text_140824710
{
    char* pData;                  // 0x00
    unsigned long long nSize = 0;           // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[nRoom];                    // 0x18

    Text_140824710() { pData = aBuffer; aBuffer[0] = 0; nCapacity = nRoom - 1; bLocal = 1;  }
    ~Text_140824710()
    {
        if (!bLocal)
        {
            char* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Object_140845C60
{
    Object_140845C60(const Object_140845C60& other);   // 0x0000000140845C60
};
struct Tail_140824710 { int n0, n4, n8, nC; };
struct Component_140824710
{
    Text_140824710<0x9B> tFirst;            // 0x000
    Text_140824710<0x9B> tSecond;           // 0x0B8
    Text_140824710<0x9B> tThird;            // 0x170
    Text_140824710<0x80> tInner;            // 0x228
    Tail_140824710 tTail;              // 0x2C0
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140824710>
{
public:
    typedef Component_140824710 value_type;
    allocator() {}
    Component_140824710* allocate(size_t n) { return static_cast<Component_140824710*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_140824710), alignof(Component_140824710))); }
    void deallocate(Component_140824710* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Component_140824710>>::construct<Component_140824710, Component_140824710>(std::allocator<Component_140824710>&, Component_140824710* const pWhere, Component_140824710&& tValue)
{
    new ((void*)pWhere) Object_140845C60(reinterpret_cast<const Object_140845C60&>(tValue));
}
template<> template<> Component_140824710* std::vector<Component_140824710>::_Emplace_reallocate<Component_140824710>(Component_140824710* const pWhere, Component_140824710&& tValue);   // 0x0000000140852DD0
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

template decltype(auto)
// 0x0000000140824710
entt::sigh_storage_mixin<entt::storage_adapter_mixin<entt::basic_storage<entt::entity, Component_140824710>>>::emplace<>(entt::registry& tOwner, const entt::entity nEntity);
