// iblis: std:c++17
// EnTT 3.6 (MIT): the function object inside basic_registry::view<Component...>(exclude<...>) const, which got a body of its own here:
// the view over the pools when all exist, else an empty one.
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component0_1408F03A0 { int nValue; };
struct Component1_1408F03A0 { int nValue; };
struct Component2_1408F03A0 { int nValue; };
struct Component3_1408F03A0 { int nValue; };
struct Excluded0_1408F03A0 { int nValue; };
struct Excluded1_1408F03A0 { int nValue; };
struct Excluded2_1408F03A0 { int nValue; };
struct Excluded3_1408F03A0 { int nValue; };
struct Excluded4_1408F03A0 { int nValue; };
struct Excluded5_1408F03A0 { int nValue; };
struct Excluded6_1408F03A0 { int nValue; };
struct Excluded7_1408F03A0 { int nValue; };

template <class T> using Storage = entt::constness_as_t<typename entt::storage_traits<entt::entity, std::remove_const_t<T>>::storage_type, T>;
using View_1408F03A0 = entt::basic_view<entt::entity, entt::exclude_t<Excluded0_1408F03A0, Excluded1_1408F03A0, Excluded2_1408F03A0, Excluded3_1408F03A0, Excluded4_1408F03A0, Excluded5_1408F03A0, Excluded6_1408F03A0, Excluded7_1408F03A0>, const Component0_1408F03A0, const Component1_1408F03A0, const Component2_1408F03A0, const Component3_1408F03A0>;

struct MakeView_1408F03A0
{
    View_1408F03A0 operator()(Storage<const Component0_1408F03A0>* pPool0,
        Storage<const Component1_1408F03A0>* pPool1,
        Storage<const Component2_1408F03A0>* pPool2,
        Storage<const Component3_1408F03A0>* pPool3,
        Storage<const Excluded0_1408F03A0>* pExcluded0,
        Storage<const Excluded1_1408F03A0>* pExcluded1,
        Storage<const Excluded2_1408F03A0>* pExcluded2,
        Storage<const Excluded3_1408F03A0>* pExcluded3,
        Storage<const Excluded4_1408F03A0>* pExcluded4,
        Storage<const Excluded5_1408F03A0>* pExcluded5,
        Storage<const Excluded6_1408F03A0>* pExcluded6,
        Storage<const Excluded7_1408F03A0>* pExcluded7) const;
};

// 0x00000001408F03A0
View_1408F03A0 MakeView_1408F03A0::operator()(Storage<const Component0_1408F03A0>* pPool0,
    Storage<const Component1_1408F03A0>* pPool1,
    Storage<const Component2_1408F03A0>* pPool2,
    Storage<const Component3_1408F03A0>* pPool3,
    Storage<const Excluded0_1408F03A0>* pExcluded0,
    Storage<const Excluded1_1408F03A0>* pExcluded1,
    Storage<const Excluded2_1408F03A0>* pExcluded2,
    Storage<const Excluded3_1408F03A0>* pExcluded3,
    Storage<const Excluded4_1408F03A0>* pExcluded4,
    Storage<const Excluded5_1408F03A0>* pExcluded5,
    Storage<const Excluded6_1408F03A0>* pExcluded6,
    Storage<const Excluded7_1408F03A0>* pExcluded7) const
{
    return (pPool0 && pPool1 && pPool2 && pPool3 && pExcluded0 && pExcluded1 && pExcluded2 && pExcluded3 && pExcluded4 && pExcluded5 && pExcluded6 && pExcluded7) ? View_1408F03A0{ *pPool0, *pPool1, *pPool2, *pPool3, *pExcluded0, *pExcluded1, *pExcluded2, *pExcluded3, *pExcluded4, *pExcluded5, *pExcluded6, *pExcluded7 } : View_1408F03A0{};
}
