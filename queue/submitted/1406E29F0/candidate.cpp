// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_1406E29F0;
enum class Arg2_1406E29F0 : int;
struct Arg3_1406E29F0
{
    void* pValue;
};
struct Arg4_1406E29F0
{
    unsigned long long nValue;
    Arg4_1406E29F0(const Arg4_1406E29F0& other) : nValue(other.nValue) {}
};

template<> bool entt::meta_any::allow_cast<Arg1_1406E29F0*>();   // 0x00000001405A3DF0
template<> bool entt::meta_any::allow_cast<Arg2_1406E29F0>();   // 0x00000001405A3EF0
template<> bool entt::meta_any::allow_cast<Arg3_1406E29F0>();   // 0x00000001405A3FF0
template<> bool entt::meta_any::allow_cast<Arg4_1406E29F0>();   // 0x00000001405A40F0
template<> Arg1_1406E29F0* const* entt::meta_any::try_cast<Arg1_1406E29F0* const>();   // 0x00000001405BC5C0
template<> const Arg2_1406E29F0* entt::meta_any::try_cast<const Arg2_1406E29F0>();   // 0x00000001405BC6A0
template<> const Arg3_1406E29F0* entt::meta_any::try_cast<const Arg3_1406E29F0>();   // 0x00000001405BC780
template<> const Arg4_1406E29F0* entt::meta_any::try_cast<const Arg4_1406E29F0>();   // 0x00000001405BC860

void sub_000000014070BAA0(Arg1_1406E29F0* pFirst, Arg2_1406E29F0 eSecond, Arg3_1406E29F0 tThird, Arg4_1406E29F0 tFourth);   // 0x000000014070BAA0

struct Type_1406E29F0;

// 0x00000001406E29F0
entt::meta_any sub_00000001406E29F0(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_1406E29F0, &sub_000000014070BAA0, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<4>{});
}
