// iblis: std:c++17
// EnTT 3.6 (MIT): the function object inside basic_registry::view<Component...>(exclude<...>) const, which got a body of its own here:
// the view over the pools when all exist, else an empty one.
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component0_1408B4530 { int nValue; };
struct Component1_1408B4530 { int nValue; };
struct Component2_1408B4530 { int nValue; };
struct Component3_1408B4530 { int nValue; };
struct Component4_1408B4530 { int nValue; };
struct Component5_1408B4530 { int nValue; };
struct Excluded0_1408B4530 { int nValue; };
struct Excluded1_1408B4530 { int nValue; };
struct Excluded2_1408B4530 { int nValue; };
struct Excluded3_1408B4530 { int nValue; };
struct Excluded4_1408B4530 { int nValue; };

template <class T> using Storage = entt::constness_as_t<typename entt::storage_traits<entt::entity, std::remove_const_t<T>>::storage_type, T>;
using View_1408B4530 = entt::basic_view<entt::entity, entt::exclude_t<Excluded0_1408B4530, Excluded1_1408B4530, Excluded2_1408B4530, Excluded3_1408B4530, Excluded4_1408B4530>, const Component0_1408B4530, const Component1_1408B4530, const Component2_1408B4530, const Component3_1408B4530, const Component4_1408B4530, const Component5_1408B4530>;

struct MakeView_1408B4530
{
    View_1408B4530 operator()(Storage<const Component0_1408B4530>* pPool0,
        Storage<const Component1_1408B4530>* pPool1,
        Storage<const Component2_1408B4530>* pPool2,
        Storage<const Component3_1408B4530>* pPool3,
        Storage<const Component4_1408B4530>* pPool4,
        Storage<const Component5_1408B4530>* pPool5,
        Storage<const Excluded0_1408B4530>* pExcluded0,
        Storage<const Excluded1_1408B4530>* pExcluded1,
        Storage<const Excluded2_1408B4530>* pExcluded2,
        Storage<const Excluded3_1408B4530>* pExcluded3,
        Storage<const Excluded4_1408B4530>* pExcluded4) const;
};

// 0x00000001408B4530
View_1408B4530 MakeView_1408B4530::operator()(Storage<const Component0_1408B4530>* pPool0,
    Storage<const Component1_1408B4530>* pPool1,
    Storage<const Component2_1408B4530>* pPool2,
    Storage<const Component3_1408B4530>* pPool3,
    Storage<const Component4_1408B4530>* pPool4,
    Storage<const Component5_1408B4530>* pPool5,
    Storage<const Excluded0_1408B4530>* pExcluded0,
    Storage<const Excluded1_1408B4530>* pExcluded1,
    Storage<const Excluded2_1408B4530>* pExcluded2,
    Storage<const Excluded3_1408B4530>* pExcluded3,
    Storage<const Excluded4_1408B4530>* pExcluded4) const
{
    return (pPool0 && pPool1 && pPool2 && pPool3 && pPool4 && pPool5 && pExcluded0 && pExcluded1 && pExcluded2 && pExcluded3 && pExcluded4) ? View_1408B4530{ *pPool0, *pPool1, *pPool2, *pPool3, *pPool4, *pPool5, *pExcluded0, *pExcluded1, *pExcluded2, *pExcluded3, *pExcluded4 } : View_1408B4530{};
}
