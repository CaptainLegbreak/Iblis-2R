// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_1404E4140;
enum class Arg2_1404E4140 : int;
struct Arg3_1404E4140
{
    void* pValue;
};
struct Arg4_1404E4140
{
    unsigned long long nValue;
    Arg4_1404E4140(const Arg4_1404E4140& other) : nValue(other.nValue) {}
};

template<> bool entt::meta_any::allow_cast<Arg1_1404E4140*>();   // 0x00000001405354C0
template<> bool entt::meta_any::allow_cast<Arg2_1404E4140>();   // 0x00000001405355C0
template<> bool entt::meta_any::allow_cast<Arg3_1404E4140>();   // 0x00000001405356C0
template<> bool entt::meta_any::allow_cast<Arg4_1404E4140>();   // 0x00000001405357C0
template<> Arg1_1404E4140* const* entt::meta_any::try_cast<Arg1_1404E4140* const>();   // 0x000000014054DAF0
template<> const Arg2_1404E4140* entt::meta_any::try_cast<const Arg2_1404E4140>();   // 0x000000014054DBD0
template<> const Arg3_1404E4140* entt::meta_any::try_cast<const Arg3_1404E4140>();   // 0x000000014054DCB0
template<> const Arg4_1404E4140* entt::meta_any::try_cast<const Arg4_1404E4140>();   // 0x000000014054DD90

void sub_0000000140593E60(Arg1_1404E4140* pFirst, Arg2_1404E4140 eSecond, Arg3_1404E4140 tThird, Arg4_1404E4140 tFourth);   // 0x0000000140593E60

struct Type_1404E4140;

// 0x00000001404E4140
entt::meta_any sub_00000001404E4140(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_1404E4140, &sub_0000000140593E60, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<4>{});
}
