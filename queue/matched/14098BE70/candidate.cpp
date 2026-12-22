// iblis: std:c++17
// EnTT 3.6 (MIT) basic_registry::view<Component...>(exclude<...>) const: the view over the pools that exist, empty when one is missing.
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

int sub_00000001401B4200();   // 0x00000001401B4200
int sub_00000001401B5AE0();   // 0x00000001401B5AE0
int sub_000000014053D5C0();   // 0x000000014053D5C0
int sub_00000001405B9570();   // 0x00000001405B9570

struct Component0_14098BE70 { int nValue; };
struct Component1_14098BE70 { int nValue; };
struct Component2_14098BE70 { int nValue; };
struct Excluded0_14098BE70 { int nValue; };

namespace entt
{
// Each component's index, from the function that hands it out once.
template<> struct type_seq<Component0_14098BE70> { static id_type value() { return sub_00000001401B4200(); } };
template<> struct type_seq<Component1_14098BE70> { static id_type value() { return sub_000000014053D5C0(); } };
template<> struct type_seq<Component2_14098BE70> { static id_type value() { return sub_00000001405B9570(); } };
template<> struct type_seq<Excluded0_14098BE70> { static id_type value() { return sub_00000001401B5AE0(); } };
}

// 0x000000014098BE70
template entt::basic_view<entt::entity, entt::exclude_t<Excluded0_14098BE70>, const Component0_14098BE70, const Component1_14098BE70, const Component2_14098BE70> entt::basic_registry<entt::entity>::view<const Component0_14098BE70, const Component1_14098BE70, const Component2_14098BE70>(entt::exclude_t<Excluded0_14098BE70>) const;
