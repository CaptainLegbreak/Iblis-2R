// Ported by tools/clone_port.py from the verified 0x0000000140551320 (sub_0000000140551320): the same code once relocations are masked.
// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_140551320;
enum class Arg2_140551320 : int;
struct Arg3_140551320
{
    void* pValue;
};
struct Arg4_140551320
{
    unsigned long long nValue;
    Arg4_140551320(const Arg4_140551320& other) : nValue(other.nValue) {}
};

template<> bool entt::meta_any::allow_cast<Arg1_140551320*>();   // 0x00000001405A3DF0
template<> bool entt::meta_any::allow_cast<Arg2_140551320>();   // 0x00000001405A3EF0
template<> bool entt::meta_any::allow_cast<Arg3_140551320>();   // 0x00000001405A3FF0
template<> bool entt::meta_any::allow_cast<Arg4_140551320>();   // 0x00000001405A40F0
template<> Arg1_140551320* const* entt::meta_any::try_cast<Arg1_140551320* const>();   // 0x00000001405BC5C0
template<> const Arg2_140551320* entt::meta_any::try_cast<const Arg2_140551320>();   // 0x00000001405BC6A0
template<> const Arg3_140551320* entt::meta_any::try_cast<const Arg3_140551320>();   // 0x00000001405BC780
template<> const Arg4_140551320* entt::meta_any::try_cast<const Arg4_140551320>();   // 0x00000001405BC860

void sub_000000014070CC50(Arg1_140551320* pFirst, Arg2_140551320 eSecond, Arg3_140551320 tThird, Arg4_140551320 tFourth);   // 0x000000014070CC50
// iblis: differs the reflection thunk passes all four registered argument types; the callee's own definition names its parameters differently

struct Type_140551320;

// 0x00000001406E3940
entt::meta_any sub_00000001406E3940(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_140551320, &sub_000000014070CC50, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<4>{});
}
