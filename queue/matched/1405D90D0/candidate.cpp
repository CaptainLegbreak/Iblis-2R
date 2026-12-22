// iblis: std:c++17
// std::sort over an EnTT group's entities, ordered by the layer and the order kept in one of their components.
#define ENTT_PAGE_SIZE 1024
#include <algorithm>
#include <iterator>
#include <entt/entity/storage.hpp>

struct Component_140580010
{
    unsigned long long nOrder;              // 0x00
    const int* pLayer;                      // 0x08
};
struct Group_1405960D0
{
    void* pPool;                                                     // 0x00
    entt::basic_storage<entt::entity, Component_140580010>* pOrders;   // 0x08
};

// By layer, then by order.
struct Less_1405960D0
{
    const Group_1405960D0* pGroup;

    bool operator()(const entt::entity nA, const entt::entity nB) const { return Compare(pGroup->pOrders->get(nA), pGroup->pOrders->get(nB)); }
    static bool Compare(const Component_140580010& tA, const Component_140580010& tB)
    {
        const int a = *tA.pLayer, b = *tB.pLayer;
        return a < b || (a == b && tA.nOrder < tB.nOrder);
    }
};
using It_1405960D0 = std::reverse_iterator<entt::entity*>;
using Pred_1405960D0 = std::_Ref_fn<Less_1405960D0>;

template<> It_1405960D0 std::_Insertion_sort_unchecked<It_1405960D0, Pred_1405960D0>(It_1405960D0, const It_1405960D0, Pred_1405960D0);   // 0x00000001405DDF50
template<> void std::_Pop_heap_hole_by_index<It_1405960D0, entt::entity, Pred_1405960D0>(It_1405960D0, long long, long long, entt::entity&&, Pred_1405960D0);   // 0x00000001405E0580
template<> __declspec(noalias) std::pair<It_1405960D0, It_1405960D0> std::_Partition_by_median_guess_unchecked<It_1405960D0, Pred_1405960D0>(It_1405960D0, It_1405960D0, Pred_1405960D0);   // 0x00000001405DE120

// 0x00000001405D90D0
template void std::_Sort_unchecked<It_1405960D0, Pred_1405960D0>(It_1405960D0, It_1405960D0, long long, Pred_1405960D0);
