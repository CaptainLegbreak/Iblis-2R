// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_140597740;
enum class Arg2_140597740 : int;
struct Arg3_140597740
{
    void* pValue;
};
struct Arg4_140597740
{
    unsigned long long nValue;
    Arg4_140597740(const Arg4_140597740& other) : nValue(other.nValue) {}
};

template<> bool entt::meta_any::allow_cast<Arg1_140597740*>();   // 0x00000001405354C0
template<> bool entt::meta_any::allow_cast<Arg2_140597740>();   // 0x00000001405355C0
template<> bool entt::meta_any::allow_cast<Arg3_140597740>();   // 0x00000001405356C0
template<> bool entt::meta_any::allow_cast<Arg4_140597740>();   // 0x00000001405357C0
template<> Arg1_140597740* const* entt::meta_any::try_cast<Arg1_140597740* const>();   // 0x000000014054DAF0
template<> const Arg2_140597740* entt::meta_any::try_cast<const Arg2_140597740>();   // 0x000000014054DBD0
template<> const Arg3_140597740* entt::meta_any::try_cast<const Arg3_140597740>();   // 0x000000014054DCB0
template<> const Arg4_140597740* entt::meta_any::try_cast<const Arg4_140597740>();   // 0x000000014054DD90

void sub_00000001405969E0(Arg1_140597740* pFirst, Arg2_140597740 eSecond, Arg3_140597740 tThird, Arg4_140597740 tFourth);   // 0x00000001405969E0

struct Type_140597740;

// 0x0000000140597740
entt::meta_any sub_0000000140597740(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_140597740, &sub_00000001405969E0, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<4>{});
}
