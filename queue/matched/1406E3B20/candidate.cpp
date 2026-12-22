// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_1406E3B20;
enum class Arg2_1406E3B20 : int;
struct Arg3_1406E3B20
{
    void* pValue;
};
struct Arg4_1406E3B20
{
    unsigned long long nValue;
    Arg4_1406E3B20(const Arg4_1406E3B20& other) : nValue(other.nValue) {}
};

template<> bool entt::meta_any::allow_cast<Arg1_1406E3B20*>();   // 0x00000001405A3DF0
template<> bool entt::meta_any::allow_cast<Arg2_1406E3B20>();   // 0x00000001405A3EF0
template<> bool entt::meta_any::allow_cast<Arg3_1406E3B20>();   // 0x00000001405A3FF0
template<> bool entt::meta_any::allow_cast<Arg4_1406E3B20>();   // 0x00000001405A40F0
template<> Arg1_1406E3B20* const* entt::meta_any::try_cast<Arg1_1406E3B20* const>();   // 0x00000001405BC5C0
template<> const Arg2_1406E3B20* entt::meta_any::try_cast<const Arg2_1406E3B20>();   // 0x00000001405BC6A0
template<> const Arg3_1406E3B20* entt::meta_any::try_cast<const Arg3_1406E3B20>();   // 0x00000001405BC780
template<> const Arg4_1406E3B20* entt::meta_any::try_cast<const Arg4_1406E3B20>();   // 0x00000001405BC860

void sub_000000014070C390(Arg1_1406E3B20* pFirst, Arg2_1406E3B20 eSecond, Arg3_1406E3B20 tThird, Arg4_1406E3B20 tFourth);   // 0x000000014070C390

struct Type_1406E3B20;

// 0x00000001406E3B20
entt::meta_any sub_00000001406E3B20(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_1406E3B20, &sub_000000014070C390, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<4>{});
}
