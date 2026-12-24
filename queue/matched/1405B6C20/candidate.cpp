// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_1405B6C20;
struct Arg2_1405B6C20
{
    unsigned long long value;
    Arg2_1405B6C20(const Arg2_1405B6C20& other) : value(other.value) {}
};

template<> bool entt::meta_any::allow_cast<Arg1_1405B6C20*>();   // 0x00000001405C9FF0
template<> Arg1_1405B6C20* const* entt::meta_any::try_cast<Arg1_1405B6C20* const>();   // 0x00000001405CCE40
template<> bool entt::meta_any::allow_cast<Arg2_1405B6C20>();   // 0x00000001405357C0
template<> const Arg2_1405B6C20* entt::meta_any::try_cast<const Arg2_1405B6C20>();   // 0x000000014054DD90
void sub_00000001405B19F0(Arg1_1405B6C20*, Arg2_1405B6C20);   // 0x00000001405B19F0

struct Type_1405B6C20;

// 0x00000001405B6C20
entt::meta_any sub_00000001405B6C20(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_1405B6C20, &sub_00000001405B19F0, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<2>{});
}
