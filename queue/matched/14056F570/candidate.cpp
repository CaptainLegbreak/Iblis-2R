// iblis: std:c++17
// std::sort over an EnTT group's entities, ordered by the layer and the order kept in one of their components.
#define ENTT_PAGE_SIZE 1024
#include <algorithm>
#include <iterator>
#include <entt/entity/storage.hpp>

struct Component_140511600
{
    unsigned long long nOrder;              // 0x00
    const int* pLayer;                      // 0x08
};
struct Group_1405277A0
{
    void* pPool;                                                     // 0x00
    entt::basic_storage<entt::entity, Component_140511600>* pOrders;   // 0x08
};

// By layer, then by order.
struct Less_1405277A0
{
    bool operator()(const Component_140511600& tA, const Component_140511600& tB) const
    {
        const int a = *tA.pLayer, b = *tB.pLayer;
        return a < b || (a == b && tA.nOrder < tB.nOrder);
    }
};
// The comparison the group makes of it: on two entities, through the pool.
static auto Compare_1405277A0(const Group_1405277A0* pGroup, Less_1405277A0 tLess)
{
    return [pGroup, tLess](const entt::entity nA, const entt::entity nB) { return tLess(pGroup->pOrders->get(nA), pGroup->pOrders->get(nB)); };
}
using It_1405277A0 = std::reverse_iterator<entt::entity*>;
using Pred_1405277A0 = std::_Ref_fn<decltype(Compare_1405277A0(nullptr, Less_1405277A0()))>;

// 0x0000000140571BF0 instance:_Med3_unchecked<*>

// 0x000000014056F570
template std::pair<It_1405277A0, It_1405277A0> std::_Partition_by_median_guess_unchecked<It_1405277A0, Pred_1405277A0>(It_1405277A0, It_1405277A0, Pred_1405277A0);
