// iblis: std:c++17
// EnTT 3.6 (MIT): the function object inside basic_registry::view<Component...>(exclude<...>) const, which got a body of its own here:
// the view over the pools when all exist, else an empty one.
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component0_140843130 { int nValue; };
struct Component1_140843130 { int nValue; };
struct Component2_140843130 { int nValue; };
struct Component3_140843130 { int nValue; };
struct Component4_140843130 { int nValue; };
struct Component5_140843130 { int nValue; };
struct Excluded0_140843130 { int nValue; };
struct Excluded1_140843130 { int nValue; };
struct Excluded2_140843130 { int nValue; };
struct Excluded3_140843130 { int nValue; };
struct Excluded4_140843130 { int nValue; };

template <class T> using Storage = entt::constness_as_t<typename entt::storage_traits<entt::entity, std::remove_const_t<T>>::storage_type, T>;
using View_140843130 = entt::basic_view<entt::entity, entt::exclude_t<Excluded0_140843130, Excluded1_140843130, Excluded2_140843130, Excluded3_140843130, Excluded4_140843130>, const Component0_140843130, const Component1_140843130, const Component2_140843130, const Component3_140843130, const Component4_140843130, const Component5_140843130>;

struct MakeView_140843130
{
    View_140843130 operator()(Storage<const Component0_140843130>* pPool0,
        Storage<const Component1_140843130>* pPool1,
        Storage<const Component2_140843130>* pPool2,
        Storage<const Component3_140843130>* pPool3,
        Storage<const Component4_140843130>* pPool4,
        Storage<const Component5_140843130>* pPool5,
        Storage<const Excluded0_140843130>* pExcluded0,
        Storage<const Excluded1_140843130>* pExcluded1,
        Storage<const Excluded2_140843130>* pExcluded2,
        Storage<const Excluded3_140843130>* pExcluded3,
        Storage<const Excluded4_140843130>* pExcluded4) const;
};

// 0x0000000140843130
View_140843130 MakeView_140843130::operator()(Storage<const Component0_140843130>* pPool0,
    Storage<const Component1_140843130>* pPool1,
    Storage<const Component2_140843130>* pPool2,
    Storage<const Component3_140843130>* pPool3,
    Storage<const Component4_140843130>* pPool4,
    Storage<const Component5_140843130>* pPool5,
    Storage<const Excluded0_140843130>* pExcluded0,
    Storage<const Excluded1_140843130>* pExcluded1,
    Storage<const Excluded2_140843130>* pExcluded2,
    Storage<const Excluded3_140843130>* pExcluded3,
    Storage<const Excluded4_140843130>* pExcluded4) const
{
    return (pPool0 && pPool1 && pPool2 && pPool3 && pPool4 && pPool5 && pExcluded0 && pExcluded1 && pExcluded2 && pExcluded3 && pExcluded4) ? View_140843130{ *pPool0, *pPool1, *pPool2, *pPool3, *pPool4, *pPool5, *pExcluded0, *pExcluded1, *pExcluded2, *pExcluded3, *pExcluded4 } : View_140843130{};
}
