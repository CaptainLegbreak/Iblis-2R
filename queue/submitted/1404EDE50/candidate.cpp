// iblis: std:c++17
// EnTT 3.6 (MIT): gives an entity a component of two boxes and an empty one, or replaces the one it has.
#include <intrin.h>
#include <cstdint>
#include <cfloat>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct alignas(16) Vec4_1404EDE50
{
    float x, y, z, w;
};
struct Box_1404EDE50
{
    Vec4_1404EDE50 vMin;                    // 0x00
    Vec4_1404EDE50 vMax;                    // 0x10
};
// A box that nothing is in yet.
static constexpr Box_1404EDE50 kEmptyBox = { { FLT_MAX, FLT_MAX, FLT_MAX, 1.0f }, { -FLT_MAX, -FLT_MAX, -FLT_MAX, 1.0f } };
struct Pair_1404EDE50
{
    Vec4_1404EDE50 a, b;
};
struct Component_1407C81D0
{
    Pair_1404EDE50 tFirst;                  // 0x00
    Pair_1404EDE50 tSecond;                 // 0x20
    Box_1404EDE50 tThird = kEmptyBox;                   // 0x40
};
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

struct Vector_14054CCB0;
void sub_000000014054CCB0(Vector_14054CCB0*, struct Element_14054CCB0*, unsigned long long, unsigned long long);   // 0x000000014054CCB0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1407C81D0>
{
public:
    typedef Component_1407C81D0 value_type;
    allocator() {}
    Component_1407C81D0* allocate(size_t n) { return static_cast<Component_1407C81D0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_1407C81D0), alignof(Component_1407C81D0))); }
    void deallocate(Component_1407C81D0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Component_1407C81D0* std::vector<Component_1407C81D0>::_Umove(Component_1407C81D0* pFirst, Component_1407C81D0* pLast, Component_1407C81D0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Component_1407C81D0>::_Umove_if_noexcept(Component_1407C81D0* pFirst, Component_1407C81D0* pLast, Component_1407C81D0* pTo) { std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Component_1407C81D0>::_Change_array(Component_1407C81D0* const pNew, const size_t nSize, const size_t nCapacity) { sub_000000014054CCB0((Vector_14054CCB0*)(this), (struct Element_14054CCB0*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Component_1407C81D0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// The growth of the vector, a copy of the function at 0x140548110: with its body in the unit the caller may use the home of an argument.
// 0x0000000140548110
template<> template<> __declspec(noinline) Component_1407C81D0* std::vector<Component_1407C81D0>::_Emplace_reallocate<Component_1407C81D0>(Component_1407C81D0* const pWhere, Component_1407C81D0&& tValue)
{
    Component_1407C81D0*& pFirst = _Mypair._Myval2._Myfirst; for (int nOnce = 1; nOnce; --nOnce) {}
    Component_1407C81D0*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst); for (int nOnce = 1; nOnce; --nOnce) {}
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Component_1407C81D0* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Component_1407C81D0>>::construct(_Getal(), pNew + nWhere, std::forward<Component_1407C81D0>(tValue));
    if (pWhere == pLast)
        _Umove_if_noexcept(pFirst, pLast, pNew);
    else
    {
        _Umove(pFirst, pWhere, pNew);
        _Umove(pWhere, pLast, pNew + nWhere + 1);
    }
    _Change_array(pNew, nNewSize, nNewCapacity);
    return pNew + nWhere;
}

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

typedef entt::sigh<void(entt::registry&, const entt::entity)> Signal_1404EDE50;
// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new and changed ones.
struct Pool_14051F3D0 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1407C81D0> tInstances;            // 0x38
    Signal_1404EDE50 tConstruction;                         // 0x50
    Signal_1404EDE50 tDestruction;                          // 0x68
    Signal_1404EDE50 tUpdate;                               // 0x80

    __forceinline Component_1407C81D0& Get(const entt::entity nEntity) { return tInstances[index(nEntity)]; }
    __forceinline Component_1407C81D0& Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Pair_1404EDE50& tFirst, const Pair_1404EDE50& tSecond)
    {
        tInstances.push_back(Component_1407C81D0{ tFirst, tSecond });
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
        return Get(nEntity);
    }
    __forceinline Component_1407C81D0& Replace(entt::registry& tRegistry, const entt::entity nEntity, const Pair_1404EDE50& tFirst, const Pair_1404EDE50& tSecond)
    {
        Get(nEntity) = Component_1407C81D0{ tFirst, tSecond };
        tUpdate.publish(tRegistry, nEntity);
        return Get(nEntity);
    }
};
struct Registry_14051F3D0
{
    Pool_14051F3D0& Assure();   // 0x000000014051F3D0

    Component_1407C81D0& EmplaceOrReplace(const entt::entity nEntity, const Pair_1404EDE50& tFirst, const Pair_1404EDE50& tSecond);
};

// 0x00000001404EDE50
Component_1407C81D0& Registry_14051F3D0::EmplaceOrReplace(const entt::entity nEntity, const Pair_1404EDE50& tFirst, const Pair_1404EDE50& tSecond)
{
    Pool_14051F3D0& tPool = Assure();
    return tPool.contains(nEntity) ? tPool.Replace(*(entt::registry*)this, nEntity, tFirst, tSecond) : tPool.Emplace(*(entt::registry*)this, nEntity, tFirst, tSecond);
}
