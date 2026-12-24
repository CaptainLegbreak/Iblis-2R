// iblis: std:c++17
// EnTT 3.6 (MIT): gives an entity its record.
#define _HAS_EXCEPTIONS 0
#include <vector>
#include <memory>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// The game's allocator object: Allocate is its second function, Free its fifth.
struct IAllocator_1404CEF10
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1404CEF10* sub_000000014066C7B0();   // 0x000000014066C7B0
template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

struct Owner_1407C5790;
struct Head_1407C5790
{
    void* p08 = nullptr;               // 0x00
    int n10 = 0;                       // 0x08
    unsigned char n14 = 0;             // 0x0C
    unsigned char n15 = 1;             // 0x0D
    short n16 = -1;                    // 0x0E
};
struct Flags_1407C5790
{
    int n1C = 0x13;                    // 0x00
    int n20 = 3;                       // 0x04
    unsigned short nCleared : 7;       // 0x08
    unsigned short nLeft : 9;          //       not written here

    Flags_1407C5790() { nCleared = 0; }
};
// A record made from the object it belongs to; what the fields mean isn't known.
struct Component_1407B77D0
{
    Owner_1407C5790* pOwner;           // 0x00
    Head_1407C5790 tHead;              // 0x08
    bool b18 = false;                  // 0x18
    Flags_1407C5790 tFlags;            // 0x1C
    void* p28 = nullptr;               // 0x28
    void* p30;               // 0x30
    void* p38;               // 0x38
    void* p40;               // 0x40
    void* p48;               // 0x48
    void* p50;               // 0x50
    void* p58;               // 0x58
    void* p60;               // 0x60
    void* p68;               // 0x68
    void* p70;               // 0x70
    void* p78 = nullptr;               // 0x78
    int n80 = 0;                       // 0x80

    Component_1407B77D0(Owner_1407C5790* pSource) { pOwner = pSource; }
    // non-original: the fields the constructor clears last, set apart so that they follow the count as in the original.
    void ClearSlots() { p30 = nullptr; p38 = nullptr; p40 = nullptr; p48 = nullptr; p50 = nullptr; p58 = nullptr; p60 = nullptr; p68 = nullptr; p70 = nullptr; }
};


// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1407B77D0>
{
public:
    typedef Component_1407B77D0 value_type;
    allocator() {}
    Component_1407B77D0* allocate(size_t n) { return static_cast<Component_1407B77D0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_1407B77D0), alignof(Component_1407B77D0))); }
    void deallocate(Component_1407B77D0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Component_1407B77D0* std::vector<Component_1407B77D0>::_Umove(Component_1407B77D0* pFirst, Component_1407B77D0* pLast, Component_1407B77D0* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_1407B77D0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it
template<> template<> __declspec(noalias) Component_1407B77D0* std::vector<Component_1407B77D0>::_Emplace_reallocate<Owner_1407C5790* const&>(Component_1407B77D0* const pWhere, Owner_1407C5790* const& pSource);   // 0x00000001407C5790
// iblis: differs the standard library's own name for it
// The standard library's emplace_back with its helpers written out, since the original has it all in one place.
// non-original: the order of the count and the constructor's last fields.
template<> template<> __forceinline decltype(auto) std::vector<Component_1407B77D0>::emplace_back<Owner_1407C5790* const&>(Owner_1407C5790* const& pSource)
{
    auto& tData = _Mypair._Myval2;
    if (tData._Mylast != tData._Myend)
    {
        Component_1407B77D0* pNew = ::new ((void*)_Mypair._Myval2._Mylast) Component_1407B77D0(pSource);
        ++_Mypair._Myval2._Mylast;
        pNew->ClearSlots();
        return (*(_Mypair._Myval2._Mylast - 1));
    }
    Component_1407B77D0& tNew = *_Emplace_reallocate(_Mypair._Myval2._Mylast, pSource);
    return (tNew);
}

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1407B77D0 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1407B77D0> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    __forceinline Component_1407B77D0& Emplace(entt::registry& tRegistry, const entt::entity nEntity, Owner_1407C5790* const& pSource)
    {
        tInstances.emplace_back(pSource);
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
        return tInstances[index(nEntity)];
    }
};

struct Registry_1404CC7E0
{
    Storage_1407B77D0& Assure();   // 0x00000001404CC7E0
};

// 0x00000001407B77D0
Component_1407B77D0& sub_00000001407B77D0(entt::registry& tRegistry, const entt::entity nEntity, Owner_1407C5790* const& pSource)
{
    return reinterpret_cast<Registry_1404CC7E0&>(tRegistry).Assure().Emplace(tRegistry, nEntity, pSource);
}
