// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_140626570;
struct Arg2_140626570
{
    unsigned long long value;
    Arg2_140626570(const Arg2_140626570& other) : value(other.value) {}
};

template<> bool entt::meta_any::allow_cast<Arg1_140626570*>();   // 0x0000000140639960
template<> Arg1_140626570* const* entt::meta_any::try_cast<Arg1_140626570* const>();   // 0x000000014063C7B0
template<> bool entt::meta_any::allow_cast<Arg2_140626570>();   // 0x00000001405A40F0
template<> const Arg2_140626570* entt::meta_any::try_cast<const Arg2_140626570>();   // 0x00000001405BC860
void sub_0000000140621340(Arg1_140626570*, Arg2_140626570);   // 0x0000000140621340

struct Type_140626570;

// 0x0000000140626570
entt::meta_any sub_0000000140626570(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_140626570, &sub_0000000140621340, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<2>{});
}
