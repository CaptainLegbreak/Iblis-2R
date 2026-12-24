// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_140673560;
enum class Arg2_140673560 : int;
struct Arg3_140673560
{
    void* pValue;
};
struct Arg4_140673560
{
    unsigned long long nValue;
    Arg4_140673560(const Arg4_140673560& other) : nValue(other.nValue) {}
};

template<> bool entt::meta_any::allow_cast<Arg1_140673560*>();   // 0x00000001405354C0
template<> bool entt::meta_any::allow_cast<Arg2_140673560>();   // 0x00000001405355C0
template<> bool entt::meta_any::allow_cast<Arg3_140673560>();   // 0x00000001405356C0
template<> bool entt::meta_any::allow_cast<Arg4_140673560>();   // 0x00000001405357C0
template<> Arg1_140673560* const* entt::meta_any::try_cast<Arg1_140673560* const>();   // 0x000000014054DAF0
template<> const Arg2_140673560* entt::meta_any::try_cast<const Arg2_140673560>();   // 0x000000014054DBD0
template<> const Arg3_140673560* entt::meta_any::try_cast<const Arg3_140673560>();   // 0x000000014054DCB0
template<> const Arg4_140673560* entt::meta_any::try_cast<const Arg4_140673560>();   // 0x000000014054DD90

void sub_0000000140699B90(Arg1_140673560* pFirst, Arg2_140673560 eSecond, Arg3_140673560 tThird, Arg4_140673560 tFourth);   // 0x0000000140699B90

struct Type_140673560;

// 0x0000000140673560
entt::meta_any sub_0000000140673560(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_140673560, &sub_0000000140699B90, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<4>{});
}
