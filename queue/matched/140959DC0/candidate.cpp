// iblis: std:c++17
// EnTT 3.6 (MIT): the function object inside basic_registry::view<Component...>(exclude<...>) const, which got a body of its own here:
// the view over the pools when all exist, else an empty one.
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component0_140959DC0 { int nValue; };
struct Component1_140959DC0 { int nValue; };
struct Component2_140959DC0 { int nValue; };
struct Component3_140959DC0 { int nValue; };
struct Component4_140959DC0 { int nValue; };
struct Component5_140959DC0 { int nValue; };
struct Component6_140959DC0 { int nValue; };
struct Excluded0_140959DC0 { int nValue; };
struct Excluded1_140959DC0 { int nValue; };

template <class T> using Storage = entt::constness_as_t<typename entt::storage_traits<entt::entity, std::remove_const_t<T>>::storage_type, T>;
using View_140959DC0 = entt::basic_view<entt::entity, entt::exclude_t<Excluded0_140959DC0, Excluded1_140959DC0>, const Component0_140959DC0, const Component1_140959DC0, const Component2_140959DC0, const Component3_140959DC0, const Component4_140959DC0, const Component5_140959DC0, const Component6_140959DC0>;

struct MakeView_140959DC0
{
    View_140959DC0 operator()(Storage<const Component0_140959DC0>* pPool0,
        Storage<const Component1_140959DC0>* pPool1,
        Storage<const Component2_140959DC0>* pPool2,
        Storage<const Component3_140959DC0>* pPool3,
        Storage<const Component4_140959DC0>* pPool4,
        Storage<const Component5_140959DC0>* pPool5,
        Storage<const Component6_140959DC0>* pPool6,
        Storage<const Excluded0_140959DC0>* pExcluded0,
        Storage<const Excluded1_140959DC0>* pExcluded1) const;
};

// 0x0000000140959DC0
View_140959DC0 MakeView_140959DC0::operator()(Storage<const Component0_140959DC0>* pPool0,
    Storage<const Component1_140959DC0>* pPool1,
    Storage<const Component2_140959DC0>* pPool2,
    Storage<const Component3_140959DC0>* pPool3,
    Storage<const Component4_140959DC0>* pPool4,
    Storage<const Component5_140959DC0>* pPool5,
    Storage<const Component6_140959DC0>* pPool6,
    Storage<const Excluded0_140959DC0>* pExcluded0,
    Storage<const Excluded1_140959DC0>* pExcluded1) const
{
    return (pPool0 && pPool1 && pPool2 && pPool3 && pPool4 && pPool5 && pPool6 && pExcluded0 && pExcluded1) ? View_140959DC0{ *pPool0, *pPool1, *pPool2, *pPool3, *pPool4, *pPool5, *pPool6, *pExcluded0, *pExcluded1 } : View_140959DC0{};
}
