// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_140673180;
enum class Arg2_140673180 : int;
struct Arg3_140673180
{
    void* pValue;
};
struct Arg4_140673180
{
    unsigned long long value;
    Arg4_140673180(const Arg4_140673180& other) : value(other.value) {}
};
enum class Result_140673180 : int;

template<> const void* entt::any::basic_vtable<Result_140673180>(const operation, const any&, const void*);   // 0x000000014068D4B0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Result_140673180>::resolve() noexcept;   // 0x0000000140677900
template<> bool entt::meta_any::allow_cast<Arg1_140673180*>();   // 0x00000001405354C0
template<> Arg1_140673180* const* entt::meta_any::try_cast<Arg1_140673180* const>();   // 0x000000014054DAF0
template<> bool entt::meta_any::allow_cast<Arg2_140673180>();   // 0x00000001405355C0
template<> const Arg2_140673180* entt::meta_any::try_cast<const Arg2_140673180>();   // 0x000000014054DBD0
template<> bool entt::meta_any::allow_cast<Arg3_140673180>();   // 0x00000001405356C0
template<> const Arg3_140673180* entt::meta_any::try_cast<const Arg3_140673180>();   // 0x000000014054DCB0
template<> bool entt::meta_any::allow_cast<Arg4_140673180>();   // 0x00000001405357C0
template<> const Arg4_140673180* entt::meta_any::try_cast<const Arg4_140673180>();   // 0x000000014054DD90
Result_140673180& sub_000000014067EEF0(Arg1_140673180*, Arg2_140673180, Arg3_140673180, Arg4_140673180);   // 0x000000014067EEF0

struct Type_140673180;

// 0x0000000140673180
entt::meta_any sub_0000000140673180(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_140673180, &sub_000000014067EEF0, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<4>{});
}
