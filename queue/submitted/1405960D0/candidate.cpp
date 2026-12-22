// iblis: std:c++17
// EnTT: an owning group sorted by one of its components, from the published header.
#define ENTT_PAGE_SIZE 1024
#include <entt/entt.hpp>

// The library's own body, inlined for every pool of the group.
template<> __forceinline void entt::basic_sparse_set<entt::entity>::swap(const entt::entity lhs, const entt::entity rhs)
{
    const auto from = index(lhs);
    const auto to = index(rhs);
    std::swap(sparse[page(lhs)][offset(lhs)], sparse[page(rhs)][offset(rhs)]);
    std::swap(packed[from], packed[to]);
    swap_at(from, to);
}

struct Component_140580220 { char aData[8]; };
struct Component_140580010
{
    unsigned long long nOrder;              // 0x00
    const int* pLayer;                      // 0x08
};
struct Component_14053C110 { char aData[8]; };
struct Component_14058DFB0 { char aData[8]; };

// By layer, then by order.
namespace
{
struct Less_1405960D0
{
    bool operator()(const Component_140580010& tA, const Component_140580010& tB) const
    {
        const int a = *tA.pLayer, b = *tB.pLayer; return a < b || (a == b && tA.nOrder < tB.nOrder);
    }
};
}

// std::sort's own worker for this comparator, out of line in the original.
template<class It, class Pr> void sub_00000001405D90D0(It tFirst, It tLast, long long nIdeal, Pr tPred);   // 0x00000001405D90D0

// entt::std_sort: std::sort, down to its worker.
struct Sort_1405960D0
{
    template<class It, class Compare> void operator()(It tFirst, It tLast, Compare tCompare) const
    {
        const auto pFirst = std::_Get_unwrapped(tFirst);
        const auto pLast = std::_Get_unwrapped(tLast);
        sub_00000001405D90D0(pFirst, pLast, pLast - pFirst, std::_Pass_fn(tCompare));
    }
};

// 0x00000001405960D0
template void entt::basic_group<entt::entity, entt::exclude_t<Component_14058DFB0>, entt::get_t<>, Component_140580220, Component_140580010, Component_14053C110>::sort<Component_140580010>(Less_1405960D0, Sort_1405960D0) const;
