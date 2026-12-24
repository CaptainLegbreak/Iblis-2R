// iblis: std:c++17
// EnTT 3.6 (MIT) basic_registry::view<Component...>(exclude<...>) const: the view over the pools that exist, empty when one is missing.
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

int sub_00000001401768B0();   // 0x00000001401768B0
int sub_0000000140178190();   // 0x0000000140178190
int sub_00000001404CED20();   // 0x00000001404CED20
int sub_000000014054AAA0();   // 0x000000014054AAA0

struct Component0_1409192D0 { int nValue; };
struct Component1_1409192D0 { int nValue; };
struct Component2_1409192D0 { int nValue; };
struct Excluded0_1409192D0 { int nValue; };

namespace entt
{
// Each component's index, from the function that hands it out once.
template<> struct type_seq<Component0_1409192D0> { static id_type value() { return sub_00000001401768B0(); } };
template<> struct type_seq<Component1_1409192D0> { static id_type value() { return sub_00000001404CED20(); } };
template<> struct type_seq<Component2_1409192D0> { static id_type value() { return sub_000000014054AAA0(); } };
template<> struct type_seq<Excluded0_1409192D0> { static id_type value() { return sub_0000000140178190(); } };
}

// 0x00000001409192D0
template entt::basic_view<entt::entity, entt::exclude_t<Excluded0_1409192D0>, const Component0_1409192D0, const Component1_1409192D0, const Component2_1409192D0> entt::basic_registry<entt::entity>::view<const Component0_1409192D0, const Component1_1409192D0, const Component2_1409192D0>(entt::exclude_t<Excluded0_1409192D0>) const;
