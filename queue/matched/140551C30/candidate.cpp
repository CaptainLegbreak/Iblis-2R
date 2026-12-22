// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_140551C30;
enum class Arg2_140551C30 : int;
struct Arg3_140551C30
{
    void* pValue;
};
struct Arg4_140551C30
{
    unsigned long long nValue;
    Arg4_140551C30(const Arg4_140551C30& other) : nValue(other.nValue) {}
};

template<> bool entt::meta_any::allow_cast<Arg1_140551C30*>();   // 0x00000001405A3DF0
template<> bool entt::meta_any::allow_cast<Arg2_140551C30>();   // 0x00000001405A3EF0
template<> bool entt::meta_any::allow_cast<Arg3_140551C30>();   // 0x00000001405A3FF0
template<> bool entt::meta_any::allow_cast<Arg4_140551C30>();   // 0x00000001405A40F0
template<> Arg1_140551C30* const* entt::meta_any::try_cast<Arg1_140551C30* const>();   // 0x00000001405BC5C0
template<> const Arg2_140551C30* entt::meta_any::try_cast<const Arg2_140551C30>();   // 0x00000001405BC6A0
template<> const Arg3_140551C30* entt::meta_any::try_cast<const Arg3_140551C30>();   // 0x00000001405BC780
template<> const Arg4_140551C30* entt::meta_any::try_cast<const Arg4_140551C30>();   // 0x00000001405BC860

void sub_00000001405FF000(Arg1_140551C30* pFirst, Arg2_140551C30 eSecond, Arg3_140551C30 tThird, Arg4_140551C30 tFourth);   // 0x00000001405FF000

struct Type_140551C30;

// 0x0000000140551C30
entt::meta_any sub_0000000140551C30(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_140551C30, &sub_00000001405FF000, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<4>{});
}
