// iblis: std:c++17
// EnTT 3.6 (MIT): gives an entity a component with its default value.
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

struct Component_140687F70
{
    int nValue;            // 0x00
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140687F70>
{
public:
    typedef Component_140687F70 value_type;
    allocator() {}
    Component_140687F70* allocate(size_t n) { return static_cast<Component_140687F70*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_140687F70), alignof(Component_140687F70))); }
    void deallocate(Component_140687F70* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> [[noreturn]] void std::vector<Component_140687F70>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it
template<> __forceinline void std::vector<Component_140687F70>::_Change_array(Component_140687F70* const pNew, const size_t nSize, const size_t nCapacity)
{
    auto& t = _Mypair._Myval2;
    if (t._Myfirst)
        _Getal().deallocate(t._Myfirst, static_cast<size_t>(t._Myend - t._Myfirst));
    t._Myfirst = pNew;
    t._Mylast = pNew + nSize;
    t._Myend = pNew + nCapacity;
}
template<> template<> __forceinline Component_140687F70* std::vector<Component_140687F70>::_Emplace_reallocate<Component_140687F70>(Component_140687F70* const pWhere , Component_140687F70&& tValue)
{
    auto& tData = _Mypair._Myval2;
    Component_140687F70*& pFirst = tData._Myfirst;
    Component_140687F70*& pLast = tData._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOld = static_cast<size_t>(pLast - pFirst);
    if (nOld == max_size())
        _Xlength();
    const size_t nNew = nOld + 1;
    const size_t nCapacity = _Calculate_growth(nNew);
    Component_140687F70* const pNew = _Getal().allocate(nCapacity);
    ::new ((void*)(pNew + nWhere)) Component_140687F70(std::move(tValue));
    if (pWhere == pLast)
        _Umove_if_noexcept(pFirst, pLast, pNew);
    else
    {
        _Umove(pFirst, pWhere, pNew);
        _Umove(pWhere, pLast, pNew + nWhere + 1);
    }
    _Change_array(pNew, nNew, nCapacity);
    return pNew + nWhere;
}

// The component's pool, as EnTT lays it out: the sparse set and the components.
struct Storage_140687F70 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_140687F70> tInstances;            // 0x38

    Component_140687F70& Emplace(const entt::entity nEntity);
};

// 0x0000000140687F70
Component_140687F70& Storage_140687F70::Emplace(const entt::entity nEntity)
{
    tInstances.push_back(Component_140687F70());
    entt::basic_sparse_set<entt::entity>::emplace(nEntity);
    return tInstances.back();
}
