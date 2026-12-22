// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Arg1_1406E2FA0;
enum class Arg2_1406E2FA0 : int;
struct Arg3_1406E2FA0
{
    void* pValue;
};
struct Arg4_1406E2FA0
{
    unsigned long long value;
    Arg4_1406E2FA0(const Arg4_1406E2FA0& other) : value(other.value) {}
};
enum class Result_1406E2FA0 : unsigned long long;

template<> const void* entt::any::basic_vtable<Result_1406E2FA0>(const operation, const any&, const void*);   // 0x00000001406FD2B0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Result_1406E2FA0>::resolve() noexcept;   // 0x00000001406E7310
template<> bool entt::meta_any::allow_cast<Arg1_1406E2FA0*>();   // 0x00000001405A3DF0
template<> Arg1_1406E2FA0* const* entt::meta_any::try_cast<Arg1_1406E2FA0* const>();   // 0x00000001405BC5C0
template<> bool entt::meta_any::allow_cast<Arg2_1406E2FA0>();   // 0x00000001405A3EF0
template<> const Arg2_1406E2FA0* entt::meta_any::try_cast<const Arg2_1406E2FA0>();   // 0x00000001405BC6A0
template<> bool entt::meta_any::allow_cast<Arg3_1406E2FA0>();   // 0x00000001405A3FF0
template<> const Arg3_1406E2FA0* entt::meta_any::try_cast<const Arg3_1406E2FA0>();   // 0x00000001405BC780
template<> bool entt::meta_any::allow_cast<Arg4_1406E2FA0>();   // 0x00000001405A40F0
template<> const Arg4_1406E2FA0* entt::meta_any::try_cast<const Arg4_1406E2FA0>();   // 0x00000001405BC860
Result_1406E2FA0& sub_00000001406EF1C0(Arg1_1406E2FA0*, Arg2_1406E2FA0, Arg3_1406E2FA0, Arg4_1406E2FA0);   // 0x00000001406EF1C0

struct Type_1406E2FA0;

// 0x00000001406E2FA0
entt::meta_any sub_00000001406E2FA0(entt::meta_handle instance, entt::meta_any* args)
{
    return entt::internal::invoke<Type_1406E2FA0, &sub_00000001406EF1C0, entt::as_is_t>(std::move(instance), args, std::make_index_sequence<4>{});
}
