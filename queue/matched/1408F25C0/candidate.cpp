// iblis: std:c++17
// EnTT 3.6 (MIT) basic_registry::view<Component...>(exclude<...>) const: the view over the pools that exist, empty when one is missing.
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

int sub_00000001401768B0();   // 0x00000001401768B0
int sub_00000001404CA380();   // 0x00000001404CA380
int sub_00000001404CEBA0();   // 0x00000001404CEBA0
int sub_00000001404CED20();   // 0x00000001404CED20
int sub_000000014052C4C0();   // 0x000000014052C4C0
int sub_000000014052CF00();   // 0x000000014052CF00
int sub_000000014052D9E0();   // 0x000000014052D9E0
int sub_000000014054BB80();   // 0x000000014054BB80

struct Component0_1408F25C0 { int nValue; };
struct Component1_1408F25C0 { int nValue; };
struct Component2_1408F25C0 { int nValue; };
struct Excluded0_1408F25C0 { int nValue; };
struct Excluded1_1408F25C0 { int nValue; };
struct Excluded2_1408F25C0 { int nValue; };
struct Excluded3_1408F25C0 { int nValue; };
struct Excluded4_1408F25C0 { int nValue; };

namespace entt
{
// Each component's index, from the function that hands it out once.
template<> struct type_seq<Component0_1408F25C0> { static id_type value() { return sub_00000001401768B0(); } };
template<> struct type_seq<Component1_1408F25C0> { static id_type value() { return sub_00000001404CED20(); } };
template<> struct type_seq<Component2_1408F25C0> { static id_type value() { return sub_000000014052CF00(); } };
template<> struct type_seq<Excluded0_1408F25C0> { static id_type value() { return sub_00000001404CA380(); } };
template<> struct type_seq<Excluded1_1408F25C0> { static id_type value() { return sub_00000001404CEBA0(); } };
template<> struct type_seq<Excluded2_1408F25C0> { static id_type value() { return sub_000000014052D9E0(); } };
template<> struct type_seq<Excluded3_1408F25C0> { static id_type value() { return sub_000000014054BB80(); } };
template<> struct type_seq<Excluded4_1408F25C0> { static id_type value() { return sub_000000014052C4C0(); } };
}

// 0x00000001408F25C0
template entt::basic_view<entt::entity, entt::exclude_t<Excluded0_1408F25C0, Excluded1_1408F25C0, Excluded2_1408F25C0, Excluded3_1408F25C0, Excluded4_1408F25C0>, const Component0_1408F25C0, const Component1_1408F25C0, const Component2_1408F25C0> entt::basic_registry<entt::entity>::view<const Component0_1408F25C0, const Component1_1408F25C0, const Component2_1408F25C0>(entt::exclude_t<Excluded0_1408F25C0, Excluded1_1408F25C0, Excluded2_1408F25C0, Excluded3_1408F25C0, Excluded4_1408F25C0>) const;
