// iblis: std:c++17
// EnTT 3.6 (MIT) basic_registry::view<Component...>(exclude<...>) const: the view over the pools that exist, empty when one is missing.
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

int sub_00000001401768B0();   // 0x00000001401768B0
int sub_0000000140178130();   // 0x0000000140178130
int sub_0000000140178190();   // 0x0000000140178190
int sub_00000001404CA380();   // 0x00000001404CA380
int sub_00000001404CEBA0();   // 0x00000001404CEBA0
int sub_00000001404CED20();   // 0x00000001404CED20
int sub_000000014054A980();   // 0x000000014054A980
int sub_000000014054BB80();   // 0x000000014054BB80

struct Component0_140843370 { int nValue; };
struct Component1_140843370 { int nValue; };
struct Component2_140843370 { int nValue; };
struct Excluded0_140843370 { int nValue; };
struct Excluded1_140843370 { int nValue; };
struct Excluded2_140843370 { int nValue; };
struct Excluded3_140843370 { int nValue; };
struct Excluded4_140843370 { int nValue; };

namespace entt
{
// Each component's index, from the function that hands it out once.
template<> struct type_seq<Component0_140843370> { static id_type value() { return sub_00000001404CED20(); } };
template<> struct type_seq<Component1_140843370> { static id_type value() { return sub_00000001401768B0(); } };
template<> struct type_seq<Component2_140843370> { static id_type value() { return sub_000000014054A980(); } };
template<> struct type_seq<Excluded0_140843370> { static id_type value() { return sub_0000000140178190(); } };
template<> struct type_seq<Excluded1_140843370> { static id_type value() { return sub_0000000140178130(); } };
template<> struct type_seq<Excluded2_140843370> { static id_type value() { return sub_00000001404CEBA0(); } };
template<> struct type_seq<Excluded3_140843370> { static id_type value() { return sub_00000001404CA380(); } };
template<> struct type_seq<Excluded4_140843370> { static id_type value() { return sub_000000014054BB80(); } };
}

// 0x0000000140843370
template entt::basic_view<entt::entity, entt::exclude_t<Excluded0_140843370, Excluded1_140843370, Excluded2_140843370, Excluded3_140843370, Excluded4_140843370>, const Component0_140843370, const Component1_140843370, const Component2_140843370> entt::basic_registry<entt::entity>::view<const Component0_140843370, const Component1_140843370, const Component2_140843370>(entt::exclude_t<Excluded0_140843370, Excluded1_140843370, Excluded2_140843370, Excluded3_140843370, Excluded4_140843370>) const;
