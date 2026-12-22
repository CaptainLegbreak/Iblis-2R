// iblis: std:c++17
// EnTT 3.6 (MIT) basic_registry::view<Component...>(exclude<...>) const: the view over the pools that exist, empty when one is missing.
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

int sub_00000001401B4200();   // 0x00000001401B4200
int sub_00000001401B5A80();   // 0x00000001401B5A80
int sub_00000001401B5AE0();   // 0x00000001401B5AE0
int sub_0000000140538C20();   // 0x0000000140538C20
int sub_000000014053D440();   // 0x000000014053D440
int sub_000000014053D5C0();   // 0x000000014053D5C0

struct Component0_1408D27A0 { int nValue; };
struct Component1_1408D27A0 { int nValue; };
struct Component2_1408D27A0 { int nValue; };
struct Excluded0_1408D27A0 { int nValue; };
struct Excluded1_1408D27A0 { int nValue; };
struct Excluded2_1408D27A0 { int nValue; };

namespace entt
{
// Each component's index, from the function that hands it out once.
template<> struct type_seq<Component0_1408D27A0> { static id_type value() { return sub_00000001401B4200(); } };
template<> struct type_seq<Component1_1408D27A0> { static id_type value() { return sub_000000014053D5C0(); } };
template<> struct type_seq<Component2_1408D27A0> { static id_type value() { return sub_0000000140538C20(); } };
template<> struct type_seq<Excluded0_1408D27A0> { static id_type value() { return sub_00000001401B5AE0(); } };
template<> struct type_seq<Excluded1_1408D27A0> { static id_type value() { return sub_00000001401B5A80(); } };
template<> struct type_seq<Excluded2_1408D27A0> { static id_type value() { return sub_000000014053D440(); } };
}

// 0x00000001408D27A0
template entt::basic_view<entt::entity, entt::exclude_t<Excluded0_1408D27A0, Excluded1_1408D27A0, Excluded2_1408D27A0>, const Component0_1408D27A0, const Component1_1408D27A0, const Component2_1408D27A0> entt::basic_registry<entt::entity>::view<const Component0_1408D27A0, const Component1_1408D27A0, const Component2_1408D27A0>(entt::exclude_t<Excluded0_1408D27A0, Excluded1_1408D27A0, Excluded2_1408D27A0>) const;
