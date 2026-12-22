// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_140827610;
enum class Arg2_140827610 : int;
struct Arg3_140827610
{
    void* pValue;
};
struct Arg4_140827610
{
    unsigned long long value;
    Arg4_140827610(const Arg4_140827610& other) : value(other.value) {}
};
enum class Result_140827610 : unsigned short;

template<> const void* entt::any::basic_vtable<Result_140827610>(const operation, const any&, const void*);   // 0x000000014083B460
template<> entt::internal::meta_type_node* entt::internal::meta_node<Result_140827610>::resolve() noexcept;   // 0x000000014082D3B0
template<> bool entt::meta_any::allow_cast<Arg1_140827610*>();   // 0x00000001405A3DF0
template<> Arg1_140827610* const* entt::meta_any::try_cast<Arg1_140827610* const>();   // 0x00000001405BC5C0
template<> bool entt::meta_any::allow_cast<Arg2_140827610>();   // 0x00000001405A3EF0
template<> const Arg2_140827610* entt::meta_any::try_cast<const Arg2_140827610>();   // 0x00000001405BC6A0
template<> bool entt::meta_any::allow_cast<Arg3_140827610>();   // 0x00000001405A3FF0
template<> const Arg3_140827610* entt::meta_any::try_cast<const Arg3_140827610>();   // 0x00000001405BC780
template<> bool entt::meta_any::allow_cast<Arg4_140827610>();   // 0x00000001405A40F0
template<> const Arg4_140827610* entt::meta_any::try_cast<const Arg4_140827610>();   // 0x00000001405BC860
Result_140827610& sub_000000014082DE40(Arg1_140827610*, Arg2_140827610, Arg3_140827610, Arg4_140827610);   // 0x000000014082DE40

struct Type_140827610;

// 0x0000000140827610
entt::meta_any sub_0000000140827610(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_140827610, &sub_000000014082DE40, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<4>{});
}
