// iblis: std:c++17
// EnTT 3.6 (MIT): the function object inside basic_registry::view<Component...>(exclude<...>) const, which got a body of its own here:
// the view over the pools when all exist, else an empty one.
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component0_140963070 { int nValue; };
struct Component1_140963070 { int nValue; };
struct Component2_140963070 { int nValue; };
struct Component3_140963070 { int nValue; };
struct Excluded0_140963070 { int nValue; };
struct Excluded1_140963070 { int nValue; };
struct Excluded2_140963070 { int nValue; };
struct Excluded3_140963070 { int nValue; };
struct Excluded4_140963070 { int nValue; };
struct Excluded5_140963070 { int nValue; };
struct Excluded6_140963070 { int nValue; };
struct Excluded7_140963070 { int nValue; };

template <class T> using Storage = entt::constness_as_t<typename entt::storage_traits<entt::entity, std::remove_const_t<T>>::storage_type, T>;
using View_140963070 = entt::basic_view<entt::entity, entt::exclude_t<Excluded0_140963070, Excluded1_140963070, Excluded2_140963070, Excluded3_140963070, Excluded4_140963070, Excluded5_140963070, Excluded6_140963070, Excluded7_140963070>, const Component0_140963070, const Component1_140963070, const Component2_140963070, const Component3_140963070>;

struct MakeView_140963070
{
    View_140963070 operator()(Storage<const Component0_140963070>* pPool0,
        Storage<const Component1_140963070>* pPool1,
        Storage<const Component2_140963070>* pPool2,
        Storage<const Component3_140963070>* pPool3,
        Storage<const Excluded0_140963070>* pExcluded0,
        Storage<const Excluded1_140963070>* pExcluded1,
        Storage<const Excluded2_140963070>* pExcluded2,
        Storage<const Excluded3_140963070>* pExcluded3,
        Storage<const Excluded4_140963070>* pExcluded4,
        Storage<const Excluded5_140963070>* pExcluded5,
        Storage<const Excluded6_140963070>* pExcluded6,
        Storage<const Excluded7_140963070>* pExcluded7) const;
};

// 0x0000000140963070
View_140963070 MakeView_140963070::operator()(Storage<const Component0_140963070>* pPool0,
    Storage<const Component1_140963070>* pPool1,
    Storage<const Component2_140963070>* pPool2,
    Storage<const Component3_140963070>* pPool3,
    Storage<const Excluded0_140963070>* pExcluded0,
    Storage<const Excluded1_140963070>* pExcluded1,
    Storage<const Excluded2_140963070>* pExcluded2,
    Storage<const Excluded3_140963070>* pExcluded3,
    Storage<const Excluded4_140963070>* pExcluded4,
    Storage<const Excluded5_140963070>* pExcluded5,
    Storage<const Excluded6_140963070>* pExcluded6,
    Storage<const Excluded7_140963070>* pExcluded7) const
{
    return (pPool0 && pPool1 && pPool2 && pPool3 && pExcluded0 && pExcluded1 && pExcluded2 && pExcluded3 && pExcluded4 && pExcluded5 && pExcluded6 && pExcluded7) ? View_140963070{ *pPool0, *pPool1, *pPool2, *pPool3, *pExcluded0, *pExcluded1, *pExcluded2, *pExcluded3, *pExcluded4, *pExcluded5, *pExcluded6, *pExcluded7 } : View_140963070{};
}
