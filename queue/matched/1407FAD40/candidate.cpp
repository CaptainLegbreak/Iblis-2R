// Ported by tools/clone_port.py from the verified 0x00000001404E2A70 (sub_00000001404E2A70): the same code once relocations are masked.
// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_1404E2A70;
enum class Arg2_1404E2A70 : int;
struct Arg3_1404E2A70
{
    void* pValue;
};
struct Arg4_1404E2A70
{
    unsigned long long nValue;
    Arg4_1404E2A70(const Arg4_1404E2A70& other) : nValue(other.nValue) {}
};

template<> bool entt::meta_any::allow_cast<Arg1_1404E2A70*>();   // 0x00000001405354C0
template<> bool entt::meta_any::allow_cast<Arg2_1404E2A70>();   // 0x00000001405355C0
template<> bool entt::meta_any::allow_cast<Arg3_1404E2A70>();   // 0x00000001405356C0
template<> bool entt::meta_any::allow_cast<Arg4_1404E2A70>();   // 0x00000001405357C0
template<> Arg1_1404E2A70* const* entt::meta_any::try_cast<Arg1_1404E2A70* const>();   // 0x000000014054DAF0
template<> const Arg2_1404E2A70* entt::meta_any::try_cast<const Arg2_1404E2A70>();   // 0x000000014054DBD0
template<> const Arg3_1404E2A70* entt::meta_any::try_cast<const Arg3_1404E2A70>();   // 0x000000014054DCB0
template<> const Arg4_1404E2A70* entt::meta_any::try_cast<const Arg4_1404E2A70>();   // 0x000000014054DD90

void sub_0000000140827510(Arg1_1404E2A70* pFirst, Arg2_1404E2A70 eSecond, Arg3_1404E2A70 tThird, Arg4_1404E2A70 tFourth);   // 0x0000000140827510
// iblis: differs the reflection thunk passes all four registered argument types; the callee's own definition names its parameters differently

struct Type_1404E2A70;

// 0x00000001407FAD40
entt::meta_any sub_00000001407FAD40(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_1404E2A70, &sub_0000000140827510, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<4>{});
}
