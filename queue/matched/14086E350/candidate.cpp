// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_14086E350;
enum class Arg2_14086E350 : int;
struct Arg3_14086E350
{
    void* pValue;
};
struct Arg4_14086E350
{
    unsigned long long nValue;
    Arg4_14086E350(const Arg4_14086E350& other) : nValue(other.nValue) {}
};

template<> bool entt::meta_any::allow_cast<Arg1_14086E350*>();   // 0x00000001405A3DF0
template<> bool entt::meta_any::allow_cast<Arg2_14086E350>();   // 0x00000001405A3EF0
template<> bool entt::meta_any::allow_cast<Arg3_14086E350>();   // 0x00000001405A3FF0
template<> bool entt::meta_any::allow_cast<Arg4_14086E350>();   // 0x00000001405A40F0
template<> Arg1_14086E350* const* entt::meta_any::try_cast<Arg1_14086E350* const>();   // 0x00000001405BC5C0
template<> const Arg2_14086E350* entt::meta_any::try_cast<const Arg2_14086E350>();   // 0x00000001405BC6A0
template<> const Arg3_14086E350* entt::meta_any::try_cast<const Arg3_14086E350>();   // 0x00000001405BC780
template<> const Arg4_14086E350* entt::meta_any::try_cast<const Arg4_14086E350>();   // 0x00000001405BC860

void sub_0000000140903D70(Arg1_14086E350* pFirst, Arg2_14086E350 eSecond, Arg3_14086E350 tThird, Arg4_14086E350 tFourth);   // 0x0000000140903D70

struct Type_14086E350;

// 0x000000014086E350
entt::meta_any sub_000000014086E350(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_14086E350, &sub_0000000140903D70, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<4>{});
}
