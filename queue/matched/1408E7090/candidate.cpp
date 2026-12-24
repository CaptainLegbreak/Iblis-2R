// iblis: std:c++17
// EnTT 3.6 (MIT): the function object inside basic_registry::view<Component...>(exclude<...>) const, which got a body of its own here:
// the view over the pools when all exist, else an empty one.
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component0_1408E7090 { int nValue; };
struct Component1_1408E7090 { int nValue; };
struct Component2_1408E7090 { int nValue; };
struct Component3_1408E7090 { int nValue; };
struct Component4_1408E7090 { int nValue; };
struct Component5_1408E7090 { int nValue; };
struct Component6_1408E7090 { int nValue; };
struct Excluded0_1408E7090 { int nValue; };
struct Excluded1_1408E7090 { int nValue; };

template <class T> using Storage = entt::constness_as_t<typename entt::storage_traits<entt::entity, std::remove_const_t<T>>::storage_type, T>;
using View_1408E7090 = entt::basic_view<entt::entity, entt::exclude_t<Excluded0_1408E7090, Excluded1_1408E7090>, const Component0_1408E7090, const Component1_1408E7090, const Component2_1408E7090, const Component3_1408E7090, const Component4_1408E7090, const Component5_1408E7090, const Component6_1408E7090>;

struct MakeView_1408E7090
{
    View_1408E7090 operator()(Storage<const Component0_1408E7090>* pPool0,
        Storage<const Component1_1408E7090>* pPool1,
        Storage<const Component2_1408E7090>* pPool2,
        Storage<const Component3_1408E7090>* pPool3,
        Storage<const Component4_1408E7090>* pPool4,
        Storage<const Component5_1408E7090>* pPool5,
        Storage<const Component6_1408E7090>* pPool6,
        Storage<const Excluded0_1408E7090>* pExcluded0,
        Storage<const Excluded1_1408E7090>* pExcluded1) const;
};

// 0x00000001408E7090
View_1408E7090 MakeView_1408E7090::operator()(Storage<const Component0_1408E7090>* pPool0,
    Storage<const Component1_1408E7090>* pPool1,
    Storage<const Component2_1408E7090>* pPool2,
    Storage<const Component3_1408E7090>* pPool3,
    Storage<const Component4_1408E7090>* pPool4,
    Storage<const Component5_1408E7090>* pPool5,
    Storage<const Component6_1408E7090>* pPool6,
    Storage<const Excluded0_1408E7090>* pExcluded0,
    Storage<const Excluded1_1408E7090>* pExcluded1) const
{
    return (pPool0 && pPool1 && pPool2 && pPool3 && pPool4 && pPool5 && pPool6 && pExcluded0 && pExcluded1) ? View_1408E7090{ *pPool0, *pPool1, *pPool2, *pPool3, *pPool4, *pPool5, *pPool6, *pExcluded0, *pExcluded1 } : View_1408E7090{};
}
