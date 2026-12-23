// iblis: std:c++17
// EnTT 3.6 (MIT): gives an entity its record.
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
template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

struct Owner_140836950;
struct Head_140836950
{
    void* p08 = nullptr;               // 0x00
    int n10 = 0;                       // 0x08
    unsigned char n14 = 0;             // 0x0C
    unsigned char n15 = 1;             // 0x0D
    short n16 = -1;                    // 0x0E
};
struct Flags_140836950
{
    int n1C = 0x13;                    // 0x00
    int n20 = 3;                       // 0x04
    unsigned short nCleared : 7;       // 0x08
    unsigned short nLeft : 9;          //       not written here

    Flags_140836950() { nCleared = 0; }
};
// A record made from the object it belongs to; what the fields mean isn't known.
struct Component_140828910
{
    Owner_140836950* pOwner;           // 0x00
    Head_140836950 tHead;              // 0x08
    bool b18 = false;                  // 0x18
    Flags_140836950 tFlags;            // 0x1C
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

    Component_140828910(Owner_140836950* pSource) { pOwner = pSource; }
    // non-original: the fields the constructor clears last, set apart so that they follow the count as in the original.
    void ClearSlots() { p30 = nullptr; p38 = nullptr; p40 = nullptr; p48 = nullptr; p50 = nullptr; p58 = nullptr; p60 = nullptr; p68 = nullptr; p70 = nullptr; }
};


// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140828910>
{
public:
    typedef Component_140828910 value_type;
    allocator() {}
    Component_140828910* allocate(size_t n) { return static_cast<Component_140828910*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_140828910), alignof(Component_140828910))); }
    void deallocate(Component_140828910* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Component_140828910* std::vector<Component_140828910>::_Umove(Component_140828910* pFirst, Component_140828910* pLast, Component_140828910* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_140828910>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it
template<> template<> __declspec(noalias) Component_140828910* std::vector<Component_140828910>::_Emplace_reallocate<Owner_140836950* const&>(Component_140828910* const pWhere, Owner_140836950* const& pSource);   // 0x0000000140836950
// iblis: differs the standard library's own name for it
// The standard library's emplace_back with its helpers written out, since the original has it all in one place.
// non-original: the order of the count and the constructor's last fields.
template<> template<> __forceinline decltype(auto) std::vector<Component_140828910>::emplace_back<Owner_140836950* const&>(Owner_140836950* const& pSource)
{
    auto& tData = _Mypair._Myval2;
    if (tData._Mylast != tData._Myend)
    {
        Component_140828910* pNew = ::new ((void*)_Mypair._Myval2._Mylast) Component_140828910(pSource);
        ++_Mypair._Myval2._Mylast;
        pNew->ClearSlots();
        return (*(_Mypair._Myval2._Mylast - 1));
    }
    Component_140828910& tNew = *_Emplace_reallocate(_Mypair._Myval2._Mylast, pSource);
    return (tNew);
}

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_140828910 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_140828910> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    __forceinline Component_140828910& Emplace(entt::registry& tRegistry, const entt::entity nEntity, Owner_140836950* const& pSource)
    {
        tInstances.emplace_back(pSource);
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
        return tInstances[index(nEntity)];
    }
};

struct Registry_14053B080
{
    Storage_140828910& Assure();   // 0x000000014053B080
};

// 0x0000000140828910
Component_140828910& sub_0000000140828910(entt::registry& tRegistry, const entt::entity nEntity, Owner_140836950* const& pSource)
{
    return reinterpret_cast<Registry_14053B080&>(tRegistry).Assure().Emplace(tRegistry, nEntity, pSource);
}
