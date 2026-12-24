// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_140672FA0;
enum class Arg2_140672FA0 : int;
struct Arg3_140672FA0
{
    void* pValue;
};
struct Arg4_140672FA0
{
    unsigned long long nValue;
    Arg4_140672FA0(const Arg4_140672FA0& other) : nValue(other.nValue) {}
};

template<> bool entt::meta_any::allow_cast<Arg1_140672FA0*>();   // 0x00000001405354C0
template<> bool entt::meta_any::allow_cast<Arg2_140672FA0>();   // 0x00000001405355C0
template<> bool entt::meta_any::allow_cast<Arg3_140672FA0>();   // 0x00000001405356C0
template<> bool entt::meta_any::allow_cast<Arg4_140672FA0>();   // 0x00000001405357C0
template<> Arg1_140672FA0* const* entt::meta_any::try_cast<Arg1_140672FA0* const>();   // 0x000000014054DAF0
template<> const Arg2_140672FA0* entt::meta_any::try_cast<const Arg2_140672FA0>();   // 0x000000014054DBD0
template<> const Arg3_140672FA0* entt::meta_any::try_cast<const Arg3_140672FA0>();   // 0x000000014054DCB0
template<> const Arg4_140672FA0* entt::meta_any::try_cast<const Arg4_140672FA0>();   // 0x000000014054DD90

void sub_0000000140697660(Arg1_140672FA0* pFirst, Arg2_140672FA0 eSecond, Arg3_140672FA0 tThird, Arg4_140672FA0 tFourth);   // 0x0000000140697660

struct Type_140672FA0;

// 0x0000000140672FA0
entt::meta_any sub_0000000140672FA0(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_140672FA0, &sub_0000000140697660, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<4>{});
}
