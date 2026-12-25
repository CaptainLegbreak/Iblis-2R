// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_1407FD110;
enum class Arg2_1407FD110 : int;
struct Arg3_1407FD110
{
    void* pValue;
};
struct Arg4_1407FD110
{
    unsigned long long nValue;
    Arg4_1407FD110(const Arg4_1407FD110& other) : nValue(other.nValue) {}
};

template<> bool entt::meta_any::allow_cast<Arg1_1407FD110*>();   // 0x00000001405354C0
template<> bool entt::meta_any::allow_cast<Arg2_1407FD110>();   // 0x00000001405355C0
template<> bool entt::meta_any::allow_cast<Arg3_1407FD110>();   // 0x00000001405356C0
template<> bool entt::meta_any::allow_cast<Arg4_1407FD110>();   // 0x00000001405357C0
template<> Arg1_1407FD110* const* entt::meta_any::try_cast<Arg1_1407FD110* const>();   // 0x000000014054DAF0
template<> const Arg2_1407FD110* entt::meta_any::try_cast<const Arg2_1407FD110>();   // 0x000000014054DBD0
template<> const Arg3_1407FD110* entt::meta_any::try_cast<const Arg3_1407FD110>();   // 0x000000014054DCB0
template<> const Arg4_1407FD110* entt::meta_any::try_cast<const Arg4_1407FD110>();   // 0x000000014054DD90

void sub_00000001408927D0(Arg1_1407FD110* pFirst, Arg2_1407FD110 eSecond, Arg3_1407FD110 tThird, Arg4_1407FD110 tFourth);   // 0x00000001408927D0

struct Type_1407FD110;

// 0x00000001407FD110
entt::meta_any sub_00000001407FD110(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_1407FD110, &sub_00000001408927D0, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<4>{});
}
